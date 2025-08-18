#include "can_database.h"

uint8_t TxData_EngineStart[CAN_DLC_GENERIC]        = {0x92, 0xC4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_EngineStop[CAN_DLC_GENERIC]         = {0x92, 0xC5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_TurnOnRadio[CAN_DLC_GENERIC]        = {0x9A, 0xD7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_Comfort_Mode[CAN_DLC_GENERIC]       = {0x9b, 0xe9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; //message increment value for drive mode
uint8_t TxData_Eco_Mode[CAN_DLC_GENERIC]           = {0x9b, 0xe9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_Sport_Mode[CAN_DLC_GENERIC]         = {0x9b, 0xe9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_Super_Sport_Mode[CAN_DLC_GENERIC]   = {0x9b, 0xe9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_TurnOnSportESCOff[CAN_DLC_GENERIC]  = {0x9b, 0xf9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_TurnOnWhipers[CAN_DLC_GENERIC]      = {0x42, 0xa4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_Whipers_CleanSpray[CAN_DLC_GENERIC] = {0x42, 0xc6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t TxData_SteerPosition[CAN_DLC_GENERIC]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

static void decode_RPM(const uint8_t *data);
static void decode_selected_gear(const uint8_t *data);
static void decode_oil_temp(const uint8_t *data);
static void decode_current_speed(const uint8_t *data);

void can_receive_handler(const CAN_RxHeaderTypeDef *header, const uint8_t *data)
{
    switch (header->StdId)
    {
        case 0x100: // RPM message info
            decode_RPM(data);
            break;
        case 0x200: // selected gear geer info
            decode_selected_gear(data);
            break;
        case 0x300: // OIL temp info
            decode_oil_temp(data);
            break;
        case 0x400:  // current speed info
            decode_current_speed(data);
            break;
        default:
        // unknown message
            break;
    }
}

static void decode_RPM(const uint8_t *data)
{
    // Assume: Byte0 = RPM_H, Byte1 = RPM_L
    uint16_t rpm = (data[0] << 8) | data[1];

    // Store in global app model or trigger some logic
    g_engine_status.rpm = rpm;
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);

    // TODO:
    // if (rpm > 6000) {
    //     trigger_overrev_warning();
    // }
}
static void decode_selected_gear(const uint8_t *data)
{
    uint8_t select_gear = data[0];

    g_engine_status.select_gear = select_gear;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_Delay(200);


    //TODO: 
    //      add some cybersecurity to cover sleected gear
}
static void decode_oil_temp(const uint8_t *data)
{
    uint8_t oil_temp = data[0];

    g_engine_status.oil_temp = oil_temp;

    //TODO: 
    //      add some diagnostics for it
}
static void decode_current_speed(const uint8_t *data)
{
    uint16_t curr_speed = (data[0] << 8) | data[1];

    if(curr_speed > UINT8_MAX)
    {
        g_engine_status.curr_speed = UINT8_MAX;
    }else{
        g_engine_status.curr_speed = curr_speed;
    }

    //TODO: 
    //      add some cybersecurity to cover sleected gear
}