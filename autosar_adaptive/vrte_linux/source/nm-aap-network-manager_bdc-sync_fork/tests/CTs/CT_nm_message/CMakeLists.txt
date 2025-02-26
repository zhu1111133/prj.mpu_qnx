set (CT_NM_MESSAGE_MOCKS "${CMAKE_CURRENT_SOURCE_DIR}/Mocks")

# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}${MAIN_TEST_EXE}")

# Add the same code as network_component to the target component
add_library(CT_nm_message STATIC
    ${CMAKE_SOURCE_DIR}/source/nm_message/src/NmMessage.cpp
)

# Includes for the target component
target_include_directories(CT_nm_message BEFORE PRIVATE
    ${CT_NM_MESSAGE_MOCKS}
    ${UTILITIES_CT}
    ${com-communication-manager_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}/com
    ${CMAKE_SOURCE_DIR}/source/nm_message/include
    ${CORE_TYPES_INCLUDE_DIRS}
    ${SAFE_JSON_PARSER_LIB_INCLUDE_DIRS}
)

# Add the executables
add_executable(${EXENAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/CT_nm_message.cpp
)

# Settings for component test
COMPONENT_TEST_SETTINGS(${EXENAME})

# Test-specific includes
target_include_directories (${EXENAME} BEFORE PRIVATE
    ${CT_NM_MESSAGE_MOCKS}
    ${CMAKE_SOURCE_DIR}/source/nm_message/include
    ${com-communication-manager_INCLUDE_DIRS}
    ${UTILITIES_CT}
)

target_link_libraries (${EXENAME}
    CT_nm_message
)

# Install the executables
INSTALL_EXE(CTs ${CMAKE_EXECUTABLE_SUFFIX} ${EXENAME} 1)
