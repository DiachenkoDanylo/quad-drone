#include "driver/uart.h"
#include "uart.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/projdefs.h"
#include "hal/uart_types.h"
#include "soc/clk_tree_defs.h"
#include <stdio.h>
#include <string.h>
#include "driver/gpio.h"

#define UART_PORT UART_NUM_1
#define RX_PIN GPIO_NUM_5
#define TX_PIN GPIO_NUM_6
#define LED_PIN GPIO_NUM_8

void uart_init(void){
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, 1024, 1024, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT,TX_PIN,RX_PIN,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE));
}

void uart_send(formatted_message msg){
    char buffer[80];
    //gpio_set_level(LED_PIN, 1); 
    //printf("BEFORE MESSAGE  = %d,%d,%d,%d,%d",msg.lx,msg.ly, msg.rx, msg.ry, msg.cmd);
    snprintf(buffer, sizeof(buffer),"%d,%d,%d,%d,%d\n", msg.lx, msg.ly, msg.rx, msg.ry, msg.cmd); 
    uart_write_bytes(UART_PORT, buffer, strlen(buffer));
    //gpio_set_level(LED_PIN, 0); 
}
void uart_send_test()
{
    char buffer[80];
    snprintf(buffer, sizeof(buffer), "%d\n", 1234);
    uart_write_bytes(UART_PORT, buffer, strlen(buffer));
    
}
void uart_receive_task(void *arg){
    uint8_t data[128];

    while(1){
        int len = uart_read_bytes(
                UART_PORT, data, sizeof(data) - 1,
                pdMS_TO_TICKS(100));
        if(len > 0){
            data[len] = '\0';
            //printf("RX: %s\n",data);
        }
    }
}
