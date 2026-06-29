#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "wifi.h"
#include "udp.h"
#include "uart.h"

static const char *TAG = "MAIN";

/* ===========================
   Optional debug task
   =========================== */
static void debug_task(void *arg)
{
    while (1) {
        ESP_LOGI(TAG, "SYSTEM ALIVE");
        vTaskDelay(pdMS_TO_TICKS(1000));
        //uart_send_test(); 
    }
}

/* ===========================
   app_main
   =========================== */
void app_main(void)
{
    ESP_LOGI(TAG, "BOOT");
    /* Init modules */
    wifi_init();
    udp_init_start();
    uart_init();
    //test_all_channels();
    xTaskCreate(udp_task, "udp_task", 4096, NULL, 5, NULL);
    xTaskCreate(debug_task, "debug_task", 2048, NULL, 1, NULL);
        ESP_LOGI(TAG, "SYSTEM READY");
    //xTaskCreate(uart_receive_task, "uart_rx", 2048, NULL, 5, NULL);
    
}

