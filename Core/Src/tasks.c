#include "tasks.h"

uint8_t job_done = 0;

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
                else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnOnRadio, &TxMailbox);

                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    HAL_Delay(100);
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    HAL_Delay(100);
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
                if(button_counter > BUTTON_SINGLE_CLICK && button_counter < BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    
                    status = DriveModeFSM_Switch();
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }
                    buttons[i].state = 0x0;
                }

                //click&hold - needs to be hold for a almost second so 300count 1sec
                else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01) && job_done == 0){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_ESCOff, &TxMailbox);
                    job_done = 1;
                    HAL_Delay(100);
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    //error_check
                    if(status == HAL_ERROR){
                        error_counter++;
                    }

                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00) && job_done == 1){
                    buttons[i].state = 0x0;
                    job_done = 0;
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
                if(button_counter > BUTTON_SINGLE_CLICK && button_counter < BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    if(job_done == 0) // whipers to turn on
                    {   
                        TxData_TurnXWhipers[1] |= 0x01; 
                        status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnXWhipers, &TxMailbox);
                        job_done = 1;
                    }else{ // whipers to turn off
                        TxData_TurnXWhipers[1] = 0x00;
                        status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_TurnXWhipers, &TxMailbox);
                        job_done = 0;
                    }
                    
                    buttons[i].state = 0x0;
                }

                //click&hold - needs to be hold for a almost second so 300count 1sec
                else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x01)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET); // turn ON LED (active-low)
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData_Whipers_CleanSpray, &TxMailbox);
                    
                //click&hold - button holded and released
                }else if(button_counter>BUTTON_HOLD_1sec && ((buttons[i].state&0x01) == 0x00)){
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET); // turn OFF LED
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
    CAN_TxHeaderTypeDef TxHeaderTxData_WheelAngle;
    TxHeaderTxData_WheelAngle.DLC = CAN_DLC_GENERIC; // data length
    TxHeaderTxData_WheelAngle.IDE = CAN_ID_STD;
    TxHeaderTxData_WheelAngle.RTR = CAN_RTR_DATA;
    TxHeaderTxData_WheelAngle.StdId = 0x124;

    CAN_TxHeaderTypeDef TxHeaderTxData_TurnParams;
    TxHeaderTxData_TurnParams.DLC = CAN_DLC_GENERIC; // data length
    TxHeaderTxData_TurnParams.IDE = CAN_ID_STD;
    TxHeaderTxData_TurnParams.RTR = CAN_RTR_DATA;
    TxHeaderTxData_TurnParams.StdId = 0x125;


    uint32_t adc_value;
    HAL_StatusTypeDef message_status;
    float wheel_steer_angle;
    Real_wheel_angle real_wheel_angle;
    PHYSICS_CALC_StatusTypeDef calc_status;

    // === Potentiometer ADC Read of steer position ===
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
      adc_value = HAL_ADC_GetValue(&hadc1); // 0–4095
    }
    // claculate angle which steer is turn and convert
    calc_status = potentiometer_to_rad_conversion(adc_value, &wheel_steer_angle);

    // calculate steer ratio based on current speed
    turn_params.turn_ratio = calculate_steer_ratio();

    // calculate bicykle wheel angle from sterring wheel angle
    turn_params.bicycle_steer_angle = wheel_steer_angle/turn_params.turn_ratio;

    // calculate akerman angle for each wheel based on bicycle steer angle
    calc_status = calculate_turn_angle_each_wheel(&real_wheel_angle);

    memcpy(&TxData_WheelAngle[0],&real_wheel_angle.left_wheel, 4);
    memcpy(&TxData_WheelAngle[4],&real_wheel_angle.right_wheel, 4);
    memcpy(&TxData_TurnParams[0],&turn_params.turn_ratio, 4);

    if(g_engine_status.engine_on == true){

        message_status = HAL_CAN_AddTxMessage(&hcan, &TxHeaderTxData_WheelAngle, TxData_WheelAngle, &TxMailbox);
        message_status = HAL_CAN_AddTxMessage(&hcan, &TxHeaderTxData_TurnParams, TxData_TurnParams, &TxMailbox);

        if(message_status != HAL_OK || calc_status != PHYSICS_CALC_OK){
            Error_Handler();
        }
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

// helper functions

PHYSICS_CALC_StatusTypeDef calculate_turn_angle_each_wheel(Real_wheel_angle *rwa){
    // GOT bicycle steer angle
    // calculate bicycle curvature
    double kappa = tan(turn_params.bicycle_steer_angle)/turn_params.wheelbase_m;
    if(fabs(kappa)<1e-9){
        //going straight
        rwa->left_wheel  = 0;
        rwa->right_wheel = 0;
    } else {
        // turn bicycle radius calculate
        double bic_radius = 1.0 / fabs(kappa);

        // Ackerman inner/outer wheel angles rad
        double R_inner = bic_radius - (double)turn_params.track_m/2.0;
        double R_outer = bic_radius + (double)turn_params.track_m/2.0;
    
        // inner/outer wheel steer angles
        double delta_in  = atan((double)turn_params.wheelbase_m / R_inner);
        double delta_out = atan((double)turn_params.wheelbase_m / R_outer);
    
        // assign inner/outer depending on turn direction
        if(turn_params.bicycle_steer_angle > 0){ // left turn
            rwa->left_wheel  = (float)RAD2DEG(delta_in);
            rwa->right_wheel = (float)RAD2DEG(delta_out);
        } else {
            rwa->left_wheel  = (float)RAD2DEG(delta_out);
            rwa->right_wheel = (float)RAD2DEG(delta_in);
        }
    }
    return PHYSICS_CALC_OK;
}
