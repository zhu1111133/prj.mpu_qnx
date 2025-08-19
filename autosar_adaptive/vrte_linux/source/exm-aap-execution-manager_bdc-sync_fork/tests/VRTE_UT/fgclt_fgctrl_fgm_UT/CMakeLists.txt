#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ClientControllerManager_UT.cpp
                )

add_test(COMPONENT.ALL_FG ${THIS_TEST_NAME})

set_tests_properties(COMPONENT.ALL_FG
        PROPERTIES
        TIMEOUT 120)

# if (${TARGET} STREQUAL "QNX")
#   target_link_libraries (${THIS_TEST_NAME})
# else ()
#   target_link_libraries (${THIS_TEST_NAME} rt pthread)
# endif ()

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::FGM
        PRIVATE EXM::STATE_CLIENT
        PRIVATE EXM::FGCTRL
        PRIVATE EXM::FGCLT
        PRIVATE EXM::UTILS
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::TEST_SUPPORT)

# install (TARGETS ${THIS_TEST_NAME} DESTINATION tests/VRTE_CT/fgclt_fgctrl_fgm COMPONENT tests
#     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
