#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_EH_PUBLIC_HEADER
    include/bosch/vrte/stm/eh/eh.events
    include/bosch/vrte/stm/eh/eventhandler.hpp
    include/bosch/vrte/stm/eh/ieventhandler.hpp
    include/bosch/vrte/stm/eh/eventnames.hpp
    include/bosch/vrte/stm/eh/ieventnames.hpp
    include/bosch/vrte/stm/eh/iexternalinterface.hpp
    include/bosch/vrte/stm/eh/iexternalinterfacefactory.hpp)

add_library(stm-eh OBJECT
    ${STM_EH_PUBLIC_HEADER}
    src/bosch/vrte/stm/eh/eventhandler.cpp
    src/bosch/vrte/stm/eh/eventnames.cpp)

add_dependencies(stm-eh event_name_generator)

set(CM_INCLUDE_DIRECTORY)
if(CM_ACTIVATED)
    list(APPEND CM_INCLUDE_DIRECTORY $<TARGET_PROPERTY:stm-cm,INCLUDE_DIRECTORIES>)
endif()


target_include_directories(stm-eh PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-fgm,INCLUDE_DIRECTORIES>
    ${CM_INCLUDE_DIRECTORY}
    $<TARGET_PROPERTY:stm-smm,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-sh,INCLUDE_DIRECTORIES>)

set_target_properties(stm-eh PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_EH_PUBLIC_HEADER}")

target_compile_definitions(stm-eh PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
