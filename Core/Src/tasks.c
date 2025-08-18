#include "tasks.h"

// Actual task implementations: task executed every 20ms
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

                    if(g_engine_status.engine_on != true)
                    {
                        status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_EngineStart, &TxMailbox);
                        g_engine_status.engine_on = true;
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

                    }else
                    {
                        status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_EngineStop, &TxMailbox);
                        g_engine_status.engine_on = false;
                    }

                    if(status == HAL_ERROR)
                    {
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

// task executed every 120ms
void send_can_task(){ 
    
    // TODO: BASED ON SPEED ADJUST STERRING RATIO 
    /*
        input speed of a car get from CAN
        output: adjusted steering wheel position to speed

        4,15:1 - basig adjustment so 135' on steer is 35' on inside and 30 on outside wheel

        higher speed -> higher ration - 8:1    - 135':16,875' on wheel
        lower speed  -> lower ration  - 1,15:1 - 40,3':35' u need less rotate steer to get position
        
        steering wheel - max on side 135' so 270 degree max
        on wheel from wiki - ackerman so 35' inside and 30' ouside wheel
    */

    TxHeader.DLC = CAN_DLC_GENERIC; // data length
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.StdId = 0x123;

    uint32_t adc_value;
    HAL_StatusTypeDef message_status;
    uint8_t full_byte_cntr = 0;

    CAN_TxHeaderTypeDef TxHeaderBis;
    TxHeaderBis.DLC = CAN_DLC_GENERIC; // data length
    TxHeaderBis.IDE = CAN_ID_STD;
    TxHeaderBis.RTR = CAN_RTR_DATA;
    TxHeaderBis.StdId = 0x100;
    int flag = 0;

    // === Potentiometer ADC Read of steer position ===
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
      adc_value = HAL_ADC_GetValue(&hadc1); // 0–4095
      if(adc_value>4000){
        // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
        flag = 1;
      }
    }
    // convert data from dec to hex array 0-4095 - full_byte_cntr*0xFF+rest_provided = adc_value
    while(adc_value>0xFF){

        adc_value -= 0xFF;
        full_byte_cntr++;
    }
    TxData_SteerPosition[0] = full_byte_cntr;
    TxData_SteerPosition[1] = adc_value;

    message_status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_SteerPosition, &TxMailbox);
    if(flag==1){
        HAL_CAN_AddTxMessage(&hcan, &TxHeaderBis, TxData_SteerPosition, &TxMailbox);
        flag = 0;
    }

    if(message_status != HAL_OK){
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
    }

    // ================================================
    
}

void read_can_messages(void)
{
    // read can messages
}

// void read_button_task(void)
// {
//     // Read button states
// }