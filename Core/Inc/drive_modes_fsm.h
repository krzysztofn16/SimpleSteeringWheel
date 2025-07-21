#ifndef __DRIVE_MODES_FSM_H
#define __DRIVE_MODES_FSM_H

#include "main.h"
#include "can_database.h"

typedef enum {
    DRIVE_MODE_COMFORT = 0,
    DRIVE_MODE_ECO,
    DRIVE_MODE_SPORT
} DriveMode_t;

void DriveModeFSM_Init(void);
HAL_StatusTypeDef DriveModeFSM_Switch(void);
void DriveModeFSM_SwitchSuperSport(void);
DriveMode_t DriveModeFSM_GetDriveMode(void);

#endif /* __DRIVE_MODES_FSM_H */