#ifndef UART_TYPES_H
#define UART_TYPES_H
#include <stdbool.h>
#include <stdint.h>
enum UART_STANDARD_BAUDS {
    UART_110 = 0, UART_300 = 1, UART_600 = 2, UART_1200 = 3,
    UART_2400 = 4, UART_4800 = 5, UART_9600 = 6, UART_14400 = 7,
    UART_19200 = 8, UART_38400 = 9, UART_57600 = 10, UART_115200 = 11,
    UART_230400 = 12, UART_460800 = 13, UART_921600 = 14
};
#endif
