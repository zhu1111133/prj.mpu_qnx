# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
set(SOFTWARE_COMPONENT_NAME rbCommon)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagVMStateClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagOSMStateClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagVariantClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagEthernetClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagLCMClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagLogClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagSecurityClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagCameraClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagThermalClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagPDCameraClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagDVClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagComGatewayClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagDMClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SafetyEventReporter.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagUpdateClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DiagPowerStateClient.cpp
)

########   FINDING NEEDED PACKAGES BELOW  #######
# ARA::LOG
find_package(log-framework-if)

# ARA::COM
find_package(com-communication-manager)

# ARA::DIAG
find_package(dia-diagnostic-manager CONFIG REQUIRED)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        # dia-diagnostic-manager::rb-diag
        # ${PER_LIB_LIBRARIES}
        ${HR_SDK_LIBS}
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COM_COMMUNICATION_MANAGER_INCLUDE_DIRS}
    	${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/../inc
        ${CMAKE_CURRENT_LIST_DIR}/inc
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${HR_PLATFORM_DIR}
)

set(ARXML_FILE
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/MDiag/Components/${SOFTWARE_COMPONENT_NAME}_Component.arxml

    # vm state
    
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerinout-vm-state_datatypes.arxml
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerinout-vm-state.arxml
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerout_osmstate.arxml
    # system version interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/system_info_interface.arxml
    # esm interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/esm_Interface.arxml

    # lcm interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerinout_sysmoderequest.arxml
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerout_ecustatenotifier_datatypes.arxml
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerout_ecustatenotifier.arxml

    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerinout_fastsleeprequest.arxml
    # keep awake
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerin_diag_active_request.arxml
    # log interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/logServer_interface.arxml
    # sec
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/SecManager_interface.arxml
    #camera gw interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/camgw_diag_interface.arxml
    # thermal
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/ThermalInfoInterface.arxml
    #pd camera
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/PdCamera_Interface.arxml
    #pd camera
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/CameraTest_Interface.arxml
    #dv interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/DvDiagCmd.arxml
    # add calibration interface
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/mwgw_interface.arxml
    # read calibration info
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/calibration_data_interface.arxml
    # HD MAP
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/HdMapAccountError.arxml
    # GNSS
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/gnss_diag_interface.arxml
    # GNSS
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/persistency_interface.arxml
    # update
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/update_interface.arxml
    # power state
    ${RB_CFG_PATH}/j6e_single_machine/interfaces/stm-aap-state-manager-triggerout-power-state.arxml
)

# tester present event 2408
if(VRTE_R2408_ENABLED)
set(ARXML_FILE_Present "${VRTE_SDK_ROOT}/share/arxml/base/dia-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_extended_udsservices_interfaces.arxml")
else()
set(ARXML_FILE_Present "${VRTE_SDK_ROOT}/share/arxml/dia-diagnostic-manager-rb-dm_dcm.arxml")
endif()

set(ARXML_FILES ${ARXML_FILE} ${ARXML_FILE_Present})

### generate C++ src files from ARXML files
include(vrteb_fs_cli)
set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE
        # vm state
        ara.sm.triggerinout_vmstate
        # os state
        ara.sm.triggerout_osmstate
        # variant info
        com.bosch.wave3.sysinfo.sysinfointerface
        # esm info
        com.bosch.wave3.esm.esminterface
        # lcm mode
        ara.sm.sysmode_request.triggerinout_sysmoderequest

        ara.sm.triggerout_ecustatenotifier

        ara.sm.fastsleep_request.triggerinout_fastsleeprequest

        # keep awake
        ara.sm.triggerin_diag_active_request
        # log clear
        com.bosch.wave3.logserver.logserverinterface
        # sec
        com.bosch.wave3.sec_manager.secmanagerinterface
        # camera gw interface
        rb.camera.service.cameradiaginfo
        # thermal
        com.bosch.wave3.thermal.thermalinfo
        #pd camera
        com.bosch.wave3.pdcamera.pdcameraitf
        #camera test
        com.bosch.wave3.cameratest.cameratestitf
        #dv interface
        com.bosch.wave3.dvdiag.dvdiagcmd
        #com gateway interface
        rb.aradiaggw.calibration
        # read calibration info
        com.bosch.wave3.calibration.calibrationinterface
        # HD MAP
        hd.map.data.svi_hdmapdatadatatransfer
        # tester present event
        ara.diag.internal.testerpresenteventinterface
        # camera gw interface
        com.bosch.gnss.gnssdiaginfo
        #persisty
        com.bosch.wave3.persistency.persistencyinterface
        #swupdate
        sw.update.interfaces.swdl_interface
        # power state
        ara.sm.triggerout_power_state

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
include (../../utils.cmake)

add_definitions(-Wno-builtin-macro-redefined)

redefine_file_macro(${SOFTWARE_COMPONENT_NAME})