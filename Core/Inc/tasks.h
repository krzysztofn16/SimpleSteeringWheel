#ifndef TASKS_H
#define TASKS_H

#include "stm32f1xx_hal.h"
#include "main.h"
#include "can_database.h"
#include "drive_modes_fsm.h"
#include "app_system_variables.h"
#include "math.h"
#include "string.h"
#include "drive_physics.h"

#define BUTTON_SINGLE_CLICK 1
#define BUTTON_HOLD_1sec 75 //300 - 4sec

// typedef struct real_wheel_angle{
//     float right_wheel;
//     float left_wheel;
// } Real_wheel_angle;

// PHYSICS_CALC_StatusTypeDef calculate_turn_angle_each_wheel(Real_wheel_angle *rwa);

void check_buttons(void);
void send_can_task(void);
void read_can_messages(void);

#define task1 check_buttons
#define task2 send_can_task
#define task3 read_can_messages

#endif // TASKS_H