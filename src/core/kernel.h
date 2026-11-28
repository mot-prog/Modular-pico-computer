#pragma once
#include <avr/io.h>
#include <stdint.h>

#define STACK_SIZE 128
#define MAX_TASKS 4
#define TICK_PERIOD_MS 20

typedef enum { TASK_READY, TASK_SLEEPING } TaskState;

// Task Control Block
typedef struct {
  uint16_t sp;
  uint8_t stack[STACK_SIZE]; // Pile réservée dans la structure
  void (*func)(void);        // Pointeur vers la fonction
  TaskState state;           // État de la tâche
  uint16_t sleepTicks;       // Compteur de sommeil
} TCB;

extern TCB taskTable[MAX_TASKS];
extern uint8_t taskCount;
extern volatile TCB *pxCurrentTCB;

void initTimer1(void);
void createTask(void (*func)(void));
void taskSleepMs(uint16_t ms);

#define SAVE_REGISTERS()                                                       \
  asm volatile("push r0 \n\t"                                                  \
               "in r0, __SREG__ \n\t"                                          \
               "push r0 \n\t"                                                  \
               "push r1 \n\t"                                                  \
               "clr r1 \n\t"                                                   \
               "push r2 \n\t"                                                  \
               "push r3 \n\t"                                                  \
               "push r4 \n\t"                                                  \
               "push r5 \n\t"                                                  \
               "push r6 \n\t"                                                  \
               "push r7 \n\t"                                                  \
               "push r8 \n\t"                                                  \
               "push r9 \n\t"                                                  \
               "push r10 \n\t"                                                 \
               "push r11 \n\t"                                                 \
               "push r12 \n\t"                                                 \
               "push r13 \n\t"                                                 \
               "push r14 \n\t"                                                 \
               "push r15 \n\t"                                                 \
               "push r16 \n\t"                                                 \
               "push r17 \n\t"                                                 \
               "push r18 \n\t"                                                 \
               "push r19 \n\t"                                                 \
               "push r20 \n\t"                                                 \
               "push r21 \n\t"                                                 \
               "push r22 \n\t"                                                 \
               "push r23 \n\t"                                                 \
               "push r24 \n\t"                                                 \
               "push r25 \n\t"                                                 \
               "push r26 \n\t"                                                 \
               "push r27 \n\t"                                                 \
               "push r28 \n\t"                                                 \
               "push r29 \n\t"                                                 \
               "push r30 \n\t"                                                 \
               "push r31 \n\t");

#define RESTORE_REGISTERS()                                                    \
  asm volatile("pop r31 \n\t"                                                  \
               "pop r30 \n\t"                                                  \
               "pop r29 \n\t"                                                  \
               "pop r28 \n\t"                                                  \
               "pop r27 \n\t"                                                  \
               "pop r26 \n\t"                                                  \
               "pop r25 \n\t"                                                  \
               "pop r24 \n\t"                                                  \
               "pop r23 \n\t"                                                  \
               "pop r22 \n\t"                                                  \
               "pop r21 \n\t"                                                  \
               "pop r20 \n\t"                                                  \
               "pop r19 \n\t"                                                  \
               "pop r18 \n\t"                                                  \
               "pop r17 \n\t"                                                  \
               "pop r16 \n\t"                                                  \
               "pop r15 \n\t"                                                  \
               "pop r14 \n\t"                                                  \
               "pop r13 \n\t"                                                  \
               "pop r12 \n\t"                                                  \
               "pop r11 \n\t"                                                  \
               "pop r10 \n\t"                                                  \
               "pop r9 \n\t"                                                   \
               "pop r8 \n\t"                                                   \
               "pop r7 \n\t"                                                   \
               "pop r6 \n\t"                                                   \
               "pop r5 \n\t"                                                   \
               "pop r4 \n\t"                                                   \
               "pop r3 \n\t"                                                   \
               "pop r2 \n\t"                                                   \
               "pop r1 \n\t"                                                   \
               "pop r0 \n\t"                                                   \
               "out __SREG__, r0 \n\t"                                         \
               "pop r0 \n\t");
