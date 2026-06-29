#ifndef USART_H
#define USART_H

#include <stdint.h>
#include "rc.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_uart.h"

// UART RX
void usart_rc_init(UART_HandleTypeDef* huart);

//  ISR  for every byte
void usart_rx_byte(uint8_t byte);

uint8_t usart_rc_packet_ready(void);

// lsat packet 
uint8_t usart_get_rc(rc_input_t *out);

// clear 
void usart_clear_flag(void);

#endif
