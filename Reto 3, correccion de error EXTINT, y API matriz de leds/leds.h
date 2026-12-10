#ifndef _LEDS_H_
#define _LEDS_H_

#include <stdint.h>

#define LEDS_ALL 0xFFu

void leds_init(void);               // Los pines P2.0 al P2.7 como GPIO de salida y los apaga
void leds_write(uint8_t value);     // Muestra 'value' en binario
void leds_on(uint8_t mask);         // Enciende los leds de la mascara
void leds_off(uint8_t mask);        // apaga los leds de la mascara
void leds_clear(void);              // Apaga todos los leds de la mascara

#endif
