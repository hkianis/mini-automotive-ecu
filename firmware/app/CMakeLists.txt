add_executable(ecu_app
    main.c
)

target_link_libraries(ecu_app
    PRIVATE
    ring_buffer
)

target_compile_options(ecu_app
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
