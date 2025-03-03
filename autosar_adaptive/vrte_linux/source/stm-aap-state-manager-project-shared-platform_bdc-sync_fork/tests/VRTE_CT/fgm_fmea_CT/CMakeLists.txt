#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(TEST_NAME "fgm_fmea_CT")

stm_unittest(
    NAME ${TEST_NAME}
    TYPE CT
    SOURCES
        fgm_fmea_CT.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks/mockcommonextif.cpp

        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/fgm/functiongroupproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/sm/startupmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentgroup.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/osm/operationalstatemanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/persistency/persistencyhandler.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/nm/networkmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp

        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/fsmexamplecomponent/fsmexamplecomponentimpl.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/lookupdefault/lookupdefaultimpl.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/osm/fsmmanagerosm/fsmmanagerosmplugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/osm/fsmmanagerosm/fsmmanagerosmimpl.cpp

        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/fsmexamplecomponent/fsmexamplecomponent.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/smcosmvrte/smcosmvrte.cpp

    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/fsmexamplecomponent
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/smcosmvrte
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/fsmexamplecomponent
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/lookupdefault
        ${PROJECT_SOURCE_DIR}/extras/plugins/osm/fsmmanagerosm

    LIBRARIES
        araper
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>

    EXPORT_DYNAMIC_WHOLE_ARCHIVE_GENERIC

    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Disable plugin_init() creation in FSM plugins.
target_compile_definitions(${TEST_NAME} PRIVATE STM_USES_STATIC_LINKING)

set(FG_PLUGINS_ORIGINAL defaultfg machinefg updatefg platformfg)
# Create mocks for the Ext IF plugins
foreach(fg IN ITEMS ${FG_PLUGINS_ORIGINAL})
    stm_unittest_module(
        TARGET rb-sm-plugin-if-fg-${fg}-mock-fgm-fmea-ct
        TYPE CT
        DEFINITIONS -DPLUGIN_NAME="librb-sm-plugin-if-fg-${fg}.so"
        SOURCES
            ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks/mockextif.cpp
        INCLUDE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILENAME
            rb-sm-plugin-if-fg-${fg}
        INSTALL_FOLDER
            ${TEST_NAME}
        LINK_LIBRARIES
            stm-generic
    )
    add_dependencies(${TEST_NAME} rb-sm-plugin-if-fg-${fg}-mock-fgm-fmea-ct)
endforeach()

# Copy the FGM FSMs to the _ct_lib folder
foreach(fg IN ITEMS ${FG_PLUGINS_ORIGINAL})
    add_dependencies(${TEST_NAME} rb-sm-plugin-fgm-${fg})
    add_custom_command(
        TARGET ${TEST_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
                ${CMAKE_BINARY_DIR}/lib/librb-sm-plugin-fgm-${fg}.so
                ${CMAKE_BINARY_DIR}/_ct_lib/${TEST_NAME}/librb-sm-plugin-fgm-${fg}.so)
endforeach()
