#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_CM_PUBLIC_HEADER
    include/bosch/vrte/stm/cm/cm.events
    include/bosch/vrte/stm/cm/component.hpp
    include/bosch/vrte/stm/cm/componentmanager.hpp
    include/bosch/vrte/stm/cm/componentpluginbase.hpp
    include/bosch/vrte/stm/cm/icomponent.hpp
    include/bosch/vrte/stm/cm/icomponentmanager.hpp
    include/bosch/vrte/stm/cm/icomponentplugin.hpp
    include/bosch/vrte/stm/cm/types.hpp)

set(STM_CM_SRCS
    src/bosch/vrte/stm/cm/component.cpp
    src/bosch/vrte/stm/cm/componentmanager.cpp
    src/bosch/vrte/stm/cm/componentpluginbase.cpp)

add_library(stm-cm OBJECT
    ${STM_CM_PUBLIC_HEADER}
    ${STM_CM_SRCS})

add_dependencies(stm-cm event_name_generator)

target_include_directories(stm-cm PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-osm,INCLUDE_DIRECTORIES>)

target_compile_definitions(stm-cm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)

set_target_properties(stm-cm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_CM_PUBLIC_HEADER}")
