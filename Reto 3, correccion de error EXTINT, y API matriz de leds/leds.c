#include <stdint.h>
#include "lpc2378.h"
#include "leds.h"

void leds_init(void)
{
    PINSEL4 &= ~(0xFFFFu);              // Cada pin usa 2 bits en PINSEL4, los 16 bits menos significativos, para configurar los pines P2.0 a P2.7 como GPIO
    FIO2DIR0 |= LEDS_ALL;               // Los 8 bits bajos del puerto 2 como salidas
    leds_clear();
}   

void leds_write(uint8_t value)
{
    FIO2CLR0 = LEDS_ALL & ~(value);     // Apagamos los que estén a 0
    FIO2SET0 = value;                   // Encendemos los que estén a 1    
}     

void leds_on(uint8_t mask)
{
    FIO2SET0 = mask;
}

void leds_off(uint8_t mask)
{
    FIO2CLR0 = mask;
}

void leds_clear(void)
{
    FIO2CLR0 = LEDS_ALL;
}