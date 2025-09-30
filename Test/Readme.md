## Steps to execute tests:

**pwd**: ***...\steering_wheel*** 

`command1`: $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path<br>
    Step to execute to avoid conflict with STM32 compiler<br>
`command2`: cmake -S Test -B build_tests -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc<br>
`command3`: cmake --build build_tests --target test_physics

## To run test:

.\build_tests\testbin\test_physics.exe
