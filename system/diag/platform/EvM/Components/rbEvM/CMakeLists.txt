set(SOFTWARE_COMPONENT_NAME rbEvM)

# add_definitions("-DDEFAULT_SERVICE_PROTOCOL=FDB_PROTO_FDBUS")

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/fidHandler.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/eventHandler.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/eventHandlerforAsw.cpp
        # ${CMAKE_CURRENT_LIST_DIR}/src/faultLightHandler.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/shadowModeHandler.cpp
        # ${CMAKE_CURRENT_LIST_DIR}/src/remoteDtcReport.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagTimer.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/src/DiagUtilities.cpp
)

# set(DIAG_FDBUS_SDK_LIBS
#     ${CMAKE_CURRENT_LIST_DIR}/../../../../vrte/prebuild/qnx_aarch64/lib/libfdbus.so
#     ${CMAKE_CURRENT_LIST_DIR}/../../../../vrte/prebuild/qnx_aarch64/lib/libfdbus-clib.so
# )

# set(rb-dlt
#     ${CMAKE_CURRENT_LIST_DIR}/../../../../vrte/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/lib/librb-dlt.so
# )
########   FINDING NEEDED PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if)

# ARA::COM
find_package(com-communication-manager)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        # ${rb-dlt}
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        # ${DIAG_FDBUS_SDK_LIBS}
        evmDebounce
        evmDispacther
        rbCommon
)


target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/rbCommon/inc
        ${CMAKE_BINARY_DIR}/gen/rbCommon
)

########   FINDING NEEDED PACKAGES ABOVE  #######

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../../Common/inc
        ${CMAKE_CURRENT_LIST_DIR}/../evmDispacther/inc
        ${CMAKE_CURRENT_LIST_DIR}/../evmDebounce/inc
        ${CMAKE_CURRENT_LIST_DIR}/../../../../vrte/prebuild/qnx_aarch64/include/   
        ${NV_EPL_DIR}
)

set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/EvM/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/Svi_EvM_Event.arxml
    ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/Svi_EvM_Fid.arxml
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/mwgw_event_interface.arxml
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/shadow_mode_data.arxml
)

include(vrteb_fs_cli)


set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        rb.com.mwgw.event.eventreport

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow ${SOFTWARE_COMPONENT_NAME}_event_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        shadow.mode.data.svi_shadowmodedatatransfer

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_event ${SOFTWARE_COMPONENT_NAME}_event_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        rb.diag.svi_soceventdata

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_event}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} ${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        rb.diag.svi_socfiddata

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
    ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow}
    ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_event}
    ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
)


#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})
