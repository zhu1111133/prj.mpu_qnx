# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "Exe_Diag_App")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

set(HB_IPCFHAL_JSON_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/EvM_ipcfhal_config.json)

# --- SDK Path and Platform Configuration ---
set(DIAG_APP_BASE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(J6B_SDK_PATH "${DIAG_APP_BASE_DIR}/../../../chipcode/j6b_sdk")
get_filename_component(J6B_SDK_PATH "${J6B_SDK_PATH}" ABSOLUTE)

# Confirmed location for HR-specific and common libraries after SDK compilation
set(HR_SDK_BUILT_LIBS_DIR "${J6B_SDK_PATH}/install/aarch64le/lib")
set(HR_SDK_BUILT_INCLUDES_DIR "${J6B_SDK_PATH}/install/usr/include")

# Detect QNX environment for conditional compilation and linking
if (CMAKE_SYSTEM_NAME MATCHES "QNX" OR EXISTS "$ENV{QNX_TARGET}")
    set(QNX TRUE)
    add_definitions(-DQNX_AARCH64)
else()
    set(QNX FALSE)
endif()
# --- End SDK Configuration ---


###### Find needed packages ######
# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

# ARA::DIA
find_package(dia-diagnostic-manager CONFIG REQUIRED)
#find_package(ara-core REQUIRED)
#find_package(ara-log REQUIRED)

# STM
find_package(stm-project-if CONFIG REQUIRED) 

include(vrteb_fs_cli)

# Define ARXML files for Diagnostic Generation
set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/Components/DiagApp.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml
	#${RB_CFG_PATH}/j6e_single_machine/executable/DiagApp/Components/DEXT_DiagnosticDescription.arxml
    # someip interfaces
    #${ROOT_PROJECT_PATH}/com/vrte/interfaces/DiagApp_interface.arxml
)

file(COPY ${ARXML_FILES} DESTINATION ${CMAKE_BINARY_DIR}/arxml)

### generate C++ src files from ARXML files (Diagnostic)
message("${Green}-- pMyPort ReadDataByIdentifier  Generation -- ")
message("Command: ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_BINARY_DIR}/arxml -fp **.arxml diagen -o ${CMAKE_BINARY_DIR}/gen ${ColourReset}")


execute_process(COMMAND 
    ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_BINARY_DIR}/arxml -fp "**.arxml" diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _diag_gen_result
)
if(NOT _diag_gen_result EQUAL 0)
    message(WARNING "Diagnostic code generation failed during configure time!")
endif()

add_custom_target(generate_sources ALL
    COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_BINARY_DIR}/arxml -fp "**.arxml" diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Generating source files from ARXML (Diagnostic)"
    VERBATIM
)

# --- STM SOME/IP Proxy Generation ---
message("${Green}-- STM IPC Proxy Generation -- ")

set(STM_ARXML_LIST
    # Executable/process/component definitions needed for IPC instance resolution
    # ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/Components/Exe_Diag_App_ExecutionManifest.arxml
    ${RB_CFG_PATH}/j6b_single_machine/ExecutionManifest_sec/Exe_Diag_App_ExecutionManifest.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/Components/DiagApp_SwComponentTypes_CompositionSwComponentType.arxml
    
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/STM/stm-aap-state-manager-required-port-sms-prj.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/STM/stm-aap-state-manager-provided-port-triggerout_statemachine-prj.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/STM/explicit_ipc/Controller_Proxy_IPC_Instance.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/STM/explicit_ipc/TriggerOutController_Proxy_IPC_Instance.arxml

    ${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-required-port-sms.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-provided-port-triggerout_statemachine.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml

    ${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-datatypes.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-sms.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-triggerout-statemachine.arxml
)

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/gen_stm)

set(STM_COMMON_CMD 
    ${VRTE_FS_PROCESSOR_CLI_EXE} 
    -b ${VRTE_SDK_ROOT} 
    -v
)

foreach(f ${STM_ARXML_LIST})
    list(APPEND STM_COMMON_CMD "-i${f}")
endforeach()

list(APPEND STM_COMMON_CMD 
    comapi 
    -ftl ${VRTE_SDK_ROOT}/templates/com-aap-generator-templates 
    -o ${CMAKE_BINARY_DIR}/gen_stm
)

execute_process(
    COMMAND ${STM_COMMON_CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _stm_exec_result
    OUTPUT_VARIABLE _stm_exec_output
    ERROR_VARIABLE _stm_exec_error
)

if(NOT _stm_exec_result EQUAL 0)
    message(WARNING 
        "STM code generation failed during configure time!\n"
        "Error: ${_stm_exec_error}"
    )
endif()

add_custom_target(generate_stm_sources ALL
    COMMAND ${STM_COMMON_CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Generating SOME/IP STM Proxy/Stub files"
    VERBATIM
    BYPRODUCTS 
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/statemachineservice_proxy.cpp
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/triggerout_statemachine_proxy.cpp
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/sessioncontrol_proxy.cpp
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/sessioncontrol_proxy.h
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/statemachineservice_proxy.h
        ${CMAKE_BINARY_DIR}/gen_stm/ara/sm/triggerout_statemachine_proxy.h
)

set(STM_PROXY_SRC_1 "${CMAKE_BINARY_DIR}/gen_stm/ara/sm/statemachineservice_proxy.cpp")
set(STM_PROXY_SRC_2 "${CMAKE_BINARY_DIR}/gen_stm/ara/sm/triggerout_statemachine_proxy.cpp")
set(STM_PROXY_HDR_1 "${CMAKE_BINARY_DIR}/gen_stm/ara/sm/statemachineservice_proxy.h")
set(STM_PROXY_HDR_2 "${CMAKE_BINARY_DIR}/gen_stm/ara/sm/triggerout_statemachine_proxy.h")
set(STM_PROXY_SRC_3 "${CMAKE_BINARY_DIR}/gen_stm/ara/diag/internal/sessioncontrol_proxy.cpp")
set(STM_PROXY_HDR_3 "${CMAKE_BINARY_DIR}/gen_stm/ara/diag/internal/sessioncontrol_proxy.h")

set_source_files_properties(
    ${STM_PROXY_SRC_1} 
    ${STM_PROXY_SRC_2}
    ${STM_PROXY_HDR_1}
    ${STM_PROXY_HDR_2}
    ${STM_PROXY_SRC_3}
    ${STM_PROXY_HDR_3}
    PROPERTIES GENERATED TRUE
)

add_library(diag_app_stm_aracom OBJECT
    ${STM_PROXY_SRC_1}
    ${STM_PROXY_SRC_2}
    ${STM_PROXY_SRC_3}
)

add_dependencies(diag_app_stm_aracom generate_stm_sources)

target_include_directories(diag_app_stm_aracom PUBLIC
    ${CMAKE_BINARY_DIR}/gen_stm
    ${com-communication-manager_INCLUDE_DIRS}
)

target_link_libraries(diag_app_stm_aracom PUBLIC
    ${com-communication-manager_LIBRARIES}
)

set(MAIN_SOURCE ${EXE_APP_NAME}.cpp)

if("$ENV{DV_TEST}" STREQUAL "y")
    set(MAIN_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/test/dv_test_main.cpp)
endif()

add_executable(${PROJECT_NAME}
    ${MAIN_SOURCE}
    diag_app_read.cpp
    diag_app_mcu_generic_receiver.cpp
    diag_app_mcu_service_handlers.cpp
    ServiceValidationApp.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stm/stm_bsw.cpp
    ${CMAKE_BINARY_DIR}/gen/diagapp/dataidentifier_myport.cpp
    # Local implementations for EcuReset handlers (located in 0x11)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x11/diag_app_hard_reset.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/0x11/diag_app_soft_reset.cpp
    # Local implementations for SecurityAccess handlers (located in 0x27)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x27/diag_app_secure_access.cpp
    # Local implementations for ReportDTC handlers (located in 0x19)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x19/diag_app_reportsupportdtc.cpp
    # Local implementations for ClearDTC handlers (located in 0x14)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x14/diag_app_cleardtc.cpp
    # Local implementations for Communication control handlers (located in 0x28)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x28/diag_app_communicationcontrol.cpp
    # Local implementations for ControlDTCSetting  handlers (located in 0x85)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x85/diag_app_controldtcsetting.cpp
    sm_manager.cpp
    statemachineinoutproxy.cpp 
)

add_dependencies(${PROJECT_NAME} generate_sources)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    $ENV{HR_TOP_DIR}/hbre/libipc/libipcfhal/include/
    $ENV{HR_TOP_DIR}/external/liblog/include/

    ${J6B_SDK_PATH}/hbre/libipc/libipcfhal/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/
    ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
   
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/stm
	${CMAKE_CURRENT_SOURCE_DIR}/0x11
    ${CMAKE_CURRENT_SOURCE_DIR}/0x27
    ${CMAKE_CURRENT_SOURCE_DIR}/0x19
    ${CMAKE_CURRENT_SOURCE_DIR}/0x14
    ${CMAKE_CURRENT_SOURCE_DIR}/0x28
    ${CMAKE_CURRENT_SOURCE_DIR}/0x85
    ${CMAKE_BINARY_DIR}/gen
    ${CMAKE_BINARY_DIR}/gen_stm 
    ${dia_diagnostic_manager_INCLUDE_DIRS}
)

# Conditional QNX specific include paths
if(QNX)
    target_include_directories(${PROJECT_NAME} PUBLIC
        ${HR_SDK_BUILT_INCLUDES_DIR} 
        $ENV{QNX_TARGET}/aarch64le/usr/include
        ${J6B_SDK_PATH}/install/usr/include 
    )

endif(QNX)

TARGET_LINK_DIRECTORIES(
        ${PROJECT_NAME}
        PUBLIC
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib
        $ENV{SRC_INSTALL_DIR}/lib
        $ENV{QNX_TARGET}/aarch64le/lib
        $ENV{QNX_TARGET}/aarch64le/usr/lib
)

# Conditional QNX specific linker search paths
if(QNX)
    TARGET_LINK_DIRECTORIES(${PROJECT_NAME} PUBLIC
        ${HR_SDK_BUILT_LIBS_DIR}
        ${J6B_SDK_PATH}/install/aarch64le/lib 
    )

endif(QNX)

add_library(acl INTERFACE)
target_link_libraries(acl
    INTERFACE
    $ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/libacl.so.1
)

# Socket and network libraries required for ioctl functionality
find_library(SOCKET_LIB socket)

# Link the libraries.
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        dia-diagnostic-manager::rb-diag
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${SOCKET_LIB}
        diag_app_stm_aracom 
)

# Conditional QNX specific direct library links
if(QNX)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        # Core HR-specific libraries explicitly requested
        "${HR_SDK_BUILT_LIBS_DIR}/libjsoncpp.so"
        "${HR_SDK_BUILT_LIBS_DIR}/libalog.so"
        "${HR_SDK_BUILT_LIBS_DIR}/libhbipcfhal.so"
    )
else() 
    target_link_libraries(${PROJECT_NAME} PRIVATE
        alog
        jsoncpp
        hbipcfhal
    )
endif()


# install the binary
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/diag_app/bin)

#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
# function to redefine macro __FILE__
function(redefine_file_macro targetname)
    # Get all source files of the current target
    get_target_property(source_files "${targetname}" SOURCES)
    # Traverse source files
    foreach(sourcefile ${source_files})
        # Get compilation parameters of current file
        get_property(defs SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS)
        # Get absolute path
        get_filename_component(filepath "${sourcefile}" ABSOLUTE)
        # Repalce project path to NULL(path will like src/xx.cpp)
        string(REPLACE ${CMAKE_CURRENT_LIST_DIR}/src/ "" relpath ${filepath})
        # Repalce project specific path to NULL(path will be xx.cpp)
        string(REGEX REPLACE "[0-9a-zA-Z_/]+/([0-9a-zA-Z]+).cpp" "\\1.cpp" src_name "${relpath}")
        # Change __FILE__ macro with new value
        list(APPEND defs "__FILE__=\"${src_name}\"")
        # Adjust compilation parameters
        set_property(
            SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS ${defs}
            )
    endforeach()
endfunction()

# Avoid build warning as we will change macro __FILE__
add_definitions(-Wno-builtin-macro-redefined)
redefine_file_macro(${PROJECT_NAME})
include(GNUInstallDirs)
install(FILES ${HB_IPCFHAL_JSON_CONFIG} DESTINATION /${INSTALL_PATH}/opt/app/diag_app/etc)
