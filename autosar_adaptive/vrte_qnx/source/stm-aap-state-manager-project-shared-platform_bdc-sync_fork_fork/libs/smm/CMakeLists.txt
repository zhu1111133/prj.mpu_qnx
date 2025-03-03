#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(STM_SMM_PUBLIC_HEADER
    include/bosch/vrte/stm/smm/smm.events
    include/bosch/vrte/stm/smm/istatemachinemanager.hpp
    include/bosch/vrte/stm/smm/statemachinemanager.hpp)

set(STM_SMM_SRCS
    src/bosch/vrte/stm/smm/statemachinemanager.cpp)

add_library(stm-smm OBJECT
    ${STM_SMM_PUBLIC_HEADER}
    ${STM_SMM_SRCS})

add_dependencies(stm-smm event_name_generator)

target_include_directories(stm-smm PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>)

set_target_properties(stm-smm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_SMM_PUBLIC_HEADER}")

target_compile_definitions(stm-smm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
