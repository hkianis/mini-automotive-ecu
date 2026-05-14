add_subdirectory(common/ring_buffer)
add_subdirectory(app)

if(ECU_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
