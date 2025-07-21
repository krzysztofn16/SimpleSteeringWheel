#include "drive_modes_fsm.h"

static DriveMode_t current_mode;

void DriveModeFSM_Init(void) {

    // restore actual state from EEPROM and if not exists then set as COMFORT
    current_mode = DRIVE_MODE_COMFORT;
    // send info that currently car is in comfort mode
    // clear some counter/timer for time of current state
}

HAL_StatusTypeDef DriveModeFSM_Switch(void) {
    HAL_StatusTypeDef status = HAL_ERROR;
    current_mode = current_mode + 1;

    switch(current_mode) {
        case DRIVE_MODE_COMFORT:
            status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Comfort_Mode, &TxMailbox);
            break;
        case DRIVE_MODE_ECO:
            status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Eco_Mode, &TxMailbox);
            break;
        case DRIVE_MODE_SPORT:
            status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Sport_Mode, &TxMailbox);
            break;
    }
    return status;
}

void DriveModeFSM_SwitchSuperSport(void) {
    current_mode = DRIVE_MODE_SPORT;
    HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Super_Sport_Mode, &TxMailbox);
    //setting up some ESC OFF

}

DriveMode_t DriveModeFSM_GetDriveMode(void) {
    return current_mode;
}
