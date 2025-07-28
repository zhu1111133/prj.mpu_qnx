#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Make sure flatbuffer header file and binary files are generated before compiling all libraries and binaries
stm_unittest(
    NAME statemachinemanager_CT
    TYPE CT
    SOURCES
    statemachinemanager_CT.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks/mockcommonextif.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/statemachinemanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/sotastrategies.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/statemachine.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/transitiontable.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/fgm/functiongroupproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp

    INCLUDE_DIRS
        ${FLATBUFFERS_INCLUDE_DIR}
        ${PER_LIB_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_BINARY_DIR}/flatcfg/stm_cfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks
        ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS}
        ${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS}

    LIBRARIES
        stm-generic
        execution-manager       # for exm::Thread
        ${flatcfg-lib_LIBRARIES}
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>
)
