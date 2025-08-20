# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(SOFTWARE_COMPONENT_NAME Test)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TestCases.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TestAsw.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/Testgateway.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TestCalib.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TestCamera.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/TestUpdate.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../Common/src/DiagUtilities.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../../Common/src/DiagLog.cpp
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
        # ${PER_LIB_LIBRARIES}
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
        # ${PER_LIB_INCLUDE_DIRS}
)

########   FINDING NEEDED PACKAGES ABOVE  #######

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/src
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${CMAKE_CURRENT_LIST_DIR}/../../Common/inc
        # ${CMAKE_CURRENT_LIST_DIR}/MsgHandler
)

set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6b_single_machine/executable/EvMTest/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # Interfaces
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/Svi_EvM_Fid.arxml

    # Interfaces
    ${RB_CFG_PATH}/j6b_single_machine/interfaces/Svi_EvM_Event.arxml
    ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/mwgw_event_interface.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/shadow_mode_data.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/einc_interface.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/gnss_diag_interface.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/mwgw_interface.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/camgw_diag_interface.arxml

    ${RB_CFG_PATH}/j6b_single_machine/interfaces/update_interface.arxml
)

include(vrteb_fs_cli)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} ${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        rb.com.mwgw.event.eventreport

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_update ${SOFTWARE_COMPONENT_NAME}_update_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        sw.update.interfaces.swdl_interface
    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_update}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_gnss ${SOFTWARE_COMPONENT_NAME}_gnss_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
        com.bosch.gnss.gnssdiaginfo

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_gnss}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_calibration ${SOFTWARE_COMPONENT_NAME}_calibration_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
    rb.aradiaggw.calibration

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_calibration}
    ARXML ${ARXML_FILES}
)

set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_camera ${SOFTWARE_COMPONENT_NAME}_camera_skeleton_lib)
vrteb_generate_comapi(
    SERVICE
    rb.camera.service.cameradiaginfo

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_camera}
    ARXML ${ARXML_FILES}
)

set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        rb.diag.svi_socfiddata

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)

set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_event svi_${SOFTWARE_COMPONENT_NAME}_event_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        rb.diag.svi_soceventdata

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_event}
    ARXML ${ARXML_FILES}
)

set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow svi_${SOFTWARE_COMPONENT_NAME}_shadow_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        shadow.mode.data.svi_shadowmodedatatransfer

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow}
    ARXML ${ARXML_FILES}
)

set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_einc svi_${SOFTWARE_COMPONENT_NAME}_einc_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        com.bosch.wave3.einc.eincinterface

    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_einc}
    ARXML ${ARXML_FILES}
)



target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_gnss}
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_calibration}
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_camera}
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}_update}
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_event}
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_shadow}
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}_einc}
)
#################################################################################
#                Utility setting for Cmake file                                 #
#################################################################################
include (../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})

