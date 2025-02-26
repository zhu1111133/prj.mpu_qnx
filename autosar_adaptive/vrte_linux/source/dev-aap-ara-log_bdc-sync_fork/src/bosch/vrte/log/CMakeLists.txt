#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# ====================== Core Library ======================

set(CORE_LIB_SRCS
    VersionInfo_LibrbAralog.cpp
    core/log_channel.cpp
    core/stream_sink.cpp
    core/consumer_thread.cpp
    core/receiver_thread.cpp
    core/init_callbacks.cpp
    core/log_level_change_handler.cpp
    core/log_level_conversion.cpp
    core/log_state_change_handler.cpp
    core/log_config_flatcfg.cpp
    core/log_channel_config_flatcfg.cpp
    core/log_message.cpp
    core/log_semaphore.cpp
    core/log_stream_impl.cpp
    core/ring_buffer.cpp
    ipc/fifo_transport.cpp
    ipc/message_dispatcher.cpp
    ipc/remote_sink.cpp
    core/internal_log.cpp
    core/log_manager.cpp
)

# sources added via target_sources call, to collect files for COV_CHECK
add_library(rb-aralog-core SHARED ${CORE_LIB_SRCS})

add_dependencies(rb-aralog-core log-cfg-model)

target_link_libraries(rb-aralog-core
    PUBLIC
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${core-types_LIBRARIES}
        log-cfg-model
        ${flatcfg-lib_LIBRARIES}
)

# Debugging options
if(PRINT_CFG)
    add_definitions(-DPRINT_CFG=1)
endif()
if(RINGBUFFER_INDEX)
    add_definitions(-DRINGBUFFER_INDEX=1)
endif()
if(DEBUG_REMOTE_SINK)
    add_definitions(-DDEBUG_REMOTE_SINK=1)
endif()
if(DEBUG_FLATCFG)
    add_definitions(-DDEBUG_FLATCFG=1)
endif()
if(DEBUG_CONTROL_THREAD)
    add_definitions(-DDEBUG_CONTROL_THREAD=1)
endif()

target_include_directories(rb-aralog-core
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        ${core-types_INCLUDE_DIRS}
        ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR}
)

# ========================= Interface Library =========================

# sources added via target_sources call, to collect files for COV_CHECK
add_library(rb-aralog-if SHARED)

file(GLOB_RECURSE IFACE_LIB_SRCS interface/*.cpp)
target_sources(rb-aralog-if
    PRIVATE
        ${IFACE_LIB_SRCS}
)

target_link_libraries(rb-aralog-if PUBLIC rb-aralog-core)

target_include_directories(rb-aralog-if
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_compile_options(rb-aralog-if INTERFACE ${COMPILER_FLAGS})

# ================ Install libraries ===============

if(INSTALL_CORE)

    install(TARGETS rb-aralog-core
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        COMPONENT library)
endif()

if(INSTALL_IF)

    install(TARGETS rb-aralog-if
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        COMPONENT library)
endif()


if(ARA_ENABLE_TESTS)

    install(TARGETS rb-aralog-if
        LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
        COMPONENT library)

    install(TARGETS rb-aralog-core
        LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
        COMPONENT library)
endif()

############################################### UT WORKAROUND P2 ##################################################
# See CMakeLists.txt for Part 1
if(ARA_ENABLE_TESTS)
    add_custom_command(TARGET rb-aralog-core POST_BUILD COMMAND cp -v $<TARGET_FILE:rb-aralog-core> ${UT_LIBPATH})
    add_custom_command(TARGET rb-aralog-if POST_BUILD COMMAND cp -v $<TARGET_FILE:rb-aralog-if> ${UT_LIBPATH})
endif()
############################################## UT WORKAROUND ENDS #################################################
