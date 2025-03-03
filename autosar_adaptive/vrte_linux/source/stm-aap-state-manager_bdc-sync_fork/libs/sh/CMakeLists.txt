#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(STM_SH_PUBLIC_HEADER
    include/bosch/vrte/stm/sh/sh.events
    include/bosch/vrte/stm/sh/isupervisionhandler.hpp
    include/bosch/vrte/stm/sh/supervisionhandler.hpp
    include/bosch/vrte/stm/sh/alivesupervision.hpp)

set(STM_SH_SRCS
    src/bosch/vrte/stm/sh/supervisionhandler.cpp
    src/bosch/vrte/stm/sh/alivesupervision.cpp)

add_library(stm-sh OBJECT
    ${STM_SH_PUBLIC_HEADER}
    ${STM_SH_SRCS})

add_dependencies(stm-sh event_name_generator)

target_include_directories(stm-sh PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>)

set_target_properties(stm-sh PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_SH_PUBLIC_HEADER}")

target_compile_definitions(stm-sh PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
