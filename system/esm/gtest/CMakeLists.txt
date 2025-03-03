cmake_minimum_required(VERSION 3.12)
#---start-15-->17
set(CMAKE_CXX_STANDARD 17)
#---end--
set(CMAKE_CXX_FLAGS "-DUNITTEST -D_E0X_EEA5_0_")
set(COMPONENT esm_UT)

set(TARGET "Linux")

if ("${TARGET}" STREQUAL "QNX")
add_definitions(-DESM_SYS_QNX)
add_definitions(-DVRTE_R2408)
else()
add_definitions(-DESM_SYS_LINUX)
add_definitions(-DVRTE_R2306)
endif()

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/ara/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/vrte/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/esm/gtest/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/esmHandler/src/switchmgr/*")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_GLIBCXX_USE_CXX17_ABI=0")

message("Jarvis is set to: ${CMAKE_CURRENT_LIST_DIR}")

set(MOCK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/mock)
set(SRC_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../esmEntity/)

file (GLOB ESM_SRC_LIST CONFIGURE_DEPENDS
        ${SRC_PATH}/Executable/src/*.cpp
        ${SRC_PATH}/Components/esmHandler/src/*.cpp
        #${SRC_PATH}/Components/esmHandler/src/switchmgr/*.cpp
		${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsm.cpp
		${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsmServer.cpp
		${SRC_PATH}/Components/esmHandler/src/switchmgr/CRMU.cpp
		${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsmNwMgr.cpp
		${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsmDiag.cpp
		#${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsmUr.cpp
		#${SRC_PATH}/Components/esmHandler/src/switchmgr/CNetif.cpp
		#${SRC_PATH}/Components/esmHandler/src/switchmgr/CEsmEfuse.cpp
        #${MOCK_PATH}/Components/src/eqosphy/mock_eqos_phy.cpp
)

add_library(${COMPONENT}_lib ${ESM_SRC_LIST})

file (GLOB SKELETON_LIST CONFIGURE_DEPENDS
        ${MOCK_PATH}/impl_inc/com/bosch/wave3/esm/esminterface_skeleton.cpp
        ${MOCK_PATH}/Stub/pthread_Stub.cpp
        ${MOCK_PATH}/Stub/Sys_Stub.cpp
        ${MOCK_PATH}/Stub/Time_Stub.cpp
        ${MOCK_PATH}/Stub/Func_Stub.cpp
		#===
		${MOCK_PATH}/Stub/logger.cpp
        ${MOCK_PATH}/Stub/abort.cpp
		${MOCK_PATH}/Stub/esm/CNetif_stub.cpp
		${MOCK_PATH}/Stub/esm/CEsmEfuse_stub.cpp
		${MOCK_PATH}/Stub/esm/CEsmUr_stub.cpp
)

add_library(${COMPONENT}_skeleton_lib ${SKELETON_LIST})

#---start-
#==find_package(log-framework-if)
#link_libraries(slog2) 
#libsocket.so.2 

#find_package(com-communication-manager)
#---end--

add_executable(${COMPONENT}
        ${CMAKE_CURRENT_LIST_DIR}/src/esmLog_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/EsmShellCmd_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/esmHandlerDiagIf_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsmUr_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CRMU_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsmEfuse_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsmDiag_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsmServer_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsmNwMgr_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/esmHandler_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CEsm_UT.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/CNetif_UT.cpp
)

#include esm inc
set(ESM_INC
        ${CMAKE_CURRENT_LIST_DIR}/../Common/inc
		${MOCK_PATH}
		${MOCK_PATH}/com/
        ${MOCK_PATH}/Stub/
        ${MOCK_PATH}/inc/
        ${MOCK_PATH}/impl_inc/
        ${MOCK_PATH}/Components/inc/
		${MOCK_PATH}/Components/inc/switchmgr/
        ${MOCK_PATH}/Components/inc/eqosphy/
        ${MOCK_PATH}/Components/inc/switchmgr/
        #${CMAKE_CURRENT_LIST_DIR}/../../../autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/com/
        #${CMAKE_CURRENT_LIST_DIR}/../../../autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/
        ###${CMAKE_CURRENT_LIST_DIR}/../../../driveos/qnx_sdp71/target/qnx7/usr/include/
)



include_directories(
        PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/../../../unittest/common/googletest_baremetal/gtest/googlemock/include
        PRIVATE
        ${ESM_INC}
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
        ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
)


target_link_libraries(${COMPONENT}
        gtest
        gtest_main
        gmock
        gmock_main 
        #regex
        ${com-communication-manager_LIBRARIES} 
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        ${COMPONENT}_lib
        ${COMPONENT}_skeleton_lib
        pthread

)


install(TARGETS ${COMPONENT}
	RUNTIME DESTINATION ${UT_DIR}/esm_UT)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
	DESTINATION ${UT_DIR}/esm_UT
        FILES_MATCHING
        PATTERN "*.csmes"
       )

