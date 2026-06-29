#include <string.h>
#include <unistd.h>
#include "uart.h"
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "lwip/sockets.h"
#include "lwip/inet.h"

#include "udp.h"

static const char *TAG = "UDP";

#define UDP_PORT 3333
#define BUF_SIZE 128

static int sock = -1;

/* ===========================
   INIT (create socket only)
   =========================== */
void udp_init_start(void)
{
    ESP_LOGI(TAG, "UDP init done (task will start socket)");
}

/* ===========================
   TASK
   =========================== */
void udp_task(void *pvParameters)
{
    char rx_buffer[BUF_SIZE];

    struct sockaddr_in addr;
    struct sockaddr_in source_addr;

    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);

    int opt = 1;

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        ESP_LOGE(TAG, "setsockopt failed");
    }

    if (sock < 0) {
        ESP_LOGE(TAG, "Unable to create socket");
        vTaskDelete(NULL);
        return;
    }
//
    
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(3333);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        ESP_LOGE(TAG, "bind failed errno=%d", errno);
        close(sock);
        sock = -1;
        vTaskDelete(NULL);
        return;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(UDP_PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        ESP_LOGE(TAG, "Socket bind failed");
        ESP_LOGE(TAG, "bind failed errno=%d", errno);

        close(sock);
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "UDP listening on port %d", UDP_PORT);

    while (1) {

        socklen_t socklen = sizeof(source_addr);

        int len = recvfrom(sock,
                           rx_buffer,
                           sizeof(rx_buffer) - 1,
                           0,
                           (struct sockaddr *)&source_addr,
                           &socklen);

        if (len < 0) {
            ESP_LOGE(TAG, "recvfrom failed");
            break;
        }

        rx_buffer[len] = 0;

        //ESP_LOGI(TAG, "RX: %s", rx_buffer);

        /* ===========================
           SIMPLE COMMAND PARSING
           =========================== */

        /* приклад: "THR:50" */
        formatted_message msg = {0}; 
       
        if (strncmp(rx_buffer, "CTRL:", 5) == 0) {
            sscanf(rx_buffer + 5, "%d,%d,%d,%d,%d", &msg.lx, &msg.ly, &msg.rx, &msg.ry, &msg.cmd);
            //ESP_LOGI(TAG, "Parsed values : %d,%d,%d,%d,%d\n", msg.lx, msg.ly, msg.rx, msg.ry, msg.cmd);
            uart_send(msg);
        }
    }

    close(sock);
    vTaskDelete(NULL);
}
