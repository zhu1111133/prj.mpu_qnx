
# The daemon as library, to include the sources in tests
add_library(pipc_daemon_lib INTERFACE EXCLUDE_FROM_ALL)

target_include_directories(pipc_daemon_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(pipc_daemon_lib
    INTERFACE 
        pipc
)

# The daemon executable
if (PIPC_BUILD_DAEMON)
    add_executable(pipc_daemon main.cpp)
    set_target_properties(pipc_daemon PROPERTIES OUTPUT_NAME "pipcd")
    target_link_libraries(pipc_daemon PRIVATE pipc_daemon_lib)

    # Give the daemon elevated rights, if we are building locally
    if (PIPC_BUILD_NATIVE_LINUX)
        add_custom_command(
            TARGET pipc_daemon POST_BUILD
            COMMAND cmake -P ${SETCAP_DAEMON_CMD_PATH} pipcd
            COMMENT "Enabling CAP_SETUID for pipcd (pipc_daemon)"
        )
    endif()

    # Install required, since only _bin is available in the pipeline
    if(NOT PIPC_BUILD_NATIVE_LINUX)
    install(
        TARGETS pipc_daemon
        DESTINATION pipc/bin
    )
    endif()
endif()
