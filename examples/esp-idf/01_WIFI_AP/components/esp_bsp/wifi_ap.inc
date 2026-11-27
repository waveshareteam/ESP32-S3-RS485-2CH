static esp_err_t wifi_ap_init(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_RETURN_ON_ERROR(err, TAG, "nvs init failed");
    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "netif init failed");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "event loop failed");
    esp_netif_t *ap = esp_netif_create_default_wifi_ap();
    if (!ap) {
        return ESP_ERR_NO_MEM;
    }
    esp_netif_ip_info_t ip = {
        .ip.addr = ESP_IP4TOADDR(192, 168, 4, 1),
        .gw.addr = ESP_IP4TOADDR(192, 168, 4, 1),
        .netmask.addr = ESP_IP4TOADDR(255, 255, 255, 0),
    };
    ESP_RETURN_ON_ERROR(esp_netif_dhcps_stop(ap), TAG, "dhcp server stop failed");
    ESP_RETURN_ON_ERROR(esp_netif_set_ip_info(ap, &ip), TAG, "set ap ip failed");
    ESP_RETURN_ON_ERROR(esp_netif_dhcps_start(ap), TAG, "dhcp server start failed");

    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init), TAG, "wifi init failed");
    wifi_config_t cfg = {0};
    if (strlen(WS_AP_SSID) >= sizeof(cfg.ap.ssid) || strlen(WS_AP_PASS) >= sizeof(cfg.ap.password)) {
        return ESP_ERR_INVALID_SIZE;
    }
    memcpy(cfg.ap.ssid, WS_AP_SSID, strlen(WS_AP_SSID) + 1);
    memcpy(cfg.ap.password, WS_AP_PASS, strlen(WS_AP_PASS) + 1);
    cfg.ap.ssid_len = strlen(WS_AP_SSID);
    cfg.ap.channel = 1;
    cfg.ap.max_connection = 4;
    cfg.ap.authmode = WIFI_AUTH_WPA_WPA2_PSK;
    if (strlen(WS_AP_PASS) == 0) {
        cfg.ap.authmode = WIFI_AUTH_OPEN;
    }
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_AP), TAG, "wifi mode failed");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_AP, &cfg), TAG, "wifi config failed");
    ESP_RETURN_ON_ERROR(esp_wifi_start(), TAG, "wifi start failed");
    ESP_LOGI(TAG, "AP IP address: 192.168.4.1");
    return ESP_OK;
}

