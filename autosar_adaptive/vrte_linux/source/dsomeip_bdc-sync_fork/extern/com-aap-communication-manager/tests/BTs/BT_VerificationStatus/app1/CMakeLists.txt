# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

set(TARGET_NAME "${THIS_TEST_NAME}${MAIN_TEST_EXE}")

add_executable(${TARGET_NAME}
    app1.cpp)

target_link_libraries(${TARGET_NAME}
    GTest::gtest_main
    GTest::gmock_main
    ${THIS_TEST_NAME}_comapi
    bt_utils
    com_secoc_comapi)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME} 
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1 
    COMPONENT COM_TEST_IT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)
