# © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

set(TARGET_NAME "${THIS_TEST_NAME}_app3")

add_executable(${TARGET_NAME}
    app3.cpp)

target_link_libraries(${TARGET_NAME}
    ${THIS_TEST_NAME}_comapi
    bt_utils
    bt_test_controller)

target_include_directories(${TARGET_NAME} PRIVATE 
    ${TEST_INCLUDE_DIRECTORY})

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)
