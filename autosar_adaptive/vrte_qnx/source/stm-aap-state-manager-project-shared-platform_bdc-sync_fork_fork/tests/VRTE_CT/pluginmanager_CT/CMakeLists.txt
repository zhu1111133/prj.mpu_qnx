#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME pluginmanager_CT
    TYPE CT
    SOURCES
        pluginmanager_CT.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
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
    TARGET rb-sm-plugin-withinit
    TYPE CT
    SOURCES
        pluginwithinit.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/common/include
    INSTALL_FOLDER
        pluginmanager_CT
)

stm_unittest_module(
    TARGET rb-sm-plugin-withoutinit
    TYPE CT
    SOURCES
        pluginwithoutinit.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/common/include
    INSTALL_FOLDER
        pluginmanager_CT
)
