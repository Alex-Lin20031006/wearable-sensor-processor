cmake_minimum_required(VERSION 3.25)
project(sensor_processor C)

set(CMAKE_C_STANDARD 17)

add_executable(sensor_processor main.c ring_buffer.c)
