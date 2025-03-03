# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

# Set the name of the executable
set(EXENAME "${PROJECT_NAME}")
    
# Add the executables
add_executable(${EXENAME}
    ImmediateNmMessageSender_UT.cpp
    ${CMAKE_SOURCE_DIR}/source/network_management/states/src/ImmediateNmMessageSender.cpp)

# Settings for unit test
UNIT_TEST_SETTINGS(${EXENAME})

# Test-specific includes
target_include_directories(${EXENAME} BEFORE PRIVATE  
    ${CMAKE_CURRENT_SOURCE_DIR}/Stubs
    ${CMAKE_SOURCE_DIR}/source/network_management/
    ${CMAKE_SOURCE_DIR}/source/network_management/states/include
    ${UTILITIES}
    ${CORE_TYPES_INCLUDE_DIRS})

find_package(Threads REQUIRED)
target_link_libraries (${EXENAME}
                        Threads::Threads
                        ${CORE_TYPES_LIBRARIES}
                        )
# Install the executable (exe_name = EXENAME , machine = 1)
#INSTALL_EXE(${EXENAME} 1)

INSTALL_EXE(UTs ${CMAKE_EXECUTABLE_SUFFIX} ${EXENAME} 1)
file(GLOB CONFIG_FILES "test_data/*")
foreach(CONFIG_FILE ${CONFIG_FILES})
    INSTALL_CFG_FILE(UTs ${CMAKE_EXECUTABLE_SUFFIX} "${CONFIG_FILE}" 1)
endforeach()
