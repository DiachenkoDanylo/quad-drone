#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"

#include "wifi.h"

static const char *TAG = "WIFI";

/* ===========================
   CONFIG
   =========================== */
#define WIFI_SSID "346"
#define WIFI_PASS "77777777"
#define MAX_RETRY 5

/* ===========================
   STATE
   =========================== */
static EventGroupHandle_t wifi_group;

#define WIFI_OK   BIT0
#define WIFI_FAIL BIT1

static int retry = 0;
static int initialized = 0;

/* ===========================
   EVENT HANDLER (C ONLY)
   =========================== */
static void wifi_handler(void *arg,
                         esp_event_base_t event_base,
                         int32_t event_id,
                         void *event_data)
{
    if (event_base == WIFI_EVENT) {

        if (event_id == WIFI_EVENT_STA_START) {
            esp_wifi_connect();
            ESP_LOGI(TAG, "connecting...");
        }

        if (event_id == WIFI_EVENT_STA_DISCONNECTED) {

            if (retry < MAX_RETRY) {
                retry++;
                ESP_LOGW(TAG, "retry %d/%d", retry, MAX_RETRY);
                esp_wifi_connect();
            } else {
                xEventGroupSetBits(wifi_group, WIFI_FAIL);
                ESP_LOGE(TAG, "failed");
            }
        }
    }

    if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {

        ip_event_got_ip_t *event = (ip_event_got_ip_t *) event_data;

        ESP_LOGI(TAG, "\n\nIP ADDRESS ESP32: " IPSTR, IP2STR(&event->ip_info.ip));

        retry = 0;
        xEventGroupSetBits(wifi_group, WIFI_OK);
    }
}

/* ===========================
   INIT
   =========================== */
void wifi_init(void)
{
    if (initialized) {
        ESP_LOGW(TAG, "already init");
        return;
    }
    initialized = 1;

    /* NVS (CRITICAL) */
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {

        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

    wifi_group = xEventGroupCreate();

    /* network stack */
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_sta();

    /* wifi driver */
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    /* events */
    ESP_ERROR_CHECK(esp_event_handler_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_handler,
        NULL
    ));

    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT,
        IP_EVENT_STA_GOT_IP,
        &wifi_handler,
        NULL
    ));

    /* config */
    wifi_config_t wifi_config = { 0 };
    strcpy((char *)wifi_config.sta.ssid, WIFI_SSID);
    strcpy((char *)wifi_config.sta.password, WIFI_PASS);
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "wifi init done");
}

