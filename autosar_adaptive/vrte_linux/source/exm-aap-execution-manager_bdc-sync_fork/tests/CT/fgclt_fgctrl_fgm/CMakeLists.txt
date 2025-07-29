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
                T_FGCLT_FGCTRL_FGM.cpp)

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::FGM
    EXM::APW
    EXM::STATE_CLIENT
    EXM::FGCTRL
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT)

if (${TARGET} STREQUAL "QNX")
  target_link_libraries (gtest_${THIS_TEST_NAME})
else ()
  target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()

add_test(COMPONENT.ALL_FG gtest_${THIS_TEST_NAME})

set_tests_properties(COMPONENT.ALL_FG
        PROPERTIES
        TIMEOUT 120)

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/fgclt_fgctrl_fgm COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
