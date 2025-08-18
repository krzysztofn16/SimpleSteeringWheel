#ifndef APP_MODEL_H
#define APP_MODEL_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint16_t rpm;
    uint8_t oil_temp;
    uint8_t curr_speed;
    uint8_t select_gear;
    bool engine_on;
} EngineStatus;

// typedef struct{
//      add some diagnostics for all parameters like over heated oil 
// } EngineStatusDiagnostics;

extern volatile EngineStatus g_engine_status;

#endif // APP_MODEL_H