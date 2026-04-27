#ifndef MY_UART_H
#define MY_UART_H

#include "main.h"

#define ARROW_BIT   0x03
#define ARROW_BLINK_BIT   2
#define OVERLOAD_BIT   3
#define RUN_STATUS_BIT   4
#define DOOR_STATUS_BIT   5
#define VIOCE_STATUS_BIT   7

void uart_thread_entry(void *parameter);

#endif
