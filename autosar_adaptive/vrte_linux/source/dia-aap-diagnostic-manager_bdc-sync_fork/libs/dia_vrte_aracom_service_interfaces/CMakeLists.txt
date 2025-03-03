#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.13)

project (dia_vrte_aracom_service_interfaces)

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES} SHARED
    "VersionInfo_LibrbDmServiceInterfacesVrte.cpp"
)

set(DIA_DIAGNOSTIC_MANAGER_GENERIC_COMPONENTS_ARXMLS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_dem.arxml"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_eventmanagement.arxml"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_udsservices.arxml"
    CACHE INTERNAL ""
)

add_vrte_comapi_library("${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}_comapi"
    PROXIES
        "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor"
    SKELETONS
        "ara/diag/internal/diagnosticconversation"
        "ara/diag/internal/testerpresenteventinterface"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation"
    ARXMLS
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_COMPONENTS_ARXMLS}
)
# Make code relocatable so it can be used in shared library
set_property(TARGET "${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}_comapi"
    PROPERTY POSITION_INDEPENDENT_CODE ON
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
    PUBLIC 
        "${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}_comapi"
        ${com-communication-manager_LIBRARIES}
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Install the library and set the include path to the installed include directory
install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
    INCLUDES DESTINATION "src/${REPONAME}/${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}/include"
        COMPONENT plugin.dev
)
