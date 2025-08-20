cmake_minimum_required (VERSION 3.16)

project (hwmonitor VERSION 1.0)

set(CMAKE_VERBOSE_MAKEFILE on)
set(CUSTOMER_NAME "$ENV{RB_CUSTOMER_NAME}")
#################################################   FINDING NEEDED PACKAGES BELOW  ##############################################################################################
include(vrteb_fs_cli)

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

#Find the package of PHM library, if not found, abort the build
find_package(ara-phm CONFIG REQUIRED)

if(DEFINED ENV{ROOT_CUSTOMER_PATH})

  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")

  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)

else()

  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")

endif()
message(WARNING  "RB_BUILD_TYPE: ${RB_BUILD_TYPE}")
message(WARNING  "PROJ_ROOT: ${PROJ_ROOT}")
message(WARNING  "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS   "TARGET is: ${TARGET}")
message(STATUS "ENV RB_INSTALL_PATH is defined: $ENV{RB_INSTALL_PATH}")
message(WARNING  "CUSTOMER_NAME: ${CUSTOMER_NAME}")

#enable phm according to PHM module status
if ("${TARGET}" STREQUAL "Linux")
set(LIB_NOTIFY )
elseif("${TARGET}" STREQUAL "QNX")
add_definitions(-DENABLE_PHM -DHW_J6 -DQNXVERSION -DQNX_VERSION)
set(LIB_NOTIFY fsnotify)
else()
endif()

# Test Fault Injection
set(ENABLE_TEST_INJECTION FALSE)
if("release" STREQUAL "${RB_BUILD_TYPE}" )
message(WARNING  "${RB_BUILD_TYPE} build")
else()
if("${TARGET}" STREQUAL "QNX")
     message(WARNING  "${RB_BUILD_TYPE} build enable Fault Injection")
     set(ENABLE_TEST_INJECTION TRUE)
endif()
endif()

if(${ENABLE_TEST_INJECTION})
message(WARNING  "Test Injection: ${ENABLE_TEST_INJECTION}")
if ("${TARGET}" STREQUAL "Linux")
file(GLOB_RECURSE ARXML_FILES_TEST_INJECT
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/SWTestInject.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/SWTestInject_Deployment.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/SWTestInject_Test/components/SWTestInject_TestComponent.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/instances/SWTestInjct_ServiceInstanceManifest.arxml"
)
elseif("${TARGET}" STREQUAL "QNX")
file(GLOB_RECURSE ARXML_FILES_TEST_INJECT
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/SWTestInject.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/SWTestInject_Deployment.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/SWTestInject_Test/components/SWTestInject_TestComponent.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/instances/SWTestInjct_ServiceInstanceManifest.arxml"
)
else()
file(GLOB_RECURSE ARXML_FILES_TEST_INJECT
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/SWTestInject.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/SWTestInject_Deployment.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/SWTestInject_Test/components/SWTestInject_TestComponent.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/instances/SWTestInjct_ServiceInstanceManifest.arxml"
)
endif()
ADD_DEFINITIONS(-DFAULT_INJECTION)

SET(TEST_INJECTION_COMAPI ${PROJECT_NAME}_comapi)
SET(TEST_INJECT_GEN ${PROJECT_BINARY_DIR}/_gen/test_injection)
ADD_VRTE_COMAPI_LIBRARY(${TEST_INJECTION_COMAPI}
    PROXIES  "com/bosch/wave3/testinject/swtestinject"
    SKELETONS "com/bosch/wave3/testinject/swtestinject"
    ARXMLS  ${ARXML_FILES_TEST_INJECT}
    GEN_SRC ${TEST_INJECT_GEN}
)

aux_source_directory(fault_injection INJECTION_SRC)
SET(INJECTION_INCLUDE fault_injection)
else()
SET(INJECTION_SRC "")
SET(TEST_INJECT_GEN "")
endif()

###
if("${WAVE3_BUILD_TYPE}" STREQUAL "dev")
set(NV_SDK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/standard/drive-qnx)
else()
set(NV_SDK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/safety/drive-qnx-safety)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DWIN_INTERFACE_CUSTOM")
endif()

if ("${TARGET}" STREQUAL "Linux")
file(GLOB_RECURSE ARXML_FILES_HWMONITOR
        "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/hwmonitor/exe_hwmonitor_component.arxml")
elseif("${TARGET}" STREQUAL "QNX")
ADD_DEFINITIONS(-DQNX_VERSION)
file(GLOB_RECURSE ARXML_FILES_HWMONITOR
        "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/hwmonitor/exe_hwmonitor_component.arxml")
else()
file(GLOB_RECURSE ARXML_FILES_HWMONITOR
        "${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/hwmonitor/exe_hwmonitor_component.arxml")
endif()

if(NOT ARXML_FILES_HWMONITOR)
    message(FATAL_ERROR "ARXML file not found: ${CMAKE_CURRENT_SOURCE_DIR}/../../customers/${CUSTOMER_NAME}/vrte_cfg/j6b_single_machine/executable/hwmonitor/exe_hwmonitor_component.arxml")
else()
    message(STATUS "Found ARXML file: ${ARXML_FILES_HWMONITOR}")
endif()

message(WARNING  "PHM ARXML: ${ARXML_FILES_HWMONITOR}")

SET(phm_supervised_entity_GEN ${PROJECT_BINARY_DIR}/_gen/phm/)
SET(phm_supervised_entity_LIB ${PROJECT_NAME}_phm_supervised_entity)
SET(svi_soceventdata_GEN  ${PROJECT_BINARY_DIR}/_gen/diag)
#SET(svi_soceventdata_GEN  ${STM_GEN_DIR})


vrteb_generate_phm(
    OUTDIR             ${phm_supervised_entity_GEN}
    PHM_LIB            ${phm_supervised_entity_LIB}
    ARXML              ${ARXML_FILES_HWMONITOR}
    MANUAL_DEP         ON
    VERBOSE            ON
    OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR}
)

if ("${TARGET}" STREQUAL "Linux")
vrteb_generate_comapi(
    SERVICE            rb.diag.svi_soceventdata
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${svi_soceventdata_GEN}
    PROXY_LIB          hwmonitordiag-proxy
    MANUAL_DEP         TRUE
    ARXML              ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/Svi_EvM_Event.arxml
                       ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml
	                   ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/HwmonitorToDiag_interface.arxml
    FTL_PATH           ${COM_FTL_DIR}
)
elseif("${TARGET}" STREQUAL "QNX")
vrteb_generate_comapi(
    SERVICE            rb.diag.svi_soceventdata
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${svi_soceventdata_GEN}
    PROXY_LIB          hwmonitordiag-proxy
    MANUAL_DEP         TRUE
    ARXML              ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/Svi_EvM_Event.arxml
                       ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml
	                   ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte_r2408/interfaces/HwmonitorToDiag_interface.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

include_directories(
    qnx_interfaces/qnx_ipc/inc
)
else()
vrteb_generate_comapi(
    SERVICE            rb.diag.svi_soceventdata
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${svi_soceventdata_GEN}
    PROXY_LIB          hwmonitordiag-proxy
    MANUAL_DEP         TRUE
    ARXML              ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/Svi_EvM_Event.arxml
                       ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml
	                   ${CMAKE_CURRENT_SOURCE_DIR}/../../com/vrte/interfaces/HwmonitorToDiag_interface.arxml
    FTL_PATH           ${COM_FTL_DIR}
)
endif()
message(WARNING "phm_supervised_entity_GEN : ${phm_supervised_entity_GEN}")
message(WARNING "phm_supervised_entity_LIB : ${phm_supervised_entity_LIB}")

include_directories(
    hwmonitor/inc/
    utils/inc
    common/
    ##qnx_interfaces/qnx_ipc/inc
    qnx_interfaces/qnx_thread/inc
    qnx_interfaces/system_interface/inc
    qnx_interfaces/dos_interfaces/inc
    ${INJECTION_INCLUDE}
    ${TEST_INJECT_GEN}
    ${phm_supervised_entity_GEN}
    #${CMAKE_CURRENT_SOURCE_DIR}/../../driveos/standard/drive-qnx/include/
    ##${NV_SDK_DIR}/include/
    ##${NV_SDK_DIR}/auto-safety/ccplex_sf/SafetyServices/
    # ${NV_SDK_DIR}/auto-safety/ccplex_sf/Fsi-ccplex-com/inc
    ${log-framework-if_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}
    ${exm-executionclient-lib_INCLUDE_DIRS}
	${svi_soceventdata_GEN}
	communication/diag/inc
	${RB_INSTALL_PATH}/../../../../install/usr/include
	${HR_PLATFORM_DIR}
)

#AUX_SOURCE_DIRECTORY(qnx_interfaces/qnx_ipc/src QNX_IPC_SRC)
AUX_SOURCE_DIRECTORY(qnx_interfaces/qnx_thread/src QNX_THREAD_SRC)
AUX_SOURCE_DIRECTORY(qnx_interfaces/system_interface/src SYSTEM_INTERFACE_SRC)
AUX_SOURCE_DIRECTORY(qnx_interfaces/dos_interfaces/src DOS_INTERFACE_SRC)
##AUX_SOURCE_DIRECTORY(hwmonitor/src HWMONITOR_SRC)
AUX_SOURCE_DIRECTORY(common COMMON_SRC)
AUX_SOURCE_DIRECTORY(hwmonitor MAIN_SRC)
AUX_SOURCE_DIRECTORY(utils/src UTILS_SRC)
AUX_SOURCE_DIRECTORY(communication/diag/src DIAG_CLIENT)

if ("${TARGET}" STREQUAL "Linux")
set (HWMONITOR_SRC 
    ${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/CpuMonitor.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/HwmManager.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/LinuxMemoryMonitor.cpp
)
elseif("${TARGET}" STREQUAL "QNX")
AUX_SOURCE_DIRECTORY(qnx_interfaces/qnx_ipc/src QNX_IPC_SRC)
set (HWMONITOR_SRC 
    ${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/Qnx/CpuMonitor.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/HwmManager.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/hwmonitor/src/Qnx/MemoryMonitor.cpp
)
else()
endif()

ADD_EXECUTABLE(${PROJECT_NAME}
    ${MAIN_SRC}
    ${COMMON_SRC}
    ${HWMONITOR_SRC}
    ${QNX_IPC_SRC}
    ${QNX_THREAD_SRC}
    ${SYSTEM_INTERFACE_SRC}
    ${DOS_INTERFACE_SRC}
    ${INJECTION_SRC}
    ${UTILS_SRC}
	${DIAG_CLIENT}
)

message(WARNING "RB_INSTALL_PATH : ${RB_INSTALL_PATH}")
message(WARNING "RB_CUSTOMER_NAME : ${RB_CUSTOMER_NAME}")
message(WARNING "HR_PLATFORM_DIR : ${HR_PLATFORM_DIR}")

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
##PUBLIC
PRIVATE
    ${phm_supervised_entity_LIB}
    ${ARA_PHM_LIBRARIES}
    ${LOG_FRAMEWORK_IF_LIBRARIES}
    ${com-communication-manager_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${TEST_INJECTION_COMAPI}
	hwmonitordiag-proxy
	${HR_SDK_LIBS}
	${LIB_NOTIFY}
)


# if("${WAVE3_VARIANT}" STREQUAL "WAVE3.3_P")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/hwmonitor/bin)
# elseif("${WAVE3_VARIANT}" STREQUAL "WAVE3.3_S")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/hwmonitor/bin)
# elseif("${WAVE3_VARIANT}" STREQUAL "WAVE3.2")
    # vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${WAVE3.2_PATH}/opt/app/hwmonitor/bin)
# endif()
if ("${TARGET}" STREQUAL "Linux")
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/hwmonitor/bin)
elseif("${TARGET}" STREQUAL "QNX")
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/hwmonitor/bin)
else()
endif()

add_subdirectory(./test_app test_app)
# add_subdirectory(./mem_test_app/hwmonitor mem_test_app)
