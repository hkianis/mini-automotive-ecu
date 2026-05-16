cmake_minimum_required(VERSION 3.22)

project(mini_automotive_ecu
    VERSION 0.1.0
    DESCRIPTION "Mini automotive ECU platform"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(ECU_BUILD_TESTS "Build firmware unit tests" ON)

if(ECU_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(firmware)
