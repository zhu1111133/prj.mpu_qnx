#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if (NOT ${AR_VERSION} STREQUAL "R1810" )
    init_qt()

    set(EXM_ARA_EXEC_LIB           "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
    message(STATUS "EXM_ARA_EXEC_LIB =   ${EXM_ARA_EXEC_LIB}")

    setup_qt_application(
        TARGET exm_threadclient
        SOURCES exm_threadclient.cpp T_THCLT_Thread.cpp T_THCLT_ThreadAttr.cpp
        LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    set (ADDITIONAL_LINKER_FLAGS "-lc -lm") 

    set_target_properties(exm_threadclient PROPERTIES LINK_FLAGS ${ADDITIONAL_LINKER_FLAGS})

    # install all apps
    install (FILES   ${EXM_ARA_EXEC_LIB}    DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

endif()
