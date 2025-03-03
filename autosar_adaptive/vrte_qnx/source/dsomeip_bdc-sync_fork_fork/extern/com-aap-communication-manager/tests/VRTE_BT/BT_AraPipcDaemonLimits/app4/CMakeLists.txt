# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(TARGET_NAME "${THIS_TEST_NAME}_app4${GTEST_EXE}")

add_executable(${TARGET_NAME}
    app4.cpp)

target_link_libraries(${TARGET_NAME}
    GTest::gtest_main
    ${THIS_TEST_NAME}_comapi
    bt_utils
    bt_test_controller
    pipc_tests_common)

target_include_directories(${TARGET_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/../include)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1 
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1 
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)
