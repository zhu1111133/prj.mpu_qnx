
# The daemon as library, to include the sources in tests
add_library(arapipcd_lib INTERFACE EXCLUDE_FROM_ALL)

target_include_directories(arapipcd_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(arapipcd_lib
    INTERFACE
        com_iam
        com_internal_shared
        pipc_daemon_lib
)

add_executable(arapipcd
    main.cpp
)

target_link_libraries(arapipcd
    arapipcd_lib
    exm-executionclient-lib
    ${HEAP_TRACER_LIB}
)

install(
    TARGETS arapipcd 
    DESTINATION rb-com/bin 
    COMPONENT daemon.runtime
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# Add the arapipcd to the deliverable binaries
add_dependencies(SW_BIN arapipcd)
