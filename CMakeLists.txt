cmake_minimum_required(VERSION 3.25)
project(sensor_processor C)

set(CMAKE_C_STANDARD 17)

add_executable(sensor_processor main.c ring_buffer.c sensor_utils.c)
add_executable(sensor_tests test_sensor.c ring_buffer.c sensor_utils.c)

enable_testing()
add_test(NAME sensor_tests COMMAND sensor_tests)
