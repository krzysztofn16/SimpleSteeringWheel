// #include "tasks.h"
// #include <assert.h>

// int main(int argc, char **argv)
// {
//     // struct Counter* c = counter();
//     // assert(c);

//     // assert(value(c) == 0);

//     // increment(c);
//     // assert(value(c) == 1);

//     assert()

//     return 0;
// }
#include <drive_physics.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>

#define ROUND(x) roundf(x * 100.0f) / 100.0f

float test_variable = 0;

int main() {
    printf("Running physics test...\n");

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


    return 0;
}