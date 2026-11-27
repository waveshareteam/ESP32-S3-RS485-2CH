#include "bsp_web.h"
#include "bsp_common.h"
#include "bsp_rs485.h"
#include "bsp_rtc.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "cJSON.h"
#include "esp_check.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

typedef struct {
    datetime_t time;
    repetition_event_t repeat;
    uint64_t period_ms;
    int64_t last_fire;
    uint8_t *data;
    size_t length;
    unsigned type;
} event_t;
static event_t events[EVENT_MAX];
static unsigned event_count;
static SemaphoreHandle_t event_mutex;
static httpd_handle_t server;
static const char *TAG = "web";
extern const char root_start[] asm("_binary_root_html_start");
extern const char rtc_start[] asm("_binary_rtc_html_start");

void bsp_web_get_ip(char out[16])
{
#if CONFIG_WS_WIFI_STA
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
#else
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
#endif
    esp_netif_ip_info_t ip = {0};
    if (netif) esp_netif_get_ip_info(netif, &ip);
    snprintf(out,16,IPSTR,IP2STR(&ip.ip));
}
static esp_err_t json_reply(httpd_req_t *req, cJSON *obj)
{
    if (!obj) return ESP_ERR_NO_MEM;
    char *s = cJSON_PrintUnformatted(obj);
    cJSON_Delete(obj);
    if (!s) return ESP_ERR_NO_MEM;
    httpd_resp_set_type(req,"application/json");
    esp_err_t err=httpd_resp_sendstr(req,s);
    free(s);
    return err;
}
static bool parse_time(const char *text, datetime_t *t)
{
    int y,m,d,w,h,mi,s;
    const char *clock = strstr(text,"Time: ");
    if (sscanf(text,"Date: %d/%d/%d",&y,&m,&d)!=3 ||
        !ws_scan_marker(text,"Week: ","Week: %d",&w) || !clock ||
        sscanf(clock,"Time: %d:%d:%d",&h,&mi,&s)!=3) return false;
    if (y<1970 || y>2069 || m<1 || m>12 || d<1 || w<0 || w>6 ||
        h<0 || h>23 || mi<0 || mi>59 || s<0 || s>59) return false;
    static const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    int max=days[m-1]+(m==2 && y%4==0 && (y%100!=0 || y%400==0));
    if (d>max) return false;
    *t=(datetime_t){y,m,d,w,h,mi,s};
    return true;
}
static bool parse_data(const char *text, const char *marker, event_t *e)
{
    const char *start=strstr(text,marker);
    if (!start) return false;
    start+=strlen(marker);
    const char *end=strstr(start,strcmp(marker,"Serial Data: ")==0 ? "Data Type: " : "Web End");
    if (!end || !ws_scan_marker(text,"Data Type: ","Data Type: %u",&e->type) || e->type>1)
        return false;
    /* Browser separates fields with two spaces and a newline. Also accept
       the original unencoded request format, where browsers remove newlines. */
    if (end>start && end[-1]=='\n') --end;
    if (end-start>=2 && end[-1]==' ' && end[-2]==' ') end-=2;
    size_t raw=end-start;
    if (raw>1000) return false;
    e->data=malloc(raw+1);
    if (!e->data) return false;
    e->length=0;
    if (!e->type) { memcpy(e->data,start,raw); e->length=raw; return true; }
    int high=-1;
    for (const char *p=start;p<end;p++) {
        if (isspace((unsigned char)*p)) continue;
        if (!isxdigit((unsigned char)*p)) { free(e->data); e->data=NULL; return false; }
        if (high<0) high=*p;
        else { e->data[e->length++]=ws_hex_byte(high,*p); high=-1; }
    }
    if (high>=0) e->data[e->length++]=ws_hex_byte(high,'0');
    return true;
}
static void remove_event(unsigned index)
{
    free(events[index].data);
    memmove(&events[index],&events[index+1],(event_count-index-1)*sizeof(event_t));
    memset(&events[--event_count],0,sizeof(event_t));
}
static bool matches(event_t *e, datetime_t t)
{
    if (e->repeat>=REP_MILLISECONDS && e->repeat<=REP_HOURS)
        return (uint64_t)(esp_timer_get_time()-e->last_fire)/1000>=e->period_ms;
    if (t.hour!=e->time.hour || t.minute!=e->time.minute || t.second!=e->time.second) return false;
    if (e->repeat==REP_EVERYDAY) return true;
    if (e->repeat==REP_WEEKLY) return t.dotw==e->time.dotw;
    if (e->repeat==REP_MONTHLY) return t.day==e->time.day;
    return t.year==e->time.year && t.month==e->time.month && t.day==e->time.day;
}
static void event_task(void *arg)
{
    (void)arg;
    datetime_t previous={0};
    for (;;) {
        datetime_t now=bsp_rtc_now();
        bool changed=previous.second!=now.second || previous.minute!=now.minute ||
                     previous.hour!=now.hour || previous.day!=now.day ||
                     previous.month!=now.month || previous.year!=now.year;
        previous=now;
        xSemaphoreTake(event_mutex,portMAX_DELAY);
        for (unsigned i=0;i<event_count;) {
            event_t *e=&events[i];
            bool interval=e->repeat>=REP_MILLISECONDS && e->repeat<=REP_HOURS;
            if ((interval || changed) && matches(e,now)) {
                bsp_rs485_send(1,e->data,e->length);
                e->last_fire=esp_timer_get_time();
                if (e->repeat==REP_NONE) { remove_event(i); continue; }
            }
            ++i;
        }
        xSemaphoreGive(event_mutex);
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
static esp_err_t time_events(httpd_req_t *req)
{
    datetime_t t=bsp_rtc_now();
    char clock[80];
    snprintf(clock,sizeof(clock)," %u/%u/%u  %s  %u:%u:%u",t.year,t.month,t.day,
             ws_week_names[t.dotw<7?t.dotw:0],t.hour,t.minute,t.second);
    cJSON *obj=cJSON_CreateObject();
    if (!obj) return ESP_ERR_NO_MEM;
    cJSON_AddStringToObject(obj,"time",clock);
    static const char *cycles[]={"Aperiodicity","Milliseconds","Seconds","Minutes","Hours","Everyday","Weekly","Monthly"};
    char *description=malloc(6500);
    if (!description) { cJSON_Delete(obj); return ESP_ERR_NO_MEM; }
    xSemaphoreTake(event_mutex,portMAX_DELAY);
    cJSON_AddNumberToObject(obj,"eventCount",event_count);
    for (unsigned i=0;i<event_count;i++) {
        event_t *e=&events[i];
        char date[50],key[24];
        ws_datetime_to_str(date,sizeof(date),e->time);
        size_t n=snprintf(description,6500,"Event %u : %s\n    RS485 CH1 Send Data (%s):\n    ",i+1,date,e->type?"hex":"char");
        for (size_t j=0;j<e->length;j++) {
            if (e->type) n+=snprintf(description+n,6500-n,"0x%02X ",e->data[j]);
            else description[n++]=e->data[j] ? (char)e->data[j] : ' ';
        }
        uint64_t divisor=e->repeat==REP_HOURS?3600000:e->repeat==REP_MINUTES?60000:e->repeat==REP_SECONDS?1000:1;
        if (e->period_ms) snprintf(description+n,6500-n,"\n    ----- %" PRIu64 " %s\n",e->period_ms/divisor,cycles[e->repeat]);
        else snprintf(description+n,6500-n,"\n    ----- %s\n",cycles[e->repeat]);
        snprintf(key,sizeof(key),"eventStr%u",i+1);
        cJSON_AddStringToObject(obj,key,description);
    }
    xSemaphoreGive(event_mutex);
    free(description);
    return json_reply(req,obj);
}
static esp_err_t handler(httpd_req_t *req)
{
    const char *uri=(const char *)req->user_ctx;
    httpd_resp_set_hdr(req,"Cache-Control","no-store");
    if (!strcmp(uri,"/") || !strcmp(uri,"/RTC_Event")) {
        httpd_resp_set_type(req,"text/html; charset=utf-8");
        return httpd_resp_sendstr(req,!strcmp(uri,"/")?root_start:rtc_start);
    }
    if (!strcmp(uri,"/getTimeAndEvent")) return time_events(req);
    if (!strcmp(uri,"/getRateConfig")) {
        char rates[100];
        snprintf(rates,sizeof(rates),"{\"rs485_ch1_baud\":\"%" PRIu32 "\",\"rs485_ch2_baud\":\"%" PRIu32 "\"}",bsp_rs485_get_baud(1),bsp_rs485_get_baud(2));
        httpd_resp_set_type(req,"application/json");
        return httpd_resp_sendstr(req,rates);
    }
    unsigned channel=strstr(uri,"CH2")?2:1;
    if (strstr(uri,"/getRS485")) return bsp_rs485_log(req,channel);
    char *text=calloc(1,HTTP_BUF_MAX);
    if (!text) return ESP_ERR_NO_MEM;
    bool ok=ws_get_query_arg(req,!strcmp(uri,"/DeleteEvent")?"id":"data",text,HTTP_BUF_MAX);
    if (ok && strstr(uri,"SetBaudRate")) {
        unsigned long baud=0;
        char marker[40],format[48];
        snprintf(marker,sizeof(marker),"RS485 CH%u BaudRate: ",channel);
        snprintf(format,sizeof(format),"%s%%lu",marker);
        ok=ws_scan_marker(text,marker,format,&baud) && bsp_rs485_set_baud(channel,baud)==ESP_OK;
    } else if (ok && strstr(uri,"SetConfig")) {
        unsigned type=0;
        ok=ws_scan_marker(text,"Data Type: ","Data Type: %u",&type) && type<=1;
        if (ok) bsp_rs485_set_format(channel,type);
    } else if (ok && strstr(uri,"Send")) {
        event_t e={0}; char marker[30];
        snprintf(marker,sizeof(marker),"RS485 CH%u Data: ",channel);
        ok=parse_data(text,marker,&e);
        if (ok) ok=bsp_rs485_send(channel,e.data,e.length)==ESP_OK;
        free(e.data);
    } else if (ok && !strcmp(uri,"/SetRtcTime")) {
        datetime_t t;
        ok=parse_time(text,&t);
        if (ok) ok=bsp_rtc_set(t)==ESP_OK;
    } else if (ok && !strcmp(uri,"/DeleteEvent")) {
        char *end; long id=strtol(text,&end,10);
        xSemaphoreTake(event_mutex,portMAX_DELAY);
        ok=!*end && id>=1 && id<=event_count;
        if (ok) remove_event(id-1);
        xSemaphoreGive(event_mutex);
    } else if (ok && !strcmp(uri,"/NewEvent")) {
        event_t e={0}; unsigned repeat=0;
        ok=parse_time(text,&e.time) && ws_scan_marker(text,"Cycle: ","Cycle: %u",&repeat) && repeat<=7;
        e.repeat=repeat;
        if (ok && repeat>=REP_MILLISECONDS && repeat<=REP_HOURS) {
            unsigned long duration=0;
            ok=ws_scan_marker(text,"Cycle Duration: ","Cycle Duration: %lu",&duration) && duration>0;
            e.period_ms=(uint64_t)duration*(repeat==REP_HOURS?3600000:repeat==REP_MINUTES?60000:repeat==REP_SECONDS?1000:1);
            ok=ok && e.period_ms<=UINT32_MAX;
        }
        if (ok) ok=parse_data(text,"Serial Data: ",&e);
        xSemaphoreTake(event_mutex,portMAX_DELAY);
        ok=ok && event_count<EVENT_MAX;
        if (ok) { e.last_fire=esp_timer_get_time(); events[event_count++]=e; }
        else free(e.data);
        xSemaphoreGive(event_mutex);
    }
    free(text);
    httpd_resp_set_type(req,"text/plain");
    if (!ok) httpd_resp_set_status(req,"400 Bad Request");
    return httpd_resp_sendstr(req,ok?"OK":"Invalid request or operation failed");
}

#if CONFIG_WS_WIFI_AP
#include "wifi_ap.inc"
#else
static void wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    if (base==WIFI_EVENT && (id==WIFI_EVENT_STA_START || id==WIFI_EVENT_STA_DISCONNECTED)) {
        esp_wifi_connect();
    } else if (base==IP_EVENT && id==IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *e=data;
        ESP_LOGI(TAG,"Open http://" IPSTR,IP2STR(&e->ip_info.ip));
    }
}
static esp_err_t wifi_sta_init(void)
{
    esp_err_t err=nvs_flash_init();
    if (err==ESP_ERR_NVS_NO_FREE_PAGES || err==ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase()); err=nvs_flash_init();
    }
    ESP_RETURN_ON_ERROR(err,TAG,"NVS");
    ESP_RETURN_ON_ERROR(esp_netif_init(),TAG,"netif");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(),TAG,"event loop");
    if (!esp_netif_create_default_wifi_sta()) return ESP_ERR_NO_MEM;
    wifi_init_config_t init=WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init),TAG,"Wi-Fi");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(WIFI_EVENT,ESP_EVENT_ANY_ID,wifi_event,NULL),TAG,"Wi-Fi events");
    ESP_RETURN_ON_ERROR(esp_event_handler_register(IP_EVENT,IP_EVENT_STA_GOT_IP,wifi_event,NULL),TAG,"IP event");
    wifi_config_t config={0};
    if (strlen(CONFIG_WS_STA_SSID)>sizeof(config.sta.ssid) || strlen(CONFIG_WS_STA_PASSWORD)>=sizeof(config.sta.password)) return ESP_ERR_INVALID_SIZE;
    memcpy(config.sta.ssid,CONFIG_WS_STA_SSID,strlen(CONFIG_WS_STA_SSID));
    memcpy(config.sta.password,CONFIG_WS_STA_PASSWORD,strlen(CONFIG_WS_STA_PASSWORD));
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_STA),TAG,"mode");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_STA,&config),TAG,"config");
    return esp_wifi_start();
}
#endif
esp_err_t bsp_web_init(void)
{
    event_mutex=xSemaphoreCreateMutex();
    if (!event_mutex) return ESP_ERR_NO_MEM;
#if CONFIG_WS_WIFI_AP
    ESP_RETURN_ON_ERROR(wifi_ap_init(),TAG,"AP");
#else
    ESP_RETURN_ON_ERROR(wifi_sta_init(),TAG,"STA");
#endif
    httpd_config_t config=HTTPD_DEFAULT_CONFIG();
    config.max_uri_handlers=16;
    config.stack_size=8192;
    ESP_RETURN_ON_ERROR(httpd_start(&server,&config),TAG,"HTTP server");
    static const char *uris[]={"/","/getRateConfig","/RS485_CH1SetBaudRate","/RS485_CH1SetConfig","/RS485_CH1Send","/getRS485_CH1Data","/RS485_CH2SetBaudRate","/RS485_CH2SetConfig","/RS485_CH2Send","/getRS485_CH2Data","/RTC_Event","/NewEvent","/SetRtcTime","/getTimeAndEvent","/DeleteEvent"};
    for (unsigned i=0;i<sizeof(uris)/sizeof(uris[0]);i++) {
        httpd_uri_t uri={.uri=uris[i],.method=HTTP_GET,.handler=handler,.user_ctx=(void *)uris[i]};
        ESP_RETURN_ON_ERROR(httpd_register_uri_handler(server,&uri),TAG,"HTTP route");
    }
    return xTaskCreate(event_task,"events",4096,NULL,3,NULL)==pdPASS?ESP_OK:ESP_ERR_NO_MEM;
}
