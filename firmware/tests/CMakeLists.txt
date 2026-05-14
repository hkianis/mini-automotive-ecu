add_executable(test_ring_buffer
    test_ring_buffer.c
)

target_link_libraries(test_ring_buffer
    PRIVATE
    ring_buffer
)

target_compile_options(test_ring_buffer
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME test_ring_buffer
    COMMAND test_ring_buffer
)
