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
option(ECU_ENABLE_COVERAGE "Enable test coverage instrumentation" OFF)

if(ECU_ENABLE_COVERAGE)
    if(NOT CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        message(FATAL_ERROR "Coverage is only supported with GCC or Clang in this setup.")
    endif()

    if(NOT ECU_BUILD_TESTS)
        message(FATAL_ERROR "Coverage requires ECU_BUILD_TESTS=ON.")
    endif()

    message(STATUS "Coverage enabled")

    add_compile_options(
        --coverage
        -O0
        -g
    )

    add_link_options(
        --coverage
    )
endif()

if(ECU_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(firmware)
