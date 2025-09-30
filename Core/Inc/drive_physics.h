#ifndef DRIVE_PHYSICS
#define DRIVE_PHYSICS

#include "app_system_variables.h"
#include "math.h"

#define RADMAX 2*M_PI

#define DEG2RAD(x) ((x) * M_PI / 180.0)
#define RAD2DEG(x) ((x) * 180.0 / M_PI)

/**
  * @brief  PHYSICS CALCULATION Status structures definition
  */
typedef enum
{
  PHYSICS_CALC_OK            = 0x00U,
  PHYSICS_CALC_ERROR         = 0x01U,
  PHYSICS_CALC_OUT_OF_RANGE  = 0x02U
} PHYSICS_CALC_StatusTypeDef;

typedef struct real_wheel_angle{
    float right_wheel;
    float left_wheel;
} Real_wheel_angle;

PHYSICS_CALC_StatusTypeDef potentiometer_to_rad_conversion(uint32_t adc_value, float* wheel_steer_angle);
float calculate_steer_ratio(void);
PHYSICS_CALC_StatusTypeDef calculate_turn_angle_each_wheel(Real_wheel_angle *rwa);

#endif // DRIVE_PHYSICS