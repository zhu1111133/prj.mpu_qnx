#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

set(TARGET_NAME "${THIS_TEST_NAME}_fs1${MAIN_TEST_EXE}")
set(TARGET_NAME2 "${THIS_TEST_NAME}_fs2${MAIN_TEST_EXE}")

add_executable(${TARGET_NAME}
    app1.cpp)

target_link_libraries(${TARGET_NAME}
    GTest::gtest_main
    ${THIS_TEST_NAME}_comapi
    bt_utils)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

target_include_directories(${TARGET_NAME} PRIVATE 
    ${TEST_INCLUDE_DIRECTORY})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${TARGET_NAME} 
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT COM_TEST_IT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}
    RENAME ${TARGET_NAME2}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}
    RENAME ${TARGET_NAME2}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT COM_TEST_IT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)
