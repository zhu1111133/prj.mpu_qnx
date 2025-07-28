
# Build all deliverable sources with position independent code
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
# Default setting for our libraries is building SHARED libs
set(BUILD_SHARED_LIBS ON)

# Compile options are added to the src folder instead of the target,
# so that they don't propagate to test sources
add_compile_options("-Wconversion")
add_compile_options("-Wsign-conversion")
add_compile_options("-Wswitch-enum")
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wold-style-cast>)

# The PIPC base component includes all common artifacts
add_library(pipc_base INTERFACE)
target_include_directories(pipc_base
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
if(${PIPC_SYSTEM_NAME} STREQUAL "linux")
    target_link_libraries(pipc_base INTERFACE acl rt pthread)
endif()
if (NOT PIPC_MAX_LOG_LEVEL STREQUAL "PIPC_LOG_LEVEL_WARN")
    target_compile_definitions(pipc_base INTERFACE
        PIPC_MAX_LOG_LEVEL=${PIPC_MAX_LOG_LEVEL}
    )
endif()
link_libraries($<BUILD_INTERFACE:pipc_base>)

if (NOT PIPC_BUILD_STANDALONE)
    # The PIPC library with all components
    add_library(pipc)

    # Link against pipc components
    # HINT:
    # We have to link against ALL components to get a complete list of objects
    target_link_libraries(pipc PUBLIC
        # Daemon is not part of the library
        # $<BUILD_INTERFACE:pipc_daemon>
        $<BUILD_INTERFACE:pipc_${PIPC_SYSTEM_NAME}>
        $<BUILD_INTERFACE:pipc_e2e>
        $<BUILD_INTERFACE:pipc_field>
        $<BUILD_INTERFACE:pipc_loan>
        $<BUILD_INTERFACE:pipc_network>
        $<BUILD_INTERFACE:pipc_pimp>
        $<BUILD_INTERFACE:pipc_proc_reg>
        $<BUILD_INTERFACE:pipc_protocol>
        $<BUILD_INTERFACE:pipc_psx>
        $<BUILD_INTERFACE:pipc_pub_sub>
        $<BUILD_INTERFACE:pipc_queue>
        $<BUILD_INTERFACE:pipc_rpc>
        $<BUILD_INTERFACE:pipc_rte>
        $<BUILD_INTERFACE:pipc_sd>
        $<BUILD_INTERFACE:pipc_session>
        $<BUILD_INTERFACE:pipc_shmem>
        $<BUILD_INTERFACE:pipc_transport>
        $<BUILD_INTERFACE:pipc_utils>
    )

    add_subdirectory(${PIPC_SYSTEM_NAME})
    add_subdirectory(daemon)
    add_subdirectory(e2e)
    add_subdirectory(field)
    add_subdirectory(loan)
    add_subdirectory(network)
    add_subdirectory(pimp)
    add_subdirectory(proc_reg)
    add_subdirectory(protocol)
    add_subdirectory(psx)
    add_subdirectory(pub_sub)
    add_subdirectory(queue)
    add_subdirectory(rpc)
    add_subdirectory(rte)
    add_subdirectory(sd)
    add_subdirectory(session)
    add_subdirectory(shmem)
    add_subdirectory(transport)
    add_subdirectory(utils)
else()
    # The PIPC library with all components
    add_library(pipc INTERFACE)

    # Link against pipc components
    # HINT:
    # We have to link against ALL components to get a complete list of objects
    target_link_libraries(pipc INTERFACE
        $<BUILD_INTERFACE:pipc_e2e>
        $<BUILD_INTERFACE:pipc_pimp>
        $<BUILD_INTERFACE:pipc_psx>
        $<BUILD_INTERFACE:pipc_shmem>
        $<BUILD_INTERFACE:pipc_utils>
    )

    add_subdirectory(e2e)
    add_subdirectory(pimp)
    add_subdirectory(psx)
    add_subdirectory(shmem)
    add_subdirectory(utils)

    # Dummy object library to generate a compile_commands.json, currently required by the SWE pipeline
    # TODO: Remove again after PWI #44632 is resolved
    add_library(dummy OBJECT dummy.cpp)
endif()

target_include_directories(pipc
    INTERFACE
        $<INSTALL_INTERFACE:include>
)

install(
    TARGETS
        pipc
    EXPORT pipcTargets
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
