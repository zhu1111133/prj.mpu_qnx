set(SOFTWARE_COMPONENT_NAME evmDebounce)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/EventStatus.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/EventCountStatus.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/EventTimerStatus.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TimerTaskThread.cpp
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
        ${CMAKE_CURRENT_LIST_DIR}/../evmDispacther/inc
)
# ! vrte related libs
set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/EvM/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/Svi_EvM_Event.arxml
    ${RB_CFG_PATH}/j6e_single_machine/specific_interfaces/evm_types.arxml
)

include(vrteb_fs_cli)
set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        rb.diag.svi_soceventdata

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
