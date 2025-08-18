#ifndef CAN_DATABASE_H
#define CAN_DATABASE_H

#include "stm32f1xx_hal.h"
#include "app_system_variables.h"

//#define CAN_ID_ENGINE_START         0x123

#define CAN_DLC_GENERIC             0x08

extern uint8_t TxData_EngineStart[CAN_DLC_GENERIC];
extern uint8_t TxData_EngineStop[CAN_DLC_GENERIC];
extern uint8_t TxData_TurnOnRadio[CAN_DLC_GENERIC];
extern uint8_t TxData_Comfort_Mode[CAN_DLC_GENERIC];
extern uint8_t TxData_Eco_Mode[CAN_DLC_GENERIC];        
extern uint8_t TxData_Sport_Mode[CAN_DLC_GENERIC];      
extern uint8_t TxData_Super_Sport_Mode[CAN_DLC_GENERIC];
extern uint8_t TxData_TurnOnSportESCOff[CAN_DLC_GENERIC];
extern uint8_t TxData_TurnOnWhipers[CAN_DLC_GENERIC];
extern uint8_t TxData_Whipers_CleanSpray[CAN_DLC_GENERIC];
extern uint8_t TxData_SteerPosition[CAN_DLC_GENERIC];

void can_receive_handler(const CAN_RxHeaderTypeDef *header, const uint8_t *data);

// void decode_RPM(const uint8_t *data);
// void decode_selected_gear(const uint8_t *data);
// void decode_oil_temp(const uint8_t *data);
// void decode_current_speed(const uint8_t *data);

#endif