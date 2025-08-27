#ifndef APP_MODEL_H
#define APP_MODEL_H

#include <stdint.h>
#include <stdbool.h>

#define potentiometer_range_min 0

typedef struct {
    uint16_t rpm;
    uint8_t oil_temp;
    uint8_t curr_speed;
    uint8_t select_gear;
    bool engine_on;
} EngineStatus;

typedef struct {
    float turn_ratio;// = 4.15f;
    uint8_t R_MAX;
    float R_MIN;
    uint8_t v0;
    float v1;
    float bicycle_steer_angle;
    float wheelbase_m;
    float track_m;
} TurnParameters;

typedef struct{
    uint16_t potentiometer_range_max;
    uint8_t  sterring_wheel_angle_max;
    int16_t  sterring_wheel_angle_min;
} SterringRanges;

// typedef struct{
//      add some diagnostics for all parameters like over heated oil 
// } EngineStatusDiagnostics;

extern volatile EngineStatus g_engine_status;
extern volatile TurnParameters turn_params;
extern volatile SterringRanges steer_params;

#endif // APP_MODEL_H