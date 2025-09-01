#include "drive_physics.h"

// helper functions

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
