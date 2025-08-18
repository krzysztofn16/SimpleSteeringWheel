#include "app_system_variables.h"

volatile EngineStatus g_engine_status = {
    .rpm = 0,
    .oil_temp = 0,
    .curr_speed = 0,
    .select_gear = 0,
    .engine_on = false
};