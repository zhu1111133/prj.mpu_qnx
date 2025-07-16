#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(TEST_NAME "sota_CT")

stm_unittest(
    NAME ${TEST_NAME}
    TYPE CT
    SOURCES
        sota_CT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/update_request/updatepersistency.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/sotastrategies.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/statemachine.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/statemachinemanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/transitiontable.cpp

    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/update_request
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/update_allowed
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/sota_CT
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks

    LIBRARIES
        araper
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>

    EXPORT_DYNAMIC_WHOLE_ARCHIVE_GENERIC
)
