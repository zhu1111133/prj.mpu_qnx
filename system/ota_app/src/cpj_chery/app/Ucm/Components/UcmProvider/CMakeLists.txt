# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)
set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

########   generate C++ src files from ARXML files  ########
set(ARXML_FILES
        # Interfaces
        ${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucmm_types.arxml
        ${UCM_VPKGMANAGER_INTERFACES_ARXML}
        ${UCM_PKGMANAGER_ARA_INTERFACES_ARXML}
        ${UCM_VDA_INTERFACES_ARXML}
        ${UCM_VSM_INTERFACES_ARXML}
        # ${ARXML_INTERFACE_ROOT_PATH}/Svi_PackageManagement_Deployments.arxml
        )

# #install the binary
# if (DEFINED WAVE3_VARIANT)
#     if (${WAVE3_VARIANT} STREQUAL "WAVE3.3_P")
#         message(STATUS "--> Master Svi_PackageManager_ServiceInstanceManifest_Service.arxml")
#         list(APPEND ARXML_FILES ${ARXML_DEPLOY_ROOT_PATH}/w3.3_m_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml)
#     elseif (${WAVE3_VARIANT} STREQUAL "WAVE3.3_S")
#         message(STATUS "--> Slave Svi_PackageManager_ServiceInstanceManifest_Service.arxml")
#         list(APPEND ARXML_FILES ${ARXML_DEPLOY_ROOT_PATH}/w3.3_s_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml)
#     elseif (${WAVE3_VARIANT} STREQUAL "WAVE3.2")
#         list(APPEND ARXML_FILES ${ARXML_DEPLOY_ROOT_PATH}/w3.3_m_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml)
#     endif ()
# else(DEFINED WAVE3_VARIANT)
#         message(STATUS "--> not defined WAVE3_VARIANT Svi_PackageManager_ServiceInstanceManifest_Service.arxml")
#         list(APPEND ARXML_FILES ${ARXML_DEPLOY_ROOT_PATH}/w3.3_m_instances/Svi_PackageManager_ServiceInstanceManifest_Service.arxml)    
# endif ()



generate_cpp_from_arxml_skeleton(
        VERBOSE
        SOFTWARE_COMPONENT_NAME ${SOFTWARE_COMPONENT_NAME}
        SERVICE
        ara.ucm.pkgmgr.packagemanagement
        
        ARXML ${ARXML_FILES}
)



message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
