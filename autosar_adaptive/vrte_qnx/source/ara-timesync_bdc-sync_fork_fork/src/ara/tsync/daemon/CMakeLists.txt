# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================
set(TSYNC_DAEMON_SRCS
        AraHouseKeeping.cpp
        ArgParserDaemon.cpp
        ConfigLoader.cpp
        HouseKeeping.cpp
        TimeBaseConfiguration.cpp
        tsyncd_main.cpp
        )

add_executable(${DAEMON_NAME} ${TSYNC_DAEMON_SRCS})

# This triggers the generation of tsync_flatcfg_generated.h file for the build
add_dependencies(${DAEMON_NAME} tsync-cfg-model)

target_include_directories(${DAEMON_NAME}
    PRIVATE
        ${CMAKE_BINARY_DIR}/model
        ${CMAKE_SOURCE_DIR}/include
        $<BUILD_INTERFACE:${core-types_INCLUDE_DIRS}>
        ${flatcfg-lib_INCLUDE_DIRS}
    )

set_target_properties(${DAEMON_NAME} PROPERTIES LINKER_LANGUAGE CXX)

target_link_libraries(${DAEMON_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        ${UTILITY_LIB_NAME}
        ${PTP_LIB_NAME}
        ${flatcfg-lib_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    )

install(TARGETS ${DAEMON_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/bin
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT daemon
    )

# Add dependency to build_daemon, so it is built correctly
add_dependencies(build_daemon ${DAEMON_NAME})
