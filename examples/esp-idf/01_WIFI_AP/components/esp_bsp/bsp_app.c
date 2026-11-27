#include "bsp_app.h"
#include "bsp_rtc.h"
#include "bsp_rs485.h"
#include "bsp_web.h"
#include "bsp_ble.h"
#include "esp_check.h"

esp_err_t bsp_app_init(void)
{
    ESP_RETURN_ON_ERROR(bsp_rtc_init(), "app", "RTC init");
    ESP_RETURN_ON_ERROR(bsp_rs485_init(), "app", "RS485 init");
    ESP_RETURN_ON_ERROR(bsp_rtc_start_task(), "app", "RTC task");
    ESP_RETURN_ON_ERROR(bsp_web_init(), "app", "Wi-Fi / HTTP init");
    ESP_RETURN_ON_ERROR(bsp_ble_init(), "app", "BLE init");
    return ESP_OK;
}
