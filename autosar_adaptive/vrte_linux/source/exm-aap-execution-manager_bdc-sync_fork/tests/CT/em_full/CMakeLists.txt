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
                T_ExecutionManager.cpp
                T_ExecutionManagerMocked.cpp
                )

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::EM
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT
    EXM::TEST_FCT_REPLACEMENT)

if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/em_full COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

add_subdirectory(exm_config)
