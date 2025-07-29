# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}${MAIN_TEST_EXE}")

# Add include files for each CT's mocks
#set(include_files
#    ${CMAKE_CURRENT_SOURCE_DIR}/Mocks/
#    )
# Add build source code files for each CT
set(build_files
    ${CT_UDP_MOCKS}/inet.cpp
    ${CT_UDP_MOCKS}/socket.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CT_udp_InitTerminate.cpp
)

add_CT_udp(
    ${CURRENT_TEST_NAME} ${EXENAME}
#    INCLUDE_FILES   ${include_files}
    BUILD_FILES     ${build_files}
)
