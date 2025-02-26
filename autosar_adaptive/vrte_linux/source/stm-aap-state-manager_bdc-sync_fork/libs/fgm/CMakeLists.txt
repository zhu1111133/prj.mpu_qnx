#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_FGM_PUBLIC_HEADER
    include/bosch/vrte/stm/fgm/fgm.events
    include/bosch/vrte/stm/fgm/ifunctiongroup.hpp
    include/bosch/vrte/stm/fgm/functiongroup.hpp
    include/bosch/vrte/stm/fgm/functiongroupmanager.hpp
    include/bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp
    include/bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp)

set(STM_FGM_SRCS
    src/bosch/vrte/stm/fgm/functiongroup.cpp
    src/bosch/vrte/stm/fgm/functiongroupmanager.cpp)

add_library(stm-fgm OBJECT
    ${STM_FGM_PUBLIC_HEADER}
    ${STM_FGM_SRCS})

add_dependencies(stm-fgm event_name_generator)

target_include_directories(stm-fgm PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>)

set_target_properties(stm-fgm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_FGM_PUBLIC_HEADER}")

target_compile_definitions(stm-fgm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
