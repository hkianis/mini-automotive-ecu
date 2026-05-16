add_subdirectory(common/ring_buffer)
add_subdirectory(app)

if(ECU_BUILD_TESTS)
    add_subdirectory(tests)
endif()
