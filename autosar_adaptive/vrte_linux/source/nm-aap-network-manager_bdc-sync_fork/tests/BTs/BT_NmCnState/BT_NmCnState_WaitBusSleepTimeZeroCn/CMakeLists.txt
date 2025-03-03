# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

set(EXE_NAME "${PROJECT_NAME}${MAIN_TEST_EXE}")

add_executable(${EXE_NAME}
    NmCnState_WaitBusSleepTimeZeroCn.cpp
    ${UTILITIES_BT}/src/UdpClient.cpp
    ${UTILITIES_BT}/src/NmMessage.cpp
    ${UTILITIES_BT}/src/SMClient.cpp
    ${UTILITIES_BT}/src/CommonFuncs.cpp
    ${GENERATED_SOURCE_DIR}/ara/nm/networkstate_proxy.cpp
    ${GENERATED_SOURCE_DIR}/ara/nm/networkstate_factory.cpp
)
	
target_include_directories(${EXE_NAME} BEFORE PRIVATE
    ${com-communication-manager_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}/com
    ${UTILITIES_BT}/include
    ${CMAKE_SOURCE_DIR}/include
    ${CORE_TYPES_INCLUDE_DIRS})

target_link_libraries (${EXE_NAME} 
    ${GTEST_LIBRARIES} 
    ${GMOCK}
    ${LOG_FRAMEWORK_IF_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${OTHER_LIBS}
    ${com-communication-manager_LIBRARIES}
    ${CORE_TYPES_LIBRARIES}
)


# Install the executables and config files

#install (FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/COM_nodeData.ecucfg
#        DESTINATION config
#        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
#        )
        
INSTALL_EXE(BTs ${CMAKE_EXECUTABLE_SUFFIX} ${EXE_NAME} 1)
INSTALL_CFG_FILE(BTs ${CMAKE_EXECUTABLE_SUFFIX} "${CMAKE_CURRENT_SOURCE_DIR}/nm_start.sh" 1)
INSTALL_CFG_FILE(BTs ${CMAKE_EXECUTABLE_SUFFIX} "${CMAKE_CURRENT_SOURCE_DIR}/config/nm_config.json" 1)
