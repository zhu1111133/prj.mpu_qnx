#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

find_package(Git)
if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --long --all
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE GIT_HASH
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE)
else()
    set(GIT_HASH "UNTRACKED_RELEASE")
endif()
message(STATUS "GIT hash: ${GIT_HASH}")

set(STM_COMMON_PUBLIC_HEADER
    include/bosch/vrte/stm/common.events
    include/bosch/vrte/stm/ecucfg/configmanager.hpp
    include/bosch/vrte/stm/ecucfg/iconfigmanager.hpp
    include/bosch/vrte/stm/ecucfg/nmconfig.hpp
    include/bosch/vrte/stm/event.hpp
    include/bosch/vrte/stm/eventloop.hpp
    include/bosch/vrte/stm/logging.hpp
    include/bosch/vrte/stm/persistency/ipersistencyhandler.hpp
    include/bosch/vrte/stm/pluginmanager/idebugplugin.hpp
    include/bosch/vrte/stm/pluginmanager/iplugin.hpp
    include/bosch/vrte/stm/pluginmanager/ipluginmanager.hpp
    include/bosch/vrte/stm/pluginmanager/plugin.hpp
    include/bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp
    include/bosch/vrte/stm/pluginmanager/pluginmanager.hpp
    include/bosch/vrte/stm/pluginmanager/types.hpp
    include/bosch/vrte/stm/stringutils.hpp
    include/bosch/vrte/stm/thread.hpp
    include/bosch/vrte/stm/timeouttypes.hpp
    include/bosch/vrte/stm/timeoutmain.hpp
    include/bosch/vrte/stm/timeout.hpp
    include/bosch/vrte/stm/types.hpp
    include/bosch/vrte/stm/utilitymacros.hpp
    include/bosch/vrte/stm/version.hpp
    include/bosch/vrte/stm/semaphore.hpp
    include/bosch/vrte/stm/simple_stringstream.hpp)

set(STM_COMMON_SRCS
    src/bosch/vrte/stm/ecucfg/configmanager.cpp
    src/bosch/vrte/stm/ecucfg/nmconfig.cpp
    src/bosch/vrte/stm/event.cpp
    src/bosch/vrte/stm/eventloop.cpp
    src/bosch/vrte/stm/logging.cpp
    src/bosch/vrte/stm/pluginmanager/plugin.cpp
    src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
    src/bosch/vrte/stm/semaphore.cpp
    src/bosch/vrte/stm/stringutils.cpp
    src/bosch/vrte/stm/timeouttypes.cpp
    src/bosch/vrte/stm/timeoutmain.cpp
    src/bosch/vrte/stm/timeout.cpp
    src/bosch/vrte/stm/version.cpp)

if(USE_EXM_THREADS)
    list(APPEND STM_COMMON_SRCS src/bosch/vrte/stm/thread_exm.cpp)
else()
    list(APPEND STM_COMMON_SRCS src/bosch/vrte/stm/thread_std.cpp)
endif()

add_library(stm-common OBJECT
    ${STM_COMMON_PUBLIC_HEADER}
    ${STM_COMMON_SRCS})

add_dependencies(stm-common event_name_generator)

target_include_directories(stm-common PRIVATE
    ${EVENT_GENERATION_DIR}
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<$<BOOL:${USE_EXM_THREADS}>:${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}>)

set_target_properties(stm-common PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_COMMON_PUBLIC_HEADER}")

target_compile_definitions(stm-common PRIVATE _GIT_HASH_="${GIT_HASH}")
target_compile_definitions(stm-common PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
