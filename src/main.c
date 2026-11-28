#include "core/kernel.h"
#include "drivers/gpio.h"
#include <avr/io.h>
// #include <util/delay.h>

void taskLED1(void) {
  while (1) {
    PORTB ^= (1 << LED1);
    taskSleepMs(500);
  }
}
void taskLED2(void) {
  while (1) {
    PORTB ^= (1 << LED2);
    taskSleepMs(1000);
  }
}
void taskLED3(void) {
  while (1) {
    PORTB ^= (1 << LED3);
    taskSleepMs(2000);
  }
}

void setup() {
  setupPin(&PORTB, &DDRB, LED1, OUTPUT);
  setupPin(&PORTB, &DDRB, LED2, OUTPUT);
  setupPin(&PORTB, &DDRB, LED3, OUTPUT);
  setupPin(&PORTB, &DDRB, LED4, OUTPUT);

  // LED Off by default
  PORTB |= (1 << LED1) | (1 << LED2) | (1 << LED3) | (1 << LED4);

  createTask(taskLED1);
  createTask(taskLED2);
  createTask(taskLED3);

  pxCurrentTCB = &taskTable[0];
  initTimer1();
}

int main(void) {
  setup();
  SP = (uint16_t)taskTable[0].sp;
  RESTORE_REGISTERS();
  asm volatile("reti");
  while (1) {
  }
  return 0;
}
