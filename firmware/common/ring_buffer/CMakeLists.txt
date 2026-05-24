add_library(ring_buffer STATIC
    src/ring_buffer.c
)

target_include_directories(ring_buffer
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_include_directories(ring_buffer
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc_private
)

target_compile_options(ring_buffer
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
