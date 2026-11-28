#include "kernel.h"
#include "../drivers/gpio.h"
#include <avr/interrupt.h>

#define TIMER_PRESCALER 1024UL
#define F_CPU 16000000UL
#define OCR1A_VALUE (F_CPU / (TIMER_PRESCALER * (1000UL / TICK_PERIOD_MS)) - 1)

static void updateTaskTimers(void);
static void scheduler(void);

TCB taskTable[MAX_TASKS];
uint8_t taskCount = 0;
static uint8_t currentTaskIndex = 0;
volatile TCB *pxCurrentTCB = 0;

void initTimer1(void) {
  cli(); // disable interrupts

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = OCR1A_VALUE;

  // CTC mode
  TCCR1B |= (1 << WGM12);

  // Prescaler 1024
  TCCR1B |= (1 << CS12) | (1 << CS10);

  TIMSK1 |= (1 << OCIE1A);

  sei();
}

// Timer1 interrupt
ISR(TIMER1_COMPA_vect, ISR_NAKED) {
  /* Save the context of the interrupted task */
  SAVE_REGISTERS();
  pxCurrentTCB->sp = SP;
  /* Call to the scheduler */
  scheduler();
  PORTB ^= (1 << LED4);
  SP = pxCurrentTCB->sp;
  /* Retrieve the context of the re-activated task */
  RESTORE_REGISTERS();
  asm volatile("reti");
}

void createTask(void (*func)(void)) {
  TCB *tcb = &taskTable[taskCount];
  tcb->func = func;
  tcb->state = TASK_READY;
  tcb->sleepTicks = 0;

  uint16_t oldSP = SP;

  // Switch to the top of the task's stack
  SP = (uint16_t)&tcb->stack[STACK_SIZE - 1];

  uint16_t address = (uint16_t)func;
  asm volatile("push %0" : : "r"(address & 0x00FF));
  asm volatile("push %0" : : "r"((address & 0xFF00) >> 8));

  // We push the registers onto this stack.
  SAVE_REGISTERS();

  tcb->sp = SP;
  SP = oldSP;

  taskCount++;
}

static void scheduler(void) {
  if (taskCount == 0)
    return;

  updateTaskTimers();

  for (uint8_t i = 0; i < taskCount; i++) {
    currentTaskIndex = (currentTaskIndex + 1) % taskCount;
    if (taskTable[currentTaskIndex].state == TASK_READY) {
      pxCurrentTCB = &taskTable[currentTaskIndex];
      return;
    }
  }
}

// Decrements the sleep counter of all sleeping tasks
static void updateTaskTimers(void) {
  for (uint8_t i = 0; i < taskCount; i++) {
    if (taskTable[i].sleepTicks > 0) {
      taskTable[i].sleepTicks--;
      if (taskTable[i].sleepTicks == 0) {
        taskTable[i].state = TASK_READY;
      }
    }
  }
}

// Function called by a task to fall asleep
void taskSleepMs(uint16_t ms) {
  // Compute the number of ticks (rounding up, 1 tick = 20 ms)
  uint16_t ticks = (ms + TICK_PERIOD_MS - 1) / TICK_PERIOD_MS;
  if (ticks == 0)
    ticks = 1;

  // We capture the pointer to the current task's TCB
  // so as not to depend on future changes to pxCurrentTCB
  volatile TCB *thisTask = pxCurrentTCB;

  cli(); // We guarantee the write
  thisTask->sleepTicks = ticks;
  thisTask->state = TASK_SLEEPING;
  sei();

  while (thisTask->sleepTicks > 0) {
    // Runs until TIMER1 hands control back to the scheduler.
    // Task ignored by the processor until the scheduler gives it back
    // access
  }
}
