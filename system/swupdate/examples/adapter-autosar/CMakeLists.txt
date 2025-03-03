aux_source_directory(. TEST_SRC_LIST)

include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)
include(${PROJ_ROOT}/cmake/Poco-Config.cmake)

# generate code
#set(SOFTWARE_COMPONENT_NAME example)
#set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")

file(GLOB_RECURSE DIAG_ARXML "${ARXML_INTERFACE_ROOT_PATH}/dia-aap-diagnostic-manager/*.arxml")
set(ARXML_LIST
        ${PROJ_ROOT}/src/app/arxml/interfaces/einc_interface.arxml
        # ${PROJ_ROOT}/src/app/arxml/deployments/w3.3_m_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml
        # ${PROJ_ROOT}/src/app/arxml/deployments/w3.3_m_instances/Svi_PackageManager_ServiceInstanceManifest_Client.arxml
        # ${PROJ_ROOT}/src/app/arxml/deployments/w3.3_s_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml
        # ${PROJ_ROOT}/src/app/arxml/interfaces/Svi_PackageManagement_Deployments.arxml
        ${PROJ_ROOT}/src/app/arxml/interfaces/einc_interface.arxml
        ${PROJ_ROOT}/src/app/arxml/interfaces/esm_Interface.arxml
        ${PROJ_ROOT}/src/app/arxml/interfaces/param_interface.arxml
        ${PROJ_ROOT}/src/app/arxml/interfaces/SecManager_interface.arxml
        ${CMAKE_CURRENT_LIST_DIR}/Interface.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_eth_upgrade.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_enter_bootloader.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ara_com_server.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ara_com_client.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ara_per.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ucmm_client.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ota_client.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ara_security.arxml
        ${CMAKE_CURRENT_LIST_DIR}/test_ucmm_parm_client.arxml
        ${CMAKE_CURRENT_LIST_DIR}/adapter-autosar_PersistencyDeployment.arxml
        ${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucmm_types.arxml
        ${UCM_VPKGMANAGER_INTERFACES_ARXML}
        ${UCM_PKGMANAGER_ARA_INTERFACES_ARXML}
        ${UCM_VDA_INTERFACES_ARXML}
        ${UCM_VSM_INTERFACES_ARXML}
        ${DIAG_ARXML}
        ${CMAKE_CURRENT_LIST_DIR}/test_ara_diag_uds_client.arxml
        ${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucmm_types.arxml
        )



message(STATUS "-------------------vrteb_generate_comapi--------${ARACOM_IFGEN} ------------")





foreach (TEST_SRC ${TEST_SRC_LIST})
    STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME ${TEST_SRC})
    message(STATUS "add test tool:${TEST_EXE_NAME}")
    message(STATUS "code:${TEST_SRC}")
    string(FIND ${TEST_EXE_NAME} "server" var)
    add_executable(${TEST_EXE_NAME} ${TEST_SRC})


    link_and_include_autosar(${TEST_EXE_NAME})
    link_and_include_poco(${TEST_EXE_NAME})
    link_and_include_utility(${TEST_EXE_NAME})

#    target_include_directories(${TEST_EXE_NAME} PUBLIC ${ARACOM_IFGEN})

    target_link_libraries(${TEST_EXE_NAME} PUBLIC pthread )
    if (var LESS  0)
    message(STATUS "--->Client")
    generate_cpp_from_arxml_proxy(
            VERBOSE
            SOFTWARE_COMPONENT_NAME ${TEST_EXE_NAME}

            SERVICE
            ara.ucm.pkgmgr.vdi.vehicledriverapplication
            ara.ucm.vpkgmgr.vehiclepackagemanagement
            com.bosch.wave3.einc.eincinterface
            com.bosch.wave3.sec_manager.secmanagerinterface
            ara.ucm.pkgmgr.packagemanagement
            ara.ucm.pkgmgr.vehiclestatemanager
            com.bosch.wave3.esm.esminterface
            com.bosch.wave3.param.paraminterfacepackage
            bosch.vrte.dia.rb_diag_udsservices.ara_com.servicehandler.servicehandler

            ARXML ${ARXML_LIST}
    )

    else()
    message(STATUS "--->Server")
    generate_cpp_from_arxml_skeleton(
            VERBOSE
            SOFTWARE_COMPONENT_NAME ${TEST_EXE_NAME}

            SERVICE
            ara.ucm.pkgmgr.vdi.vehicledriverapplication
            ara.ucm.vpkgmgr.vehiclepackagemanagement
            com.bosch.wave3.einc.eincinterface
            com.bosch.wave3.sec_manager.secmanagerinterface
            ara.ucm.pkgmgr.packagemanagement
            ara.ucm.pkgmgr.vehiclestatemanager
            com.bosch.wave3.esm.esminterface
            com.bosch.wave3.param.paraminterfacepackage
            bosch.vrte.dia.rb_diag_udsservices.ara_com.servicehandler.servicehandler

            ARXML ${ARXML_LIST}
    )

    endif()


    install(TARGETS ${TEST_EXE_NAME} ARCHIVE DESTINATION ${CMAKE_BINARY_DIR}/opt/app/)


endforeach (TEST_SRC ${TEST_SRC_LIST})





