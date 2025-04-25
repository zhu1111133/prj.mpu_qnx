set(SOFTWARE_COMPONENT_NAME esmHandler)

if(DEFINED ENV{ROOT_CUSTOMER_PATH})
    message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")
    include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
else()
    message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")
endif()

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/esmHandlerDiagIf.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/esmLog.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/EsmShellCmd.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsm.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsmDiag.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsmEfuse.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsmNwMgr.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsmServer.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CEsmUr.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CNetif.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/switchmgr/CRMU.cpp
)

########   FINDING NEEDED PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if)
# ARA::COM
find_package(com-communication-manager)

add_library(third-party STATIC IMPORTED)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        third-party
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
)

########   FINDING NEEDED PACKAGES ABOVE  #######
if ("${TARGET}" STREQUAL "QNX")
add_definitions(-DESM_SYS_QNX)

link_libraries(libsocket.so.2)

set_target_properties(third-party PROPERTIES IMPORTED_LOCATION ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/libpcap.a)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
		${CMAKE_CURRENT_LIST_DIR}/inc/switchmgr
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
        #${ROOT_PROJECT_PATH}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/target/qnx/usr/include
        ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/target/qnx/usr/include/pcap
)
set(ARXML_FILES 
    # Component Specific	
	${RB_CFG_PATH}/j6e_single_machine/executable/esm/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
	${RB_CFG_PATH}/j6e_single_machine/interfaces/esm_Interface.arxml
)
else()

add_definitions(-DESM_SYS_LINUX)

set_target_properties(third-party PROPERTIES IMPORTED_LOCATION ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk/tools/hobot-monitor/libs/libpcap.a.1.10.0)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
		${CMAKE_CURRENT_LIST_DIR}/inc/switchmgr
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
        ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk/tools/hobot-monitor/include/pcap
        ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk/tools/hobot-monitor/include
)
set(ARXML_FILES 
    # Component Specific	
	${RB_CFG_PATH}/j6e_single_machine/executable/esm/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
	${ROOT_PROJECT_PATH}/com/vrte/interfaces/esm_Interface.arxml
)

endif()


include(vrteb_fs_cli)
set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} esmHandler_skeleton_lib)
vrteb_generate_comapi(
    SERVICE 
        com.bosch.wave3.esm.esminterface
    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
)
#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})
