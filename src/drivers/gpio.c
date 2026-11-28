#include "gpio.h"
#include <avr/io.h>

void setupPin(volatile uint8_t *PORTx, volatile uint8_t *DDRx, uint8_t pin,
              uint8_t mode) {
  switch (mode) {
  case INPUT:
    *DDRx &= ~(1 << pin);
    break;
  case INPUT_PULL_UP:
    *DDRx &= ~(1 << pin);
    *PORTx |= (1 << pin);
    break;
  case OUTPUT:
    *DDRx |= (1 << pin);
    break;
  }
}
