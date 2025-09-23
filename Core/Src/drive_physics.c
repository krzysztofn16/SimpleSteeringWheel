#include "drive_physics.h"

// helper functions

PHYSICS_CALC_StatusTypeDef potentiometer_to_rad_conversion(uint32_t adc_value, float* wheel_steer_angle)
{
    PHYSICS_CALC_StatusTypeDef status = PHYSICS_CALC_OK;
    float oldRange = (float)steer_params.potentiometer_range_max - potentiometer_range_min;
    float newRange = (float)steer_params.sterring_wheel_angle_max-steer_params.sterring_wheel_angle_min;
    float wheel_steer_angle_here = (float)(((float)adc_value-potentiometer_range_min)*newRange/oldRange) + steer_params.sterring_wheel_angle_min;
    
    *wheel_steer_angle = DEG2RAD(wheel_steer_angle_here);

    if(*wheel_steer_angle > RADMAX) status = PHYSICS_CALC_OUT_OF_RANGE;

    return status;
}

float calculate_steer_ratio()
{
    float norm_curr_speed;
    float norm_turn_ratio;
    float turn_ratio;

        //clamp Ratio in specific range
    if(g_engine_status.curr_speed<=turn_params.v0) return (float)turn_params.R_MIN;
    if(g_engine_status.curr_speed>=turn_params.v1) return (float)turn_params.R_MAX;
        //normalized speed between 0 and 1
    norm_curr_speed = (g_engine_status.curr_speed - turn_params.v0)/(turn_params.v1 - turn_params.v0);
        //calculate ratio to normalized speed
    norm_turn_ratio = 3*norm_curr_speed*norm_curr_speed-2*norm_curr_speed*norm_curr_speed*norm_curr_speed;
        //calc normal turn ratio
    turn_ratio = turn_params.R_MIN+(turn_params.R_MAX-turn_params.R_MIN)*norm_turn_ratio;

    return turn_ratio;
}
