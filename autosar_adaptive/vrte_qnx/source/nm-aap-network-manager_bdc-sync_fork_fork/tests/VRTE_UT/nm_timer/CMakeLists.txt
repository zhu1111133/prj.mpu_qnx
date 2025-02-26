# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}")

# Add the executables
add_executable(${EXENAME}
    nm_timer_UT.cpp
    ${CMAKE_SOURCE_DIR}/source/network_management/states/src/nm_timer.cpp)
			   			   
# Settings for unit test
UNIT_TEST_SETTINGS(${EXENAME})

# Test-specific includes
target_include_directories(${EXENAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/source/network_management/states/include
    ${CMAKE_SOURCE_DIR}/source/network_management/include
    ${UTILITIES})

find_package(Threads REQUIRED)
target_link_libraries (${EXENAME}
                        PRIVATE
                        Threads::Threads
                        ${CORE_TYPES_LIBRARIES}
                        )
# Install the executable (exe_name = EXENAME , machine = 1)
INSTALL_EXE(VRTE_UT ${CMAKE_EXECUTABLE_SUFFIX} ${EXENAME} 1)
