#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_SM_PUBLIC_HEADER
    include/bosch/vrte/stm/sm/sm.events
    include/bosch/vrte/stm/sm/fgstartupconfiguration.hpp
    include/bosch/vrte/stm/sm/istartupmanager.hpp
    include/bosch/vrte/stm/sm/startupmanager.hpp)

add_library(stm-sm OBJECT
    ${STM_SM_PUBLIC_HEADER}
    src/bosch/vrte/stm/sm/startupmanager.cpp)

add_dependencies(stm-sm event_name_generator)

target_include_directories(stm-sm PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-fgm,INCLUDE_DIRECTORIES>)  # startupmanager.cpp requires FGM event definitions.

set_target_properties(stm-sm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_SM_PUBLIC_HEADER}")

target_compile_definitions(stm-sm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
