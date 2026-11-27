#include "bsp_ble.h"
#include "bsp_rs485.h"
#include "bsp_web.h"
#include <string.h>
#include <stdatomic.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

/* UUID bytes are little endian in NimBLE. Same service and characteristics
   as WS_Bluetooth.h in the Arduino examples. */
static const ble_uuid128_t service_uuid=BLE_UUID128_INIT(
    0x4b,0x91,0x31,0xc3,0xc9,0xc5,0xcc,0x8f,0x9e,0x45,0xb5,0x1f,0x01,0xc2,0xaf,0x4f);
static const ble_uuid128_t rx_uuid=BLE_UUID128_INIT(
    0xa8,0x26,0x1b,0x36,0x07,0xea,0xf5,0xb7,0x88,0x46,0xe1,0x36,0x3e,0x48,0xb5,0xbe);
static const ble_uuid128_t tx_uuid=BLE_UUID128_INIT(
    0xa8,0x26,0x1b,0x36,0x07,0xea,0xf5,0xb7,0x88,0x46,0xe1,0x36,0x4a,0x48,0xb5,0xbe);
static uint16_t tx_handle;
static _Atomic uint16_t connection=BLE_HS_CONN_HANDLE_NONE;
static _Atomic bool subscribed;
static uint8_t address_type;
static QueueHandle_t commands;
typedef struct { uint16_t length; uint8_t data[512]; } command_t;
static const char *TAG="BLE";
static void advertise(void);

static int access_value(uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctx, void *arg)
{
    (void)conn; (void)attr; (void)arg;
    if (ctx->op==BLE_GATT_ACCESS_OP_READ_CHR) {
        char ip[16]; bsp_web_get_ip(ip);
        return os_mbuf_append(ctx->om,ip,strlen(ip))==0?0:BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    if (ctx->op==BLE_GATT_ACCESS_OP_WRITE_CHR) {
        command_t cmd;
        unsigned length=OS_MBUF_PKTLEN(ctx->om);
        if (length<2 || length>sizeof(cmd.data)) return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
        if (ble_hs_mbuf_to_flat(ctx->om,cmd.data,sizeof(cmd.data),&cmd.length)) return BLE_ATT_ERR_UNLIKELY;
        if (cmd.data[0]!=0x0a || !((cmd.length==2 && cmd.data[1]==0x0d) ||
            (cmd.length>2 && cmd.data[1]==0x0b))) return BLE_ATT_ERR_UNLIKELY;
        return xQueueSend(commands,&cmd,0)==pdTRUE?0:BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return BLE_ATT_ERR_UNLIKELY;
}
static const struct ble_gatt_svc_def services[]={
    {.type=BLE_GATT_SVC_TYPE_PRIMARY,.uuid=&service_uuid.u,
     .characteristics=(struct ble_gatt_chr_def[]){
         {.uuid=&tx_uuid.u,.access_cb=access_value,.flags=BLE_GATT_CHR_F_READ|BLE_GATT_CHR_F_NOTIFY,.val_handle=&tx_handle},
         {.uuid=&rx_uuid.u,.access_cb=access_value,.flags=BLE_GATT_CHR_F_WRITE},
         {0}}},
    {0}
};
static int gap_event(struct ble_gap_event *e, void *arg)
{
    (void)arg;
    switch (e->type) {
    case BLE_GAP_EVENT_CONNECT:
        if (!e->connect.status) connection=e->connect.conn_handle;
        else advertise();
        break;
    case BLE_GAP_EVENT_DISCONNECT:
        connection=BLE_HS_CONN_HANDLE_NONE; subscribed=false;
        advertise();
        break;
    case BLE_GAP_EVENT_SUBSCRIBE:
        if (e->subscribe.attr_handle==tx_handle) subscribed=e->subscribe.cur_notify;
        break;
    case BLE_GAP_EVENT_ADV_COMPLETE:
        advertise(); break;
    default: break;
    }
    return 0;
}
static void advertise(void)
{
    struct ble_hs_adv_fields fields={0};
    fields.flags=BLE_HS_ADV_F_DISC_GEN|BLE_HS_ADV_F_BREDR_UNSUP;
    fields.uuids128=(ble_uuid128_t *)&service_uuid;
    fields.num_uuids128=1; fields.uuids128_is_complete=1;
    int rc=ble_gap_adv_set_fields(&fields);
    if (!rc) {
        memset(&fields,0,sizeof(fields));
        fields.name=(const uint8_t *)ble_svc_gap_device_name();
        fields.name_len=strlen((const char *)fields.name); fields.name_is_complete=1;
        rc=ble_gap_adv_rsp_set_fields(&fields);
    }
    struct ble_gap_adv_params params={.conn_mode=BLE_GAP_CONN_MODE_UND,.disc_mode=BLE_GAP_DISC_MODE_GEN};
    if (!rc) rc=ble_gap_adv_start(address_type,NULL,BLE_HS_FOREVER,&params,gap_event,NULL);
    if (rc) ESP_LOGE(TAG,"Advertising failed: %d",rc);
}
static void synced(void)
{
    int rc=ble_hs_util_ensure_addr(0);
    if (!rc) rc=ble_hs_id_infer_auto(0,&address_type);
    if (!rc) advertise();
    else ESP_LOGE(TAG,"Address initialization failed: %d",rc);
}
static void host_task(void *arg)
{
    (void)arg;
    nimble_port_run();
    nimble_port_freertos_deinit();
}
static void command_task(void *arg)
{
    (void)arg;
    command_t cmd;
    unsigned remaining=0;
    int64_t next_notify=0;
    for (;;) {
        if (xQueueReceive(commands,&cmd,pdMS_TO_TICKS(100))==pdTRUE) {
            if (cmd.data[1]==0x0b) bsp_rs485_send(1,cmd.data+2,cmd.length-2);
            else { remaining=50; next_notify=esp_timer_get_time(); }
        }
        if (remaining && esp_timer_get_time()>=next_notify) {
            char ip[16]; bsp_web_get_ip(ip);
            uint16_t conn=connection;
            if (conn!=BLE_HS_CONN_HANDLE_NONE && subscribed) {
                struct os_mbuf *value=ble_hs_mbuf_from_flat(ip,strlen(ip));
                if (value) ble_gatts_notify_custom(conn,tx_handle,value);
            }
            --remaining;
            next_notify=esp_timer_get_time()+100000;
        }
    }
}
esp_err_t bsp_ble_init(void)
{
    commands=xQueueCreate(4,sizeof(command_t));
    if (!commands) return ESP_ERR_NO_MEM;
    esp_err_t err=nimble_port_init();
    if (err!=ESP_OK) return err;
    ble_svc_gap_init(); ble_svc_gatt_init();
    if (ble_svc_gap_device_name_set("ESP32-S3-RS485-2CH") ||
        ble_gatts_count_cfg(services) || ble_gatts_add_svcs(services)) return ESP_FAIL;
    ble_hs_cfg.sync_cb=synced;
    if (xTaskCreate(command_task,"ble_commands",4096,NULL,2,NULL)!=pdPASS) return ESP_ERR_NO_MEM;
    nimble_port_freertos_init(host_task);
    return ESP_OK;
}
