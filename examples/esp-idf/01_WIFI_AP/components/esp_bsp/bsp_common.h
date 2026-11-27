#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "sdkconfig.h"
#include "esp_err.h"
#include "esp_http_server.h"
#define EVENT_MAX 10
#define HTTP_BUF_MAX 4096
#define WS_I2C_SCL_IO 38
#define WS_I2C_SDA_IO 39
#define WS_I2C_NUM 0
#define WS_I2C_FREQ_HZ 100000
#define WS_I2C_TIMEOUT_MS 1000
#define WS_AP_SSID CONFIG_WS_AP_SSID
#define WS_AP_PASS CONFIG_WS_AP_PASSWORD
typedef struct {
    uint16_t year;
    uint8_t month, day, dotw, hour, minute, second;
} datetime_t;
typedef enum {
    REP_NONE, REP_MILLISECONDS, REP_SECONDS, REP_MINUTES, REP_HOURS,
    REP_EVERYDAY, REP_WEEKLY, REP_MONTHLY
} repetition_event_t;
extern const char *const ws_week_names[7];
uint8_t ws_bcd_to_dec(uint8_t v);
uint8_t ws_dec_to_bcd(uint8_t v);
uint8_t ws_hex_byte(char high, char low);
bool ws_scan_marker(const char *text, const char *marker, const char *format, ...);
void ws_datetime_to_str(char *out, size_t len, datetime_t t);
datetime_t ws_datetime_add_seconds(datetime_t t, uint32_t add);
void ws_url_decode(char *s);
bool ws_get_query_arg(httpd_req_t *req, const char *name, char *out, size_t out_len);
