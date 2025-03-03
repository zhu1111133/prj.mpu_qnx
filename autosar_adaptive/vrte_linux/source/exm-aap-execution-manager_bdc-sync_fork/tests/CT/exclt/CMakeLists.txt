#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_ExecutionClientExt.cpp
                )

target_link_libraries(gtest_${THIS_TEST_NAME}
    ${GTEST_LIBS}
    EXM::EXCLT
    EXM::TEST_COMMON
    test_support)

target_include_directories(gtest_${THIS_TEST_NAME} 
    PRIVATE ${EM_APPL}/deliverables/src/exclt/inc/)

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/${THIS_TEST_NAME} COMPONENT tests
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
