#include "tasks.h"
#include "main.h"

// Actual task implementations:
void check_buttons(void){

    TxHeader.DLC = 2; // data length
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.StdId = 0x123;

    HAL_StatusTypeDef status = HAL_ERROR;

    for (int i = 0; i < NUM_BUTTONS; i++) {
      uint8_t sample = HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin);


        if (sample == GPIO_PIN_RESET) {
            switch (i) {
                case 0:
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // turn ON LED (active-low)
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
                    
                    break;
                case 1:
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET); // turn OFF LED
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET); // turn OFF LED
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET); // turn OFF LED
                    
                    break;
                case 2:
                    status = HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);
                    if(status == HAL_OK){
                        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                        HAL_Delay(200);
                        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                        HAL_Delay(200);
                        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                        HAL_Delay(200);
                        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
                        HAL_Delay(200);
                        status = HAL_ERROR;
                    }
                    
                    break;
                // case 255: ERROR CASE to develop
                //     // Error_Handler();
                //     break;
            }
        }
    }
}

void send_can_task(void)
{
    // Send CAN message
}

void read_button_task(void)
{
    // Read button states
}