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


include(vrteb_fs_cli)
set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/Components/DiagApp.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/DEXT/dia-diagnostic-manager-rb_diag-interfaces.arxml
	#${RB_CFG_PATH}/j6e_single_machine/executable/DiagApp/Components/DEXT_DiagnosticDescription.arxml
    # someip interfaces
    #${ROOT_PROJECT_PATH}/com/vrte/interfaces/DiagApp_interface.arxml
)

file(COPY ${ARXML_FILES} DESTINATION ${CMAKE_BINARY_DIR}/arxml)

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

### generate C++ src files from ARXML files
# message("${Green}-- pMyPort ReadDataByIdentifier  Generation -- ")
# message("Command: ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp **.arxml diagen  -o ${CMAKE_BINARY_DIR}/gen ${ColourReset}")

# execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp **.arxml -ic "TPS_MANI_CONSTR_10062" diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen)

# add_custom_target(generate_sources ALL
# 	COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp **.arxml -ic "TPS_MANI_CONSTR_10062" diagen -ftl ${VRTE_SDK_ROOT}/studioartifacts/ftls -o ${CMAKE_BINARY_DIR}/gen
#     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
#     COMMENT "Generating source files from ARXML"
# )

# --- DIAG Proxy Generation ---
message("${Green}-- DIAG IPC Proxy Generation -- ")
# file(GLOB_RECURSE DIAG_ARXML_FILES
#     # TCP Disconnect Specific
#     ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml
#     ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml
#     ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/DEXT/dia-diagnostic-manager-rb_diag-interfaces.arxml
#     # "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/*.arxml"
# )

set(DIAG_ARXML_FILES
    # TCP Disconnect Specific
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml
    ${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag.arxml
    ${RB_CFG_PATH}/j6b_single_machine/executable/diag_app/DEXT/dia-diagnostic-manager-rb_diag-interfaces.arxml
    # "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/*.arxml"
)

message("The total arxml:::: ${DIAG_ARXML_FILES}")

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/gen_diag)
set(DIAG_COMMON_CMD 
    ${VRTE_FS_PROCESSOR_CLI_EXE} 
    -b ${VRTE_SDK_ROOT} 
    -v
)

foreach(f ${DIAG_ARXML_FILES})
    list(APPEND DIAG_COMMON_CMD "-i${f}")
endforeach()

list(APPEND DIAG_COMMON_CMD 
    comapi 
    -ftl ${VRTE_SDK_ROOT}/templates/com-aap-generator-templates 
    -o ${CMAKE_BINARY_DIR}/gen_diag
)

execute_process(
    COMMAND ${DIAG_COMMON_CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _diag_exec_result
    OUTPUT_VARIABLE _diag_exec_output
    ERROR_VARIABLE _diag_exec_error
)

if(NOT _diag_exec_result EQUAL 0)
    message(WARNING 
        "DIAG code generation failed during configure time!\n"
        "Error: ${_diag_exec_error}"
    )
endif()

add_custom_target(generate_diag_sources ALL
    COMMAND ${DIAG_COMMON_CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Generating SOME/IP STM Proxy/Stub files"
    VERBATIM
)


# Main application
add_executable(${PROJECT_NAME}
    ${EXE_APP_NAME}.cpp
    diag_app_read.cpp
    ${CMAKE_BINARY_DIR}/gen/diagapp/dataidentifier_myport.cpp
    # Local implementations for EcuReset handlers (located in 0x11)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x11/diag_app_hard_reset.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/0x11/diag_app_soft_reset.cpp
    # Local implementations for SecurityAccess handlers (located in 0x27)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x27/diag_app_secure_access.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/0x31/diag_app_routine_control.cpp
    # Local implementations for ReportDTC handlers (located in 0x19)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x19/diag_app_reportsupportdtc.cpp
    # Local implementations for ClearDTC handlers (located in 0x14)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x14/diag_app_cleardtc.cpp
    # Local implementations for Communication control handlers (located in 0x28)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x28/diag_app_communicationcontrol.cpp
    # Local implementations for ControlDTCSetting  handlers (located in 0x85)
    ${CMAKE_CURRENT_SOURCE_DIR}/0x85/diag_app_controldtcsetting.cpp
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
	${CMAKE_CURRENT_SOURCE_DIR}/0x11
        ${CMAKE_CURRENT_SOURCE_DIR}/0x27
    ${CMAKE_CURRENT_SOURCE_DIR}/0x19
    ${CMAKE_CURRENT_SOURCE_DIR}/0x14
    ${CMAKE_CURRENT_SOURCE_DIR}/0x31
	${CMAKE_CURRENT_SOURCE_DIR}/0x28
	${CMAKE_CURRENT_SOURCE_DIR}/0x85
        ${CMAKE_BINARY_DIR}/gen
        ${CMAKE_BINARY_DIR}/gen_diag
        ${dia_diagnostic_manager_INCLUDE_DIRS}
        ${com-communication-manager_INCLUDE_DIRS}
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
        ${com-communication-manager_LIBRARIES}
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