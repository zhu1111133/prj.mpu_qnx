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
    NAME ecuresetrequest_CT
    TYPE CT
    SOURCES
        ecuresetrequest_CT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/ecureset_request/ecuresetrequestplugin.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/eh/seh_ecuresetrequest/sehecurstreqplugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/eh/seh_ecuresetrequest/sehecurstreqimpl.cpp

    INCLUDE_DIRS
        ${FLATBUFFERS_INCLUDE_DIR}
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/smcosmvrte

    LIBRARIES
        stm-generic
        execution-manager       # for exm::Thread
        ${flatcfg-lib_LIBRARIES}
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>
)

target_compile_definitions(ecuresetrequest_CT PRIVATE STM_USES_STATIC_LINKING)
