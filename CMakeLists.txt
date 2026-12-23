cmake_minimum_required(VERSION 3.16)
project(sensor_control_lab LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(fan_control c/src/fan_control.c)
target_include_directories(fan_control PUBLIC c/include)
add_executable(test_fan_control c/tests/test_fan_control.c)
target_link_libraries(test_fan_control PRIVATE fan_control)

if(MSVC)
  target_compile_options(fan_control PRIVATE /W4)
  target_compile_options(test_fan_control PRIVATE /W4)
else()
  target_compile_options(fan_control PRIVATE -Wall -Wextra -Wpedantic -Werror)
  target_compile_options(test_fan_control PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME fan_control_behavior COMMAND test_fan_control)
add_test(NAME fan_control_sequence
  COMMAND test_fan_control "${CMAKE_CURRENT_SOURCE_DIR}/vectors/fan_sequence.txt")
