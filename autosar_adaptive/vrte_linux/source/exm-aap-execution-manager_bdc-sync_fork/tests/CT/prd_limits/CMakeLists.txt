#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_ProcessDriver.cpp
               )

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::PRD_BASE
    EXM::PRD
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)

if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_linux_limits COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
