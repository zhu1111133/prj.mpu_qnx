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
                T_APL_APW_FGM_TimeoutRestart.cpp)

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::FGM
    EXM::APW
    EXM::APL
    EXM::REP
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support)

if (${TARGET} STREQUAL "QNX")
  target_link_libraries (gtest_${THIS_TEST_NAME})
else ()
  target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/component/apl_apw_fgm COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
