set (CT_LOGGING_MOCKS "${CMAKE_CURRENT_SOURCE_DIR}/Mocks")

# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}${MAIN_TEST_EXE}")

# Add the same code as logging to the target component
add_library(CT_logging STATIC
    ${CMAKE_SOURCE_DIR}/source/logging/src/LogManager.cpp
)

# Includes for the target component
target_include_directories(CT_logging BEFORE PRIVATE
    ${CT_LOGGING_MOCKS}
    ${CMAKE_SOURCE_DIR}/source/logging/include
)

# Add the executables
add_executable(${EXENAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/CT_logging.cpp
)

# Settings for component test
COMPONENT_TEST_SETTINGS(${EXENAME})

# Test-specific includes
target_include_directories (${EXENAME} BEFORE PRIVATE
    ${CT_LOGGING_MOCKS}
    ${CMAKE_SOURCE_DIR}/source/logging/include
)

target_link_libraries (${EXENAME} 
    PRIVATE
    CT_logging
)

# Install the executables
INSTALL_EXE(VRTE_CT ${CMAKE_EXECUTABLE_SUFFIX} ${EXENAME} 1)
