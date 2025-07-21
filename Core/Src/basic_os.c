#include "basic_os.h"

const TaskFunc task_table[MAX_TASKS] = {
    task1,  //TASK_CHECK_BUTTONS_20ms
    // task2,   //TASK_ADJUST_DRIVE_MODE_120ms
    // task3
};

/**
  * @brief This function handles System service call via SWI instruction.
  * This function freeze the hardware resources used in this example
  * @param task_table: array with tasks which have specific functions to execute
  * @retval specific task to execute
  */
void StartOS(void){
    /*
    
    input: 1 0 0 0 0 binary input to trigger specific functions
    return: TASK_CHECK_BUTTONS_20ms
    
    */
   while(1)
   {
        for (uint8_t id = 0; id < MAX_TASKS; id++)
        {
            if(TaskTableExecFlags & (1u<<id))
            {
                TaskTableExecFlags &= ~(1u<<id);
                
                if(task_table[id]){
                    task_table[id]();
                }
            }
        }
        __WFI();    // Optional: sleep while waiting for interrupt
   }

}


