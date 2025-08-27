#include "app_system_variables.h"

volatile EngineStatus g_engine_status = {
    .rpm = 0,
    .oil_temp = 0,
    .curr_speed = 0,
    .select_gear = 0,
    .engine_on = false
};

volatile TurnParameters turn_params = {
    .bicycle_steer_angle = 0, // TODO: read from nvm
    .turn_ratio = 4.15f,
    .R_MAX = 8,
    .R_MIN = 1.15f,
    .v0 = 15,
    .v1 = 130.85f,
    .wheelbase_m = 2.7f,
    .track_m = 1.8f
};

volatile SterringRanges steer_params = {
    .potentiometer_range_max = 4095,
    .sterring_wheel_angle_max = 135,
    .sterring_wheel_angle_min = -135
};