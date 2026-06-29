#include "usart.h"
#include "stm32f4xx.h"
#include "stm32f4xx_hal_uart.h"
#include "stdio.h"

static char rx_buffer[64];
static uint8_t idx = 0;
static uint8_t packet_ready = 0;
static rc_input_t last_rc;
static uint8_t rx_byte;
static UART_HandleTypeDef* _huart;

void usart_rx_byte(uint8_t byte)
{
    if(byte == '\n')
    {
        rx_buffer[idx] = 0;
    //    printf("PACKET : %s\r\n",rx_buffer);
        idx = 0;
        packet_ready = 1;
    }
    else
    {
        if(idx < sizeof(rx_buffer) - 1)
        {
            rx_buffer[idx++] = byte;
            packet_ready = 0;
        }
    }
}

uint8_t usart_get_rc(rc_input_t *out)
{
    if (!packet_ready) return 0;
    rc_parse_message(rx_buffer, &last_rc);
    packet_ready = 0;
    *out = last_rc;
    return 1;
}

// ─── UART RX Interrupt ───────────────────────────────────────────────────────
// Receives one byte at a time, re-arms itself.
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        usart_rx_byte(rx_byte);
        HAL_UART_Receive_IT(_huart, &rx_byte, 1);
    }
}

void usart_rc_init(UART_HandleTypeDef *huart){
    _huart = huart;
    HAL_UART_Receive_IT(_huart, &rx_byte, 1);
}

