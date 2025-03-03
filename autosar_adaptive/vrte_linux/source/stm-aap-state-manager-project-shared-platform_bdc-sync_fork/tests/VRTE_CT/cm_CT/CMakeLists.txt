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
    NAME cm_CT
    TYPE CT
    SOURCES
        cm_CT.cpp
        mockcmextif.cpp

        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentgroup.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp

        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/fsmexamplecomponent/fsmexamplecomponentimpl.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/lookupdefault/lookupdefaultimpl.cpp

        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/fsmexamplecomponent/fsmexamplecomponent.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/smcosmvrte/smcosmvrte.cpp

    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/cm_CT
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/fsmexamplecomponent
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/smcosmvrte
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/fsmexamplecomponent
        ${PROJECT_SOURCE_DIR}/extras/plugins/cm/lookupdefault

    LIBRARIES
        araper
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>

    EXPORT_DYNAMIC_WHOLE_ARCHIVE_GENERIC

    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Disable plugin_init() creation in FSM plugins.
target_compile_definitions(cm_CT PRIVATE STM_USES_STATIC_LINKING)

set(CM_PLUGINS_IF_ORIGINAL status request)
# Create mocks for the Ext IF plugins
foreach(cmstate IN ITEMS ${CM_PLUGINS_IF_ORIGINAL})
    stm_unittest_module(
        TARGET rb-sm-plugin-if-compstate-${cmstate}-mock-cm-ct
        TYPE CT
        DEFINITIONS -DPLUGIN_NAME="librb-sm-plugin-if-compstate-${cmstate}.so"
        SOURCES
            ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks/mockextif.cpp
        INCLUDE_DIRS
            ${PROJECT_SOURCE_DIR}/include
        FILENAME
            rb-sm-plugin-if-compstate-${cmstate}
        INSTALL_FOLDER
            cm_CT
        LINK_LIBRARIES
            stm-generic
    )
    add_dependencies(cm_CT rb-sm-plugin-if-compstate-${cmstate}-mock-cm-ct)
endforeach()
