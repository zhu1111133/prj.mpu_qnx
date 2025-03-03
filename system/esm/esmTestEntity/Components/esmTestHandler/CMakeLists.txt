set(SOFTWARE_COMPONENT_NAME esmTestHandler)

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
)

########   FINDING NEEDED PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if)

# ARA::COM
find_package(com-communication-manager)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
)

########   FINDING NEEDED PACKAGES ABOVE  #######

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
)

if ("${TARGET}" STREQUAL "QNX")
set(ARXML_FILES 
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/esmTest/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/esm_Interface.arxml
)
else()
set(ARXML_FILES 
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/esmTest/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
    ${ROOT_PROJECT_PATH}/com/vrte/interfaces/esm_Interface.arxml
)
endif()

include(vrteb_fs_cli)
set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} esmTestHandler_proxy_lib)
vrteb_generate_comapi(
    SERVICE 
        com.bosch.wave3.esm.esminterface
    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
)
#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})
