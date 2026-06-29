#pragma once

typedef struct {
    int lx;   // -100 .. +100
    int ly;
    int rx;   // -100 .. +100
    int ry;
    int cmd;
} formatted_message;

void uart_init(void);
void uart_send(formatted_message msg);
void uart_receive_task(void *arg);
void uart_send_test();
