#pragma once
#include <avr/io.h>
#include <stdint.h>

#define INPUT 1
#define INPUT_PULL_UP 2
#define OUTPUT 3
#define LED1 PB5
#define LED2 PB4
#define LED3 PB3
#define LED4 PB2

void setupPin(volatile uint8_t *PORTx, volatile uint8_t *DDRx, uint8_t pin,
              uint8_t mode);
