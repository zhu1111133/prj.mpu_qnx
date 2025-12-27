# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
set(ARXML_INTERFACE_ROOT_PATH  ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/interfaces/)
set(ARXML_EXECUTABLE_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/executable/)
set(ARXML_DEPLOY_ROOT_PATH     ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/deployments/)

set(UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/ar-21-11)
set(UCM_VPKGMANAGER_INTERFACES_ARXML      "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-vpkgmanager.arxml")
set(UCM_VDA_INTERFACES_ARXML              "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/sample_ucm_vehicledriver-instance.arxml")
set(UCM_VSM_INTERFACES_ARXML              "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/sample_ucm_vehiclestatemgr-instance.arxml")
set(UCM_PKGMANAGER_ARA_INTERFACES_ARXML   "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-pkgmanager.arxml")

message(STATUS "------------------------------------------------------------------------------")
message(STATUS "---                    ota_app/src environment setting                     ---")
message(STATUS "------------------------------------------------------------------------------")
message(STATUS "ARXML_INTERFACE_ROOT_PATH : ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/interfaces/")
message(STATUS "ARXML_EXECUTABLE_ROOT_PATH: ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/executable/")
message(STATUS "ARXML_DEPLOY_ROOT_PATH    : ${CMAKE_CURRENT_SOURCE_DIR}/${CUSTOMER_VARIANT}/app/arxml/deployments/")
message(STATUS "---------------------- use the arxml in the project folder -------------------")
message(STATUS "UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR=${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}")
message(STATUS "------------------------------------------------------------------------------")

add_subdirectory(${CUSTOMER_VARIANT}/app)
add_subdirectory(${CUSTOMER_VARIANT}/utils)