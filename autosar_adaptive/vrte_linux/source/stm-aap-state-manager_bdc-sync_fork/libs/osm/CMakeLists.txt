#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_OSM_PUBLIC_HEADER
    include/bosch/vrte/stm/osm/osm.events
    include/bosch/vrte/stm/osm/ioperationalstatemanager.hpp
    include/bosch/vrte/stm/osm/ioperationalstateplugin.hpp
    include/bosch/vrte/stm/osm/operationalstatemanager.hpp)

add_library(stm-osm OBJECT
    ${STM_OSM_PUBLIC_HEADER}
    src/bosch/vrte/stm/osm/operationalstatemanager.cpp)

add_dependencies(stm-osm event_name_generator)

target_include_directories(stm-osm PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>)

set_target_properties(stm-osm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_OSM_PUBLIC_HEADER}")

target_compile_definitions(stm-osm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
