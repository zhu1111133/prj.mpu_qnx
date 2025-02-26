# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(TARGET_NAME "${THIS_TEST_NAME}${GTEST_EXE}")

add_executable(${TARGET_NAME}
    app1.cpp)

target_link_libraries(${TARGET_NAME}
    GTest::gtest_main
    ${THIS_TEST_NAME}_common_comapi
    bt_utils
    bt_test_controller)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

add_dependencies(${TARGET_NAME}
    ${THIS_TEST_NAME}_common_comapi
)

target_include_directories(${TARGET_NAME} PRIVATE 
    ${TEST_INCLUDE_DIRECTORY})
