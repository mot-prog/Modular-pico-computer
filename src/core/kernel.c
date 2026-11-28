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
  cli(); // désactive les interruptions

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = OCR1A_VALUE;

  // Mode CTC
  TCCR1B |= (1 << WGM12);

  // Prescaler 1024
  TCCR1B |= (1 << CS12) | (1 << CS10);

  TIMSK1 |= (1 << OCIE1A);

  sei();
}

// Interruption du Timer1
ISR(TIMER1_COMPA_vect, ISR_NAKED) {
  /* Sauvegarde du contexte de la tâche interrompue */
  SAVE_REGISTERS();
  pxCurrentTCB->sp = SP;
  /* Appel à l'ordonnanceur */
  scheduler();
  PORTB ^= (1 << LED4);
  SP = pxCurrentTCB->sp;
  /* Récupération du contexte de la tâche ré-activée */
  RESTORE_REGISTERS();
  asm volatile("reti");
}

void createTask(void (*func)(void)) {
  TCB *tcb = &taskTable[taskCount];
  tcb->func = func;
  tcb->state = TASK_READY;
  tcb->sleepTicks = 0;

  uint16_t oldSP = SP;

  // Bascule sur le sommet de la pile de la tâche
  SP = (uint16_t)&tcb->stack[STACK_SIZE - 1];

  uint16_t address = (uint16_t)func;
  asm volatile("push %0" : : "r"(address & 0x00FF));
  asm volatile("push %0" : : "r"((address & 0xFF00) >> 8));

  // On empile les registres sur cette pile.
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

// Décrémente le sommeil de toutes les tâches endormies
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

// Fonction appelée par une tâche pour s'endormir
void taskSleepMs(uint16_t ms) {
  // Calcul du nombre de ticks (arrondi supérieur, 1 tick = 20 ms)
  uint16_t ticks = (ms + TICK_PERIOD_MS - 1) / TICK_PERIOD_MS;
  if (ticks == 0)
    ticks = 1;

  // On capture le pointeur vers le TCB de la tâche courante
  // pour ne pas dépendre des modifications futures de pxCurrentTCB
  volatile TCB *thisTask = pxCurrentTCB;

  cli(); // On garantit l'écriture
  thisTask->sleepTicks = ticks;
  thisTask->state = TASK_SLEEPING;
  sei();

  while (thisTask->sleepTicks > 0) {
    // S'execute le temps que TIMER1 rende la main au scheduler.
    // Tâche ignorée par le processeur tant que l'ordonnanceur ne lui rend pas
    // l'acccès
  }
}
