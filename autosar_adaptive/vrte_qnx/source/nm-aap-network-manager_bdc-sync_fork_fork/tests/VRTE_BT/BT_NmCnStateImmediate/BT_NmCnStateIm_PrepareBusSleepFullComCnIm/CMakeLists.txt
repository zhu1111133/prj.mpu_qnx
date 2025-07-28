# Get the test name and set the project name
GET_TEST_NAME()
project("${CURRENT_TEST_NAME}" VERSION ${UDPNM_PROJECT_VERSION})

set(EXE_NAME_NODE_1 "NODE_1_${PROJECT_NAME}${MAIN_TEST_EXE}")
set(EXE_NAME_NODE_2 "NODE_2_${PROJECT_NAME}")

add_executable(${EXE_NAME_NODE_1}
    NmCnStateIm_PrepareBusSleepFullComCnIm.cpp
    ${UTILITIES_BT}/src/SMClient.cpp
    ${UTILITIES_BT}/src/UdpInterface.cpp
    ${UTILITIES_BT}/src/UdpClient.cpp
    ${UTILITIES_BT}/src/UdpServer.cpp
    ${UTILITIES_BT}/src/NmMessage.cpp
    ${UTILITIES_BT}/src/UdpServerClient.cpp
    ${UTILITIES_BT}/src/CommonFuncs.cpp
    ${GENERATED_SOURCE_DIR}/ara/nm/networkstate_proxy.cpp
    ${GENERATED_SOURCE_DIR}/ara/nm/networkstate_factory.cpp
)

target_include_directories(${EXE_NAME_NODE_1} BEFORE PRIVATE
    ${com-communication-manager_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}/com
    ${UTILITIES_BT}/include
    ${CMAKE_SOURCE_DIR}/include
    ${CORE_TYPES_INCLUDE_DIRS}
    )

target_link_libraries (${EXE_NAME_NODE_1} 
    ${GTEST_LIBRARIES} 
    ${GMOCK}
    ${LOG_FRAMEWORK_IF_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${OTHER_LIBS}
    ${com-communication-manager_LIBRARIES}
    ${CORE_TYPES_LIBRARIES}
)


add_executable(${EXE_NAME_NODE_2}
    NmSmManager.cpp
    ${UTILITIES_BT}/src/UdpInterface.cpp
    ${UTILITIES_BT}/src/UdpClient.cpp
    ${UTILITIES_BT}/src/UdpServer.cpp
    ${UTILITIES_BT}/src/NmMessage.cpp
    ${UTILITIES_BT}/src/UdpServerClient.cpp
)

target_include_directories(${EXE_NAME_NODE_2} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${UTILITIES_BT}/include
    ${CORE_TYPES_INCLUDE_DIRS})

target_link_libraries (${EXE_NAME_NODE_2} 
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${OTHER_LIBS}
    ${CORE_TYPES_LIBRARIES}
)

list(APPEND ARXML_NM_CFG_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/rb_Nm_Node_1_cfg/nm_config.arxml")

add_vrte_flatcfg_config(${CURRENT_TEST_NAME}
    #VERBOSE
    ARXMLS
        ${ARXML_NM_CFG_FILES}
    GEN_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/rb_Nm_Node_1_cfg
    FC
        nm
)

# Install the executables and config files
INSTALL_EXE(VRTE_BT ${CMAKE_EXECUTABLE_SUFFIX} ${EXE_NAME_NODE_1} 1)
INSTALL_FLAT_CFG_FILE(VRTE_BT ${CMAKE_EXECUTABLE_SUFFIX} "${CMAKE_CURRENT_SOURCE_DIR}/rb_Nm_Node_1_cfg/ma1/nm__ma1_flatcfg.bin")

INSTALL_EXE(VRTE_BT ${CMAKE_EXECUTABLE_SUFFIX} ${EXE_NAME_NODE_2} 2)
