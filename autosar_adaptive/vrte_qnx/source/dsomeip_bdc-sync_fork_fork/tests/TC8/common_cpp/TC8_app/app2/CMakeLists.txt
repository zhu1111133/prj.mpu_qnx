#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO CORPORATION. All rights reserved.
#
# This file is property of DENSO CORPORATION. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(TARGET_NAME "${THIS_TEST_NAME}_app2")

add_executable(${TARGET_NAME}
    app2.cpp)

target_link_libraries(${TARGET_NAME}
    GTest::gtest_main
    GTest::gmock_main
    ${THIS_TEST_NAME}_comapi
    TC8_utils
    iox_ac3log_adapter)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

