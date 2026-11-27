#include "bsp_rs485.h"
#include "bsp_rtc.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "driver/uart.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "cJSON.h"

#define LOG_SIZE 8192
typedef struct {
    uart_port_t uart;
    int tx, rx, en;
    uint32_t baud;
    bool hex;
    SemaphoreHandle_t mutex;
    char *log;
    size_t used;
} channel_t;
static channel_t channels[2] = {
    {.uart=UART_NUM_1, .tx=17, .rx=18, .en=21, .baud=9600},
    {.uart=UART_NUM_2, .tx=15, .rx=16, .en=41, .baud=9600}
};
static const char *TAG = "RS485";

esp_err_t bsp_rs485_send(unsigned channel, const uint8_t *data, size_t length)
{
    if (channel < 1 || channel > 2 || !data || length > 1000) return ESP_ERR_INVALID_ARG;
    channel_t *c = &channels[channel-1];
    xSemaphoreTake(c->mutex, portMAX_DELAY);
    uart_flush_input(c->uart);
    int written = uart_write_bytes(c->uart, data, length);
    TickType_t timeout = pdMS_TO_TICKS((length * 12000ULL + c->baud - 1) / c->baud + 20);
    esp_err_t err = uart_wait_tx_done(c->uart, timeout);
    /* HALF_DUPLEX suppresses local echo. Do not flush after TX: an immediate
       slave response may already be in the FIFO when this task resumes. */
    xSemaphoreGive(c->mutex);
    ESP_LOGI(TAG, "CH%u sent %d/%u bytes", channel, written, (unsigned)length);
    ESP_LOG_BUFFER_HEX_LEVEL(TAG, data, length, ESP_LOG_INFO);
    return written == (int)length ? err : ESP_FAIL;
}

esp_err_t bsp_rs485_set_baud(unsigned channel, uint32_t baud)
{
    if (channel < 1 || channel > 2 || baud < 300 || baud > 5000000) return ESP_ERR_INVALID_ARG;
    channel_t *c = &channels[channel-1];
    xSemaphoreTake(c->mutex, portMAX_DELAY);
    esp_err_t err = uart_set_baudrate(c->uart, baud);
    if (err == ESP_OK) { c->baud = baud; uart_flush_input(c->uart); }
    xSemaphoreGive(c->mutex);
    return err;
}
uint32_t bsp_rs485_get_baud(unsigned channel)
{
    channel_t *c = &channels[channel-1];
    xSemaphoreTake(c->mutex, portMAX_DELAY);
    uint32_t baud = c->baud;
    xSemaphoreGive(c->mutex);
    return baud;
}
void bsp_rs485_set_format(unsigned channel, bool hex)
{
    channel_t *c = &channels[channel-1];
    xSemaphoreTake(c->mutex, portMAX_DELAY);
    c->hex = hex;
    xSemaphoreGive(c->mutex);
}
esp_err_t bsp_rs485_log(httpd_req_t *req, unsigned channel)
{
    channel_t *c = &channels[channel-1];
    cJSON *array = cJSON_CreateArray();
    if (!array) return ESP_ERR_NO_MEM;
    xSemaphoreTake(c->mutex, portMAX_DELAY);
    if (c->used) {
        cJSON *item = cJSON_CreateString(c->log);
        if (!item) { xSemaphoreGive(c->mutex); cJSON_Delete(array); return ESP_ERR_NO_MEM; }
        cJSON_AddItemToArray(array, item);
        c->used = 0;
        c->log[0] = 0;
    }
    xSemaphoreGive(c->mutex);
    char *json = cJSON_PrintUnformatted(array);
    cJSON_Delete(array);
    if (!json) return ESP_ERR_NO_MEM;
    httpd_resp_set_type(req, "application/json");
    esp_err_t err = httpd_resp_sendstr(req, json);
    free(json);
    return err;
}

static void rx_task(void *arg)
{
    channel_t *c = arg;
    uint8_t data[1000];
#if CONFIG_WS_CH2_AUTO_TEST
    int64_t last_test = esp_timer_get_time();
#endif
    for (;;) {
#if CONFIG_WS_CH2_AUTO_TEST
        if (c->uart == UART_NUM_2 && esp_timer_get_time()-last_test >= 2000000) {
            static const uint8_t test[] = "RS485 CH2 test\r\n";
            bsp_rs485_send(2, test, sizeof(test)-1);
            last_test = esp_timer_get_time();
        }
#endif
        xSemaphoreTake(c->mutex, portMAX_DELAY);
        size_t available = 0;
        uart_get_buffered_data_len(c->uart, &available);
        if (available) {
            uint32_t wait_ms = (160000ULL + c->baud-1)/c->baud;
            vTaskDelay(pdMS_TO_TICKS(wait_ms ? wait_ms : 1));
            int n = uart_read_bytes(c->uart, data, sizeof(data), 0);
            if (n > 0) {
                char ts[50];
                ws_datetime_to_str(ts, sizeof(ts), bsp_rtc_now());
                size_t need = strlen(ts)+3+(c->hex ? n*5 : n)+1;
                if (c->used+need >= LOG_SIZE) c->used=0;
                c->used += snprintf(c->log+c->used, LOG_SIZE-c->used, "%s :", ts);
                for (int i=0; i<n; i++) {
                    if (c->hex) c->used += snprintf(c->log+c->used, LOG_SIZE-c->used, "0x%02X ", data[i]);
                    else if (data[i]) c->log[c->used++] = (char)data[i];
                }
                c->log[c->used++]='\n'; c->log[c->used]=0;
                ESP_LOGI(TAG, "CH%d received %d bytes", c->uart, n);
                ESP_LOG_BUFFER_HEX_LEVEL(TAG, data, n, ESP_LOG_INFO);
            }
        }
        xSemaphoreGive(c->mutex);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
esp_err_t bsp_rs485_init(void)
{
    for (unsigned i=0; i<2; i++) {
        channel_t *c = &channels[i];
        c->mutex = xSemaphoreCreateMutex();
        c->log = calloc(1, LOG_SIZE);
        if (!c->mutex || !c->log) return ESP_ERR_NO_MEM;
        uart_config_t config = {.baud_rate=9600, .data_bits=UART_DATA_8_BITS,
            .parity=UART_PARITY_DISABLE, .stop_bits=UART_STOP_BITS_1,
            .flow_ctrl=UART_HW_FLOWCTRL_DISABLE, .source_clk=UART_SCLK_DEFAULT};
        ESP_RETURN_ON_ERROR(uart_param_config(c->uart, &config), TAG, "configure UART");
        ESP_RETURN_ON_ERROR(uart_set_pin(c->uart,c->tx,c->rx,c->en,UART_PIN_NO_CHANGE),TAG,"pins");
        ESP_RETURN_ON_ERROR(uart_driver_install(c->uart,4096,0,0,NULL,0),TAG,"driver");
        ESP_RETURN_ON_ERROR(uart_set_mode(c->uart,UART_MODE_RS485_HALF_DUPLEX),TAG,"half duplex");
        ESP_RETURN_ON_ERROR(uart_set_rx_full_threshold(c->uart,1),TAG,"RX threshold");
        ESP_RETURN_ON_ERROR(uart_set_rx_timeout(c->uart,2),TAG,"RX timeout");
        if (xTaskCreate(rx_task, i ? "rs485_ch2" : "rs485_ch1",4096,c,3,NULL)!=pdPASS)
            return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
