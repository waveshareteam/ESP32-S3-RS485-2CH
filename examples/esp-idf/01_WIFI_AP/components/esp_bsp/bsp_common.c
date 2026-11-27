#include "bsp_common.h"

#include <ctype.h>
#include <time.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

const char *const ws_week_names[7] = {"SUN", "Mon", "Tues", "Wed", "Thur", "Fri", "Sat"};



uint8_t ws_bcd_to_dec(uint8_t v)
{
    return (uint8_t)((v >> 4) * 10 + (v & 0x0F));
}

uint8_t ws_dec_to_bcd(uint8_t v)
{
    return (uint8_t)(((v / 10) << 4) | (v % 10));
}

bool ws_scan_marker(const char *text, const char *marker, const char *format, ...)
{
    const char *start = text ? strstr(text, marker) : NULL;
    if (!start) {
        return false;
    }

    va_list args;
    va_start(args, format);
    int ret = vsscanf(start, format, args);
    va_end(args);
    return ret == 1;
}

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

uint8_t ws_hex_byte(char high, char low)
{
    int hi = hex_nibble(high);
    int lo = hex_nibble(low);
    if (hi < 0) {
        hi = 0;
    }
    if (lo < 0) {
        lo = 0;
    }
    return (uint8_t)((hi << 4) | lo);
}

void ws_datetime_to_str(char *out, size_t len, datetime_t t)
{
    snprintf(out, len, "%u.%u.%u  %u:%u:%u  %s",
             t.year, t.month, t.day, t.hour, t.minute, t.second,
             t.dotw < 7 ? ws_week_names[t.dotw] : "?");
}

datetime_t ws_datetime_add_seconds(datetime_t t, uint32_t add)
{
    struct tm tm = {.tm_year=t.year-1900, .tm_mon=t.month-1, .tm_mday=t.day,
                    .tm_hour=t.hour, .tm_min=t.minute, .tm_sec=t.second};
    time_t seconds = mktime(&tm) + add;
    gmtime_r(&seconds, &tm);
    return (datetime_t){tm.tm_year+1900, tm.tm_mon+1, tm.tm_mday, tm.tm_wday,
                        tm.tm_hour, tm.tm_min, tm.tm_sec};
}

void ws_url_decode(char *s)
{
    char *src = s;
    char *dst = s;
    while (*src) {
        if (*src == '%' && isxdigit((unsigned char)src[1]) && isxdigit((unsigned char)src[2])) {
            *dst++ = (char)ws_hex_byte(src[1], src[2]);
            src += 3;
        } else if (*src == '+') {
            *dst++ = ' ';
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
}

bool ws_get_query_arg(httpd_req_t *req, const char *name, char *out, size_t out_len)
{
    size_t len = httpd_req_get_url_query_len(req) + 1;
    if (len <= 1 || len > HTTP_BUF_MAX) {
        return false;
    }

    char *query = malloc(len);
    if (!query) {
        return false;
    }

    bool ok = httpd_req_get_url_query_str(req, query, len) == ESP_OK &&
              httpd_query_key_value(query, name, out, out_len) == ESP_OK;
    free(query);
    if (ok) {
        ws_url_decode(out);
    }
    return ok;
}

