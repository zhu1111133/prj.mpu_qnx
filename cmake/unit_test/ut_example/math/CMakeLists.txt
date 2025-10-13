cmake_minimum_required(VERSION 3.21)

set(COMPONENT_NAME "math")

# Create a static library for component
add_library(${COMPONENT_NAME})

# Create CMake-Alias-Target
add_library(ut_example::${COMPONENT_NAME} ALIAS ${COMPONENT_NAME})

#------------------------------------------------------------
# Private and Public include directories
#------------------------------------------------------------
# Specify include directories for the library.
target_include_directories(
    ${COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
)

# Specify source files to compile for the library
target_sources(
    ${COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/math.cpp
)

# actually not needed here as only included if unit tests are enable but needed in actual unit test implementation
if(MPC4_MCU_UNIT_TEST_ENABLED)
    add_subdirectory(test)
endif()
