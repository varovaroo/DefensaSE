// Cabecera uart.h
// licencia Apache2 Copyright 2026 Joaquín Cuéllar <p22cupaj@uco.es>

#ifndef _UART_H_
#define _UART_H_

#include <stdint.h>

enum{
    ERR_UART_OK = 0,
    ERR_UART_INVALID_UART,
    ERR_UART_INVALID_BAUDS,
    ERR_UNKNOWN
};

typedef struct lpcUart
{
    uint8_t uart_id;
    uint8_t configured;
    uint32_t bauds;
} lpc_uart;


uint8_t uart_init(uint8_t uartId, uint32_t bauds, lpc_uart* myUart);

void uart_print(lpc_uart* myUart, const char *myString);
void uart_putChar(lpc_uart* myUart, char s);

#endif