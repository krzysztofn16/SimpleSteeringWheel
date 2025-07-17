#ifndef TASKS_H
#define TASKS_H

#include "stm32f1xx_hal.h"

#define BUTTON_SINGLE_CLICK 1
#define BUTTON_HOLD_1sec 75 //300 - 4sec

//ENGINE START MESSAGE
extern uint8_t TxData_EngineStart[8];

void check_buttons(void);
void send_can_task(void);
void read_button_task(void);

#define task1 check_buttons
#define task2 send_can_task
#define task3 read_button_task

#endif // TASKS_H