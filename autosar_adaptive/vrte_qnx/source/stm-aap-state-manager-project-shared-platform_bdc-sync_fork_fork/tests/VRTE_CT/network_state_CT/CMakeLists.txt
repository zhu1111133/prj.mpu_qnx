#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Make sure flatbuffer header file and binary files are generated before compiling all libraries and binaries
stm_unittest(
    NAME networkstate_CT
    TYPE CT
    SOURCES
        networkstate_CT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/network_state/network_state_impl.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks/mockcommonextif.cpp

    INCLUDE_DIRS
        ${FLATBUFFERS_INCLUDE_DIR}
        ${PER_LIB_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_BINARY_DIR}/flatcfg/stm_cfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mocks

    LIBRARIES
        stm-generic
        execution-manager       # for exm::Thread
        ${flatcfg-lib_LIBRARIES}
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>
)
