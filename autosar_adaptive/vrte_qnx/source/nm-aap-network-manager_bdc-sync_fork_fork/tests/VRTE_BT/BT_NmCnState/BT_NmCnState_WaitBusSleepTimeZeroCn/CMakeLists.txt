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

list(APPEND ARXML_NM_CFG_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/config/nm_config.arxml")

add_vrte_flatcfg_config(${CURRENT_TEST_NAME}
    #VERBOSE
    ARXMLS
        ${ARXML_NM_CFG_FILES}
    GEN_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/config
    FC
        nm
)

# Install the executables and config files
INSTALL_EXE(VRTE_BT ${CMAKE_EXECUTABLE_SUFFIX} ${EXE_NAME} 1)
INSTALL_FLAT_CFG_FILE(VRTE_BT ${CMAKE_EXECUTABLE_SUFFIX} "${CMAKE_CURRENT_SOURCE_DIR}/config/ma1/nm__ma1_flatcfg.bin")
