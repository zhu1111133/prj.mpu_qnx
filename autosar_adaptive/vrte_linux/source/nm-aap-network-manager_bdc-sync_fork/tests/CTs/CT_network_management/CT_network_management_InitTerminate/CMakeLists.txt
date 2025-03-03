# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}${MAIN_TEST_EXE}")

# Add build source code files for each CT
set(build_files
    ${CMAKE_CURRENT_SOURCE_DIR}/CT_network_management_InitTerminate.cpp
    )
# Add config file
set(config_files
    ${CMAKE_CURRENT_SOURCE_DIR}/config/nm_config.json
    )

add_CT_network_management(
    ${CURRENT_TEST_NAME} ${EXENAME}
    BUILD_FILES     ${build_files}
    CONFIG_FILES    ${config_files}
)
