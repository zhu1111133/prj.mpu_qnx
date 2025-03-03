#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================


set(TSYNC_DAEMON_SRCS
        AraHouseKeeping.cpp
        ArgParserDaemon.cpp
        ConfigLoader.cpp
        HouseKeeping.cpp
        JsonStore.cpp
        TimeBaseConfiguration.cpp
        tsyncd_main.cpp
        )

add_executable(${DAEMON_NAME} ${TSYNC_DAEMON_SRCS})

target_include_directories(${DAEMON_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        $<BUILD_INTERFACE:${core-types_INCLUDE_DIRS}>
    )

set_target_properties(${DAEMON_NAME} PROPERTIES LINKER_LANGUAGE CXX)

target_link_libraries(${DAEMON_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        ${core-types_LIBRARIES}
        ${UTILITY_LIB_NAME}
        ${LIB_NAME} # needed because of TsyncIdMappingsHandler
    )

install(TARGETS ${DAEMON_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/bin
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT daemon
    )

install(FILES ${CMAKE_SOURCE_DIR}/src/ara/tsync/config/tsync_config.json
	    DESTINATION ${PROJECT_NAME}/${CONFIGURATION_FILES_DIR_CMAKE}
	    COMPONENT daemon
    )

# Add dependency to install_daemon, so it is built correctly
add_dependencies(build_daemon ${DAEMON_NAME})

target_compile_options(${DAEMON_NAME} PRIVATE ${COMPILER_FLAGS})
