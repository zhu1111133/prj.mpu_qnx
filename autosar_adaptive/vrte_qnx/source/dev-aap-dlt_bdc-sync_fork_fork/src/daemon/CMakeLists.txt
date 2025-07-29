#######
# SPDX license identifier: MPL-2.0
#
# Copyright (C) 2011-2015, BMW AG
#
# This file is part of GENIVI Project DLT - Diagnostic Log and Trace.
#
# This Source Code Form is subject to the terms of the
# Mozilla Public License (MPL), v. 2.0.
# If a copy of the MPL was not distributed with this file,
# You can obtain one at http://mozilla.org/MPL/2.0/.
#
# For further information see http://www.genivi.org/.
#######


if(WITH_SYSTEMD_WATCHDOG OR WITH_SYSTEMD)
    message(STATUS "Added ${systemd_SRCS} to dlt-daemon")
endif()

if (WITH_ARA_EXEC_REPORT)
    find_package(exm-executionclient-lib CONFIG REQUIRED)
endif()

if (WITH_BOSCH_CFG)
    find_package(flatcfg-lib CONFIG REQUIRED)
    find_package(log-cfg-adaptor CONFIG REQUIRED)
endif()

set(dlt_daemon_SRCS
    dlt-daemon.c
    dlt_daemon_client.c
    dlt_daemon_common.c
    dlt_daemon_connection.c
    dlt_daemon_event_handler.c
    dlt_daemon_offline_logstorage.c
    dlt_daemon_serial.c
    dlt_daemon_socket.c
    dlt_daemon_unix_socket.c
    dlt_daemon_filter.c
    ${PROJECT_SOURCE_DIR}/src/gateway/dlt_gateway.c
    ${PROJECT_SOURCE_DIR}/src/lib/dlt_client.c
    ${PROJECT_SOURCE_DIR}/src/shared/dlt_common.c
    ${PROJECT_SOURCE_DIR}/src/shared/dlt_config_file_parser.c
    ${PROJECT_SOURCE_DIR}/src/shared/dlt_offline_trace.c
    ${PROJECT_SOURCE_DIR}/src/shared/dlt_protocol.c
    ${PROJECT_SOURCE_DIR}/src/shared/dlt_user_shared.c
    ${PROJECT_SOURCE_DIR}/src/offlinelogstorage/${ARA_VERSION}/dlt_offline_logstorage.c
    ${PROJECT_SOURCE_DIR}/src/offlinelogstorage/dlt_offline_logstorage_behavior.c
    )

if(WITH_BOSCH_CFG)
    set(dlt_daemon_SRCS
            ${dlt_daemon_SRCS}
            ${ARA_VERSION}/dlt_daemon_flatcfg.c)
endif()

if(WITH_DLT_SHM_ENABLE)
    set(dlt_daemon_SRCS
        ${dlt_daemon_SRCS}
        ${PROJECT_SOURCE_DIR}/src/shared/dlt_shm.c)
endif()

if(WITH_UDP_CONNECTION)
    include_directories(${PROJECT_SOURCE_DIR}/src/daemon/udp_connection)
    add_definitions(-DUDP_CONNECTION_SUPPORT)
    set(dlt_daemon_SRCS ${dlt_daemon_SRCS} ${PROJECT_SOURCE_DIR}/src/daemon/udp_connection/dlt_daemon_udp_socket.c)
endif(WITH_UDP_CONNECTION)

set(dlt_prop_backend_SRCS dlt_daemon_filter_backend.c)
if(WITH_DLT_FILTER_BACKEND_PROP)
    set(FILTER_CONFIG dlt_message_filter_ald.conf)
    add_executable(rb-dltd ${dlt_daemon_SRCS} ${dlt_prop_backend_SRCS} ${systemd_SRCS})
    set(ALD_PLUGIN ald_plugin)
else()
    set(FILTER_CONFIG dlt_message_filter.conf)
    add_executable(rb-dltd ${dlt_daemon_SRCS} ${systemd_SRCS})
    set(ALD_PLUGIN "")
endif(WITH_DLT_FILTER_BACKEND_PROP)
set_target_properties(rb-dltd PROPERTIES LINKER_LANGUAGE CXX)

add_executable(dlt-daemon ALIAS rb-dltd)


if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set(RT_LIBRARY rt)
    set(SOCKET_LIBRARY "")
else()
    set(RT_LIBRARY "")
    set(SOCKET_LIBRARY socket)
endif()

if(WITH_BOSCH_CFG)
    target_include_directories(rb-dltd
        PRIVATE
            ${PROJECT_SOURCE_DIR}/src/daemon/${ARA_VERSION}
            ${PROJECT_SOURCE_DIR}/src/offlinelogstorage/${ARA_VERSION}
            ${LOG_CFG_ADAPTOR_INCLUDE_DIRS}
    )
endif()

target_link_libraries(rb-dltd ${ALD_PLUGIN} ${RT_LIBRARY} ${SOCKET_LIBRARY} ${CMAKE_THREAD_LIBS_INIT} )

if (WITH_ARA_EXEC_REPORT)
    target_include_directories(rb-dltd BEFORE PRIVATE ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS})
    target_link_libraries(rb-dltd ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})
    target_compile_definitions(rb-dltd PRIVATE ARA_EXEC_REPORT)

    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        target_link_libraries(rb-dltd c++)
    endif(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
endif()

if (WITH_BOSCH_CFG)
    target_include_directories(rb-dltd PRIVATE ${PROJECT_SOURCE_DIR}/src/daemon/${ARA_VERSION})
    target_link_libraries(rb-dltd ${flatcfg-lib_LIBRARIES})
    target_include_directories(rb-dltd BEFORE PRIVATE ${LOG_CFG_ADAPTOR_INCLUDE_DIRS}) # TODO: update include name and libraries name when it changes
    target_link_libraries(rb-dltd   ${LOG_CFG_ADAPTOR_LIBRARIES})
    target_compile_definitions(rb-dltd PRIVATE BOSCH_FLATCFG)

endif()

install(TARGETS rb-dltd
        RUNTIME DESTINATION dev-aap-dlt/bin
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT base)

if (WITH_DLT_UNIT_TESTS)
    set(library_SRCS ${dlt_daemon_SRCS})

    if (WITH_DLT_FILTER_BACKEND_PROP)
        set(library_SRCS ${library_SRCS} ${dlt_prop_backend_SRCS})
    endif(WITH_DLT_FILTER_BACKEND_PROP)

    if (WITH_SYSTEMD_WATCHDOG OR WITH_SYSTEMD)
        set(library_SRCS ${library_SRCS} ${systemd_SRCS})
    endif(WITH_SYSTEMD_WATCHDOG OR WITH_SYSTEMD)

    add_library(dlt_daemon ${library_SRCS})
    target_link_libraries(dlt_daemon ${ALD_PLUGIN} ${RT_LIBRARY} ${SOCKET_LIBRARY} ${CMAKE_THREAD_LIBS_INIT})

    if (WITH_BOSCH_CFG)
        target_include_directories(dlt_daemon PRIVATE ${PROJECT_SOURCE_DIR}/src/daemon/${ARA_VERSION})
        target_link_libraries(dlt_daemon ${flatcfg-lib_LIBRARIES})
        target_include_directories(dlt_daemon PRIVATE ${LOG_CFG_ADAPTOR_INCLUDE_DIRS}) # TODO: update include name and libraries name when it changes
        target_link_libraries(dlt_daemon ${LOG_CFG_ADAPTOR_LIBRARIES})
        target_compile_definitions(dlt_daemon PRIVATE BOSCH_FLATCFG)

    endif()

    install(TARGETS dlt_daemon
            RUNTIME DESTINATION dev-aap-dlt/bin
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}/static
            COMPONENT base)
endif(WITH_DLT_UNIT_TESTS)

configure_file(${CMAKE_SOURCE_DIR}/src/daemon/dlt.conf.in ${PROJECT_BINARY_DIR}/src/daemon/dlt.conf)

INSTALL(FILES ${PROJECT_BINARY_DIR}/src/daemon/dlt.conf ${FILTER_CONFIG}
	DESTINATION dev-aap-dlt/${CONFIGURATION_FILES_DIR_CMAKE}
	COMPONENT base)

# install(DIRECTORY DESTINATION /tmp)
