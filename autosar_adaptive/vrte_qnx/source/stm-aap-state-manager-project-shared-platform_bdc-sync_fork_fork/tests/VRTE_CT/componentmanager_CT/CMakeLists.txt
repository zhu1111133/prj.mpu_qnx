#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Build the unit-test.
stm_unittest(
    NAME componentmanager_CT
    TYPE CT
    SOURCES
        componentmanager_CT.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/componentmanager.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/component.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/componentpluginbase.cpp
        ${PROJECT_SOURCE_DIR}/libs/eh/src/bosch/vrte/stm/eh/eventhandler.cpp
        ${PROJECT_SOURCE_DIR}/libs/eh/src/bosch/vrte/stm/eh/eventnames.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/timeoutthread.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/thread_std.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/cm/include
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/libs/osm/include
        ${PROJECT_SOURCE_DIR}/libs/fgm/include
        ${PROJECT_SOURCE_DIR}/libs/nm/include
        ${PROJECT_SOURCE_DIR}/libs/sm/include
        ${PROJECT_SOURCE_DIR}/libs/sh/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks

    LIBRARIES
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>
)

stm_unittest_module(
    TARGET rb-sm-plugin-component01
    TYPE CT
    SOURCES
        fsmcomponent01.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/componentpluginbase.cpp
    INCLUDE_DIRS
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/cm/include
    INSTALL_FOLDER
        componentmanager_CT
)

target_compile_definitions(componentmanager_CT PRIVATE VRTE_COMPONENT_TESTING=1)
