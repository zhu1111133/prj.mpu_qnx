#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(STM_NM_PUBLIC_HEADER
    include/bosch/vrte/stm/nm/nm.events
    include/bosch/vrte/stm/nm/inetworkmanager.hpp
    include/bosch/vrte/stm/nm/networkmanager.hpp)

set(STM_NM_SRCS
    src/bosch/vrte/stm/nm/networkmanager.cpp)

add_library(stm-nm OBJECT
    ${STM_NM_PUBLIC_HEADER}
    ${STM_NM_SRCS})

add_dependencies(stm-nm event_name_generator)

target_include_directories(stm-nm PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<TARGET_PROPERTY:stm-eh,INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:stm-common,INCLUDE_DIRECTORIES>)

set_target_properties(stm-nm PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${STM_NM_PUBLIC_HEADER}")

target_compile_definitions(stm-nm PUBLIC $<$<BOOL:${USE_EXM_THREADS}>:STM_USE_EXM_THREAD>)
