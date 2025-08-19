#============================================================================================
# C O P Y R I G H T
#--------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#============================================================================================

# ====================== Core Library ======================

set(CORE_LIB_SRCS
    VersionInfo_LibrbAralog.cpp
    core/log_channel.cpp
    core/stream_sink.cpp
    core/consumer_thread.cpp
    core/receiver_thread.cpp
    core/init_callbacks.cpp
    core/log_level_change_handler.cpp
    core/log_state_change_handler.cpp
    core/log_config_flatcfg.cpp
    core/log_channel_config_flatcfg.cpp
    core/log_message.cpp
    core/log_semaphore.cpp
    core/log_stream_impl.cpp
    core/ring_buffer.cpp
    core/utility.cpp
    ipc/fifo_transport.cpp
    ipc/message_dispatcher.cpp
    ipc/remote_sink.cpp
    core/internal_log.cpp
    core/log_manager.cpp
    core/system_calls.cpp
    core/config.cpp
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

# For VersionInfo
target_compile_definitions(rb-aralog-core
    PRIVATE
        LOG_SEMANTIC_VERSION=${PROJECT_VERSION}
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
if(PRINT_LOGLEVEL)
    add_definitions(-DPRINT_LOGLEVEL=1)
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

# Enable sanitizers
if (ADDRESS_SANITIZER)
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        message(WARNING "The address sanitizer is not available under QNX")
    else()
        target_compile_options(rb-aralog-if PUBLIC -fsanitize=address -g -DSHA1DC_FORCE_ALIGNED_ACCESS) # -DSHA1DC_FORCE_ALIGNED_ACCESS is for libgit2 optimizations issue when address sanitizer is enable
        target_link_options(rb-aralog-if PRIVATE -fsanitize=address -DSHA1DC_FORCE_ALIGNED_ACCESS)
        target_compile_options(rb-aralog-core PUBLIC -fsanitize=address -g -DSHA1DC_FORCE_ALIGNED_ACCESS) # -DSHA1DC_FORCE_ALIGNED_ACCESS is for libgit2 optimizations issue when address sanitizer is enable
        target_link_options(rb-aralog-core PRIVATE -fsanitize=address -DSHA1DC_FORCE_ALIGNED_ACCESS)
    endif()
endif()

if(THREAD_SANITIZER)
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        message(WARNING "The thread sanitizer is not available under QNX")
    else()
        target_compile_options(rb-aralog-if PUBLIC -fsanitize=thread -g)
        target_link_options(rb-aralog-if PRIVATE -fsanitize=thread)
        target_compile_options(rb-aralog-core PUBLIC -fsanitize=thread -g)
        target_link_options(rb-aralog-core PRIVATE -fsanitize=thread)
    endif()
endif()

if(LEAK_SANITIZER)
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        message(WARNING "The leak sanitizer is not available under QNX")
    else()
        target_compile_options(rb-aralog-if PUBLIC -fsanitize=leak)
        target_link_options(rb-aralog-if PRIVATE -fsanitize=leak)
        target_compile_options(rb-aralog-core PUBLIC -fsanitize=leak)
        target_link_options(rb-aralog-core PRIVATE -fsanitize=leak)
    endif()
endif()

if(UNDEFINED_SANITIZER)
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        message(WARNING "The undefined sanitizer is not available under QNX")
    else()
        target_compile_options(rb-aralog-if PUBLIC -fsanitize=undefined)
        target_link_options(rb-aralog-if PRIVATE -fsanitize=undefined)
        target_compile_options(rb-aralog-core PUBLIC -fsanitize=undefined)
        target_link_options(rb-aralog-core PRIVATE -fsanitize=undefined)
    endif()
endif()

file(GLOB_RECURSE IFACE_LIB_SRCS interface/*.cpp)
list(APPEND IFACE_LIB_SRCS VersionInfo_LibrbAralog.cpp)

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

# For VersionInfo
target_compile_definitions(rb-aralog-if
    PRIVATE
        LOG_SEMANTIC_VERSION=${PROJECT_VERSION}
)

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
    add_definitions(-DARA_ENABLE_TESTS=1)

    target_include_directories(rb-aralog-core
        PRIVATE
            ${CMAKE_SOURCE_DIR}/tests/common
    )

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
