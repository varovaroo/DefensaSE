#include <stdint.h>
#include "lpc2378.h"
#include "uart.h"
#include "leds.h"
// ventana antirrebote en ms: los rebotes de un pulsador duran unos pocos ms
#define DEBOUNCE_MS 50u
volatile uint8_t flags;
// 1 mientras la ventana antirrebote, los flancos se ignoran
volatile uint8_t debouncing;

const char *uint8_tToString(uint8_t number)
{
    static char sNumber[4];
    /*
    El buffer era de 3 bytes y no habia sitio para el '\0', por tanto leía fuera del array
    Se amplia a 4 y se agrega el carácter nulo
    */
    if (number >= 100)
    {
        sNumber[0] = (number / 100) + '0';
        number %= 100;
        if (number >= 10)
            sNumber[1] = (number / 10) + '0';
        else
            sNumber[1] = '0';
        number %= 10;
        sNumber[2] = number + '0';
        sNumber[3] = 0; // Carácter nulo
    }
    else if (number >= 10)
    {
        sNumber[0] = (number / 10) + '0';
        number %= 10;
        sNumber[1] = number + '0';
        sNumber[2] = 0;
    }
    else
    {
        sNumber[0] = number + '0';
        sNumber[1] = 0;
        sNumber[2] = 0;
    }

    return sNumber;
}

void delay_ms(uint32_t ms)
{
    if (ms == 0u)
        return;

    T0TCR = 2u;
    T0TCR = 1u;
    while (T0TC < ms)
    {
        // Espera activa
    }

    T0TCR = 0u;
}

/* Required by startup.S */
void irq_handler_c(void)
{
    if (VICIRQStatus & (1u << 14))
    {
        EXTINT = (1u << 0); // borramos la causa de la interrupción, para evitar que IRQ se quede pillada
        if (!debouncing)
        {
            debouncing = 1;
            flags |= (1u << 0);
            T0TCR = (1 << 1); // reseteamos el timer0
            T0TCR = (1 << 0); // habilitamos el timer0
        }
    }

    // TIMER0: ha pasado la ventana de antirrebote
    if (VICIRQStatus & (1u << 4))
    {
        T0IR = 255u;         // borra el flag del timer
        T0TCR = 0u;          // paramos el timer
        EXTINT |= (1u << 0); // descartamos los flancos de rebote
        debouncing = 0;      // el boton vuelve a contar
    }
}

/* Required by startup.S */
void fiq_handler_c(void)
{
    for (;;)
    {
    }
}

int main(void)
{
    leds_init();

    // P2.10 como EINT0: bits 20 y 21 del PINSEL4
    PINSEL4 &= ~(3u << 20);
    PINSEL4 |= (1u << 20);

    FIO2DIR1 &= ~(1 << 2);
    PINMODE4 &= ~(3u << 20);

    lpc_uart myUart1;
    uint8_t err = uart_init(1, 9600, &myUart1);
    if (err == ERR_UART_OK)
    {
        leds_on(1u << 0); // LED0: UART configurada
    }
    else if (err == ERR_UART_INVALID_UART)
    {
        leds_on(1u << 1); // LED1: UART inválida
    }
    else if (err == ERR_UART_INVALID_BAUDS)
    {
        leds_on(1u << 2); // LED2: baudios inválidos
    }
    else
        leds_on(1u << 3); // LED3: error desconocido
    if (myUart1.configured)
        uart_print(&myUart1, "hola, versión final 1!\r\n");

    EXTMODE |= (1u << 0); // EXTMODE decide cómo se dispara EINT0. Con 0 es por nivel y con 1 es por flanco.
    // EXTMODE tenía el bit 0 a 0, de modo que la IRQ se redisparaba mientras el botón seguía pulsado y el contador se incrementaba varias veces por pulsación.
    // Se pone a 1 (flanco)
    EXTPOLAR &= ~(1u << 0); // flanco de bajada= pulsacion (pull-up)
    EXTINT = (1u << 0);     // limpiamos el EXTINT
    VICIntSelect &= ~(1u << 14);

    uint8_t counter = 0;

    // TIMER0 como temporizador antirrebote
    PCLKSEL0 &= ~(1u << 3);
    PCLKSEL0 |= (1u << 2); // PCLK del timer = 4Mhz
    T0PR = 3999u;

    T0MR0 = DEBOUNCE_MS;        // comparamos con la ventana de antirrebote
    T0MCR = 3u;                 // interrupcion y reset del timer
    T0TCR = (1 << 1);           // contador a 0
    T0IR = 255u;                // limpiamos el flag
    VICIntSelect &= ~(1u << 4); // IRQ para timer0
    flags = 0;
    debouncing = 0;
    // habilitamos la interrupción por EINT0
    VICIntEnable |= (1u << 14);
    // habilitamos la interrupción por timer0
    VICIntEnable |= (1u << 4);
    while (1)
    {
        if (flags)
        {
            if (flags & (1u << 0))
                uart_print(&myUart1, "botón pulsado!\r\n ");
            counter++;
            leds_write(counter); // contador en binario en los leds
            uart_print(&myUart1, "printing number: ");
            uart_print(&myUart1, uint8_tToString(counter));
            uart_print(&myUart1, "\r\n");
            flags = 0;
        }
        else
        {
            // modo idle: el procesador se pone a dormir hasta la siguiente interrupción, para ahorrar energía
            PCON |= (1u << 0);
        }
    }
    return 0;
}