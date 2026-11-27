#include "bsp_app.h"
#include "esp_err.h"

void app_main(void)
{
    ESP_ERROR_CHECK(bsp_app_init());
}
