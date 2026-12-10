#include <stdint.h>
#include "lpc2378.h"
#include "uart.h" 

static uint32_t validBauds[2] = {9600, 115200};
static uint8_t validBaudsSize = 2;

static uint8_t checkBauds(uint32_t bauds)
{
    uint8_t ret = ERR_UART_INVALID_BAUDS;
    for(uint8_t index = 0; index < validBaudsSize; index++)
    {
        if(bauds == validBauds[index])
            ret = ERR_UART_OK;
    }
    return ret;
}

static uint8_t configureUart(lpc_uart* myUart)
{
    uint8_t ret = ERR_UART_OK;
    if(myUart->uart_id == 0)
    {
        ret = ERR_UART_INVALID_UART;
    }
    else if(myUart->uart_id == 1)
    {
        U1LCR = (3u << 0) | (1u << 7);
        if(myUart->bauds == 9600)
        {
            U1DLM = 0;
            U1DLL = 26u;
            U1FDR = 0x10;
        }
        else if(myUart->bauds == 115200)
        {
            U1DLM = 0;
            U1DLL = 2u;
            U1FDR |= 0x01;
            U1FDR |= (12u << 4);
            U1FDR = 0x10;
        }
        U1LCR = (3u << 0);
        myUart->configured = 1;
    }
    else
        ret = ERR_UART_INVALID_UART;
    return ret;
}

uint8_t uart_init(uint8_t uartId, uint32_t bauds, lpc_uart* myUart)
{
    uint8_t ret = ERR_UART_OK;
    myUart->configured = 0;
    myUart->uart_id = uartId;
    myUart->bauds = bauds;

    ret = checkBauds(myUart->bauds);

    if(ret == ERR_UART_OK)
    {
        if(myUart->uart_id == 1) //uart 1
        {
            PINSEL0 &= ~(1u << 31);
            PINSEL0 |= (1u << 30);
            PINSEL1 &= ~(1u << 1);
            PINSEL1 |= (1u << 0);
        }
        else
            ret = ERR_UART_INVALID_UART;
    }
    if(ret == ERR_UART_OK)
    {
        PCLKSEL0 &= ~(1u << 9);
        PCLKSEL0 |= (1u << 8);      
        ret = configureUart(myUart);
    }

    return ret;
}

void uart_print(lpc_uart* myUart, const char *myString)
{
    while (*myString) {
        uart_putChar(myUart, *myString++);
    }

    return;
}
void uart_putChar(lpc_uart* myUart, char s)
{
    if(myUart->uart_id == 1)
    {
        while ((U1LSR & (1u << 5)) == 0u) {}
        U1THR = s;
    }
    return;
}