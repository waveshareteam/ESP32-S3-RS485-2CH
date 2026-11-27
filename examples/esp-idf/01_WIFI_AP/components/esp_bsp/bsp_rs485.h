#pragma once
#include "bsp_common.h"
esp_err_t bsp_rs485_init(void);
esp_err_t bsp_rs485_send(unsigned channel, const uint8_t *data, size_t length);
esp_err_t bsp_rs485_set_baud(unsigned channel, uint32_t baud);
uint32_t bsp_rs485_get_baud(unsigned channel);
void bsp_rs485_set_format(unsigned channel, bool hex);
esp_err_t bsp_rs485_log(httpd_req_t *req, unsigned channel);
