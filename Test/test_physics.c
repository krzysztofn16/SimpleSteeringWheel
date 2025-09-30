#include <drive_physics.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>

#define ROUND(x) roundf(x * 100.0f) / 100.0f
#define ROUNDD(x) roundf(x * 1.0f) / 1.0f

float test_variable = 0;

int main() {
    printf("Running physics test...\n");

    printf("===================================\n");
    printf("Calculation potentiometer to radians conversion testing!\n");

    uint32_t adc_value;
    float wheel_steer_angle;
    
    adc_value = 0;
    potentiometer_to_rad_conversion(adc_value, &wheel_steer_angle);
    printf("%f  -- ", ROUND(wheel_steer_angle));
    assert(ROUND(wheel_steer_angle) == ROUND(DEG2RAD(steer_params.sterring_wheel_angle_min)));
    printf("Max left turn - Test passed!\n");

    adc_value = 4095;
    potentiometer_to_rad_conversion(adc_value, &wheel_steer_angle);
    printf("%f  -- ", ROUND(wheel_steer_angle));
    assert(ROUND(wheel_steer_angle) == ROUND(DEG2RAD(steer_params.sterring_wheel_angle_max)));
    printf("Max left turn - Test passed!\n");

    adc_value = 2048;
    potentiometer_to_rad_conversion(adc_value, &wheel_steer_angle);
    printf("%f  -- ", ROUNDD(wheel_steer_angle));
    assert(ROUNDD(wheel_steer_angle) == 0.0f);
    printf("Neutral position - Test passed!\n");

    printf("===================================\n");
    printf("Calculation turn ratio parameter testing!\n");

    g_engine_status.curr_speed = turn_params.v1;
    test_variable = ROUND(calculate_steer_ratio());
    printf("%f  --  ", test_variable);
    assert(test_variable == turn_params.R_MAX);
    printf("Max ratio calculation - Test passed!\n");

    g_engine_status.curr_speed = 75;
    test_variable = ROUND(calculate_steer_ratio());
    printf("%f  --  ", test_variable);
    assert(test_variable == 4.76f);
    printf("Mid ratio calculation - Test passed!\n");

    g_engine_status.curr_speed = turn_params.v0;
    test_variable = ROUND(calculate_steer_ratio());
    printf("%f  --  ", test_variable);
    assert(test_variable == turn_params.R_MIN);
    printf("Min ratio calculation - Test passed!\n");

    printf("===================================\n\n");
    printf("Calculation turn angle each wheel parameters testing!\n");

    Real_wheel_angle real_wheel_angle;
    turn_params.bicycle_steer_angle = -2.36; // left turn

    calculate_turn_angle_each_wheel(&real_wheel_angle);
    printf("%f  left wheel --  ", real_wheel_angle.left_wheel);
    printf("%f  right wheel --  ",real_wheel_angle.right_wheel);
    assert(real_wheel_angle.left_wheel == 36.712891f);
    assert(real_wheel_angle.right_wheel == 56.007954f);
    printf("Turn angle max left - Test passed!\n");

    turn_params.bicycle_steer_angle = 2.36; // right turn

    calculate_turn_angle_each_wheel(&real_wheel_angle);
    printf("%f  left wheel --  ", real_wheel_angle.left_wheel);
    printf("%f  right wheel --  ",real_wheel_angle.right_wheel);
    assert(real_wheel_angle.left_wheel == 56.007954f);
    assert(real_wheel_angle.right_wheel == 36.712891f);
    printf("Turn angle max left - Test passed!\n");

    turn_params.bicycle_steer_angle = 0; // right turn

    calculate_turn_angle_each_wheel(&real_wheel_angle);
    printf("%f  left wheel --  ", real_wheel_angle.left_wheel);
    printf("%f  right wheel --  ",real_wheel_angle.right_wheel);
    assert(real_wheel_angle.left_wheel == 0);
    assert(real_wheel_angle.right_wheel == 0);
    printf("Turn angle max left - Test passed!\n");

    printf("===================================\n\n");

    return 0;
}