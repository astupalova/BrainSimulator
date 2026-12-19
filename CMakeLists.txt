cmake_minimum_required(VERSION 4.3)
project(BrainRot C)

set(CMAKE_C_STANDARD 11)

file(GLOB SOURCES
        "*.c"
        "*.h"
)

add_executable(BrainRot ${SOURCES})