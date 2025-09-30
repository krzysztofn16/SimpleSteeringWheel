# Simple Steering Wheel Controller

This project implements core steering wheel control logic for an embedded BluePill-based system. It also includes a host-side test framework using MinGW and CMake to validate control logic in isolation. Extra feature is CAR-SIM desktop up which showup what is happening on ECU and controls it through CAN interface.

![Alt text](./pic/device.png)

## Project Structure

```
.
├── Core
│   ├── Inc               # Header files
│   └── Src               # Source files for embedded application
├── Test
│   ├── test_physics.c    # Host-side test for physics conversion
│   └── CMakeLists.txt    # Build instructions (test)
├── build_tests/          # Output directory for compiled test binaries
├── CMakeLists.txt        # Build instructions (embedded)
```

## Embedded Code Overview

The `Core/` directory contains embedded application code, compatible with STM32 HAL and FreeRTOS.

### Key Modules:
- **`drive_physics.c`**: Converts ADC values to physical steering angles.
- **`app_system_variables.c`**: Stores global system variables.
- **`tasks.c`**: Manages system tasks.
    ```
    TODO:
    - add diagnostics for potentiometer work and calibration for some parameters like provided wheelbase
    ```
- **`drive_modes_fsm.c`**: Finite state machine for different driving modes.
    ```
    TODO:
    - add some configuration based on state
    ```
- **`can_database.c`**
- **`basic_os.c`**
- **`main.c`**

### HAL/RTOS Dependencies:
- STM32F1xx HAL drivers
- STM32CubeMX

## Host-Side Unit Testing

### Goal:
Test `drive_physics.c` logic on a PC using MinGW and assert correctness of ADC-to-angle conversion. It required extracting functionalities to be independent from HAL libraries which won't be compiled with gcc compiler.

## Skills Demonstrated

- Embedded C
- Simple design of RTOS based on single counted interrupt
- Simple finite state machines
- CAN bus interface (CAN_DLC_GENERIC usage)
- Intresting design of buttons with single&hold click
- Unit testing with MinGW + CMake
- CMake toolchain configuration
- Adjusting parametrs based on another according to Smoothstep cubic function
- Implementation Ackerman and differential geometry 
- Debugging embedded/host builds 

## CAR SIMULATOR

HOW IT LOOKS:

![Alt text](./pic/app_look.png)

How CAN frames view looks like:

![Alt text](./pic/frames.png)

---

*Author: Krzysztof Nowinski*  
*This project is for educational and demonstration purposes.*
