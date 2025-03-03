cmake_minimum_required (VERSION 3.16)

project (hwmonitor_test_app VERSION 1.0)

set(CMAKE_VERBOSE_MAKEFILE on)

# Test App
AUX_SOURCE_DIRECTORY(. TEST_APP_SRC)

ADD_EXECUTABLE(${PROJECT_NAME}
    ${TEST_APP_SRC}
)

# if("${WAVE3_VARIANT}" STREQUAL "WAVE3.3_P")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/hwmonitor/bin)
# elseif("${WAVE3_VARIANT}" STREQUAL "WAVE3.3_S")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/hwmonitor/bin)
# elseif("${WAVE3_VARIANT}" STREQUAL "WAVE3.2")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.2_PATH}/opt/app/hwmonitor/bin)
# endif()

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/hwmonitor/bin)