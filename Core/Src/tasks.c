#include "tasks.h"

// Actual task implementations:
void check_buttons(void){

    TxHeader.DLC = CAN_DLC_GENERIC; // data length
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.StdId = 0x123;

    HAL_StatusTypeDef status = HAL_ERROR;

    for (int i = 0; i < NUM_BUTTONS; i++) {
        uint16_t button_counter = buttons[i].state>>1;
        uint8_t sample = HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin);
        switch (i) {

            case 0: 
                button_counter = buttons[i].state>>=1;
                sample = HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin);
                if (sample == GPIO_PIN_RESET) {
                    // button is clicked - count and set state
                    button_counter++;   
                    buttons[i].state|=0x01;
                    buttons[i].state |= (button_counter<<1);
                }else{
                    // clear state button - now button is not clicked
                    buttons[i].state &= (~0x1); 
                }
                //single click - needs to count 2
                if(button_counter > BUTTON_SINGLE_CLICK && button_counter < BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_EngineStart, &TxMailbox);
                    // imitation of starter signs
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
                    HAL_Delay(100);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
                    HAL_Delay(100);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
                    HAL_Delay(100);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
                    HAL_Delay(100);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
                    HAL_Delay(100);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
                    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);

                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                }
                //click&hold - needs to be hold for a almost second so 300count 1sec
                if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnOnRadio, &TxMailbox);
                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    buttons[i].state = 0x0;
                }

                break;
            case 1:
                button_counter = buttons[i].state>>=1;
                sample = HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin);
                if (sample == GPIO_PIN_RESET) {
                    // button is clicked - count and set state
                    button_counter++;                        
                    buttons[i].state|=0x01;
                    buttons[i].state |= (button_counter<<1);
                }else{
                    // clear state button - now button is not clicked
                    buttons[i].state &= (~0x1); 
                }

                //single click - needs to count 10
                if(button_counter > BUTTON_SINGLE_CLICK && button_counter < BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0)){
                    //status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_SwitchDriveMode, &TxMailbox);
                    status = DriveModeFSM_Switch();
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                }

                //click&hold - needs to be hold for a almost second so 300count 1sec
                if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnOnSportESCOff, &TxMailbox);
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    buttons[i].state = 0x0;
                }
                break;

            case 2:

                button_counter = buttons[i].state>>=1;
                sample = HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin);
                if (sample == GPIO_PIN_RESET) {
                    // button is clicked - count and set state
                    button_counter++;                        
                    buttons[i].state|=0x01;
                    buttons[i].state |= (button_counter<<1);
                }else{
                    // clear state button - now button is not clicked
                    buttons[i].state &= (~0x1); 
                }

                //single click - needs to count 10
                if(button_counter > BUTTON_SINGLE_CLICK && button_counter < BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0)){
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnOnWhipers, &TxMailbox);
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                }

                //click&hold - needs to be hold for a almost second so 300count 1sec
                if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Whipers_CleanSpray, &TxMailbox);
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    buttons[i].state = 0x0;
                }
                break;
        }
    }
}

// void provide_details_about_RPM(void)
// {
//     // Send CAN message
// }

// void read_button_task(void)
// {
//     // Read button states
// }