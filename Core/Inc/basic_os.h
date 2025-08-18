#ifndef __BASIC_OS_H
#define __BASIC_OS_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
#include "tasks.h"

#define MAX_TASKS 3
#define SCHEDULE_TASK_TIMING 5
extern volatile uint8_t TaskTableExecFlags;

typedef void (*TaskFunc)(void); //TaskFunc is a type: pointer to a function that takes no arguments and returns nothing (void).
extern const TaskFunc task_table[MAX_TASKS];

/* TASKS ------------------------------------------------------------------*/
typedef enum {
    TASK_CHECK_BUTTONS_20ms = 0,
    TASK_ADJUST_DRIVE_MODE_120ms,
    TASK_320ms
} TaskID;

void StartOS(void);

#endif /* __BASIC_OS_H */