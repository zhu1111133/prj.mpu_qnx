# @copyright 2017-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project (dia_vrte_dcm)

add_library(rb-dm-dcm-vrte
    VersionInfo_LibrbDmDcmVrte.cpp
    dia_vrte_application_state_management_adapter/dia_dyn_VrteAppStateManagementAdapter.cpp
    dia_vrte_application_state_management_adapter/dia_VrteAppStateManagementAdapter.cpp
    dia_vrte_application_state_management_adapter/dia_ApplicationStateManagementAdapterVRTE.cpp
    dia_vrte_logger/dia_vrte_logger.cpp
    dia_vrte_logger/dia_VrteTraceAdapter.cpp
    dia_vrte_logger/dia_dyn_VrteTraceAdapter.cpp
    dia_VRTEPluginDcm.cpp
    dia_dyn_VRTEPluginDcm.cpp
)

# Treat warnings as errors
#target_compile_options(rb-dm-dcm-vrte PRIVATE
#    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
#)

#add target includes
target_include_directories (rb-dm-dcm-vrte
    PRIVATE
        dia_vrte_logger
        dia_vrte_application_state_management_adapter
        dia_coreplugin_doip
)

target_link_libraries(rb-dm-dcm-vrte
    PUBLIC
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
        ${RB_DIAGNOSTIC_MANAGER_LIB_DOIP}
)

coverage_ctc_instrument_target(rb-dm-dcm-vrte)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(rb-dm-dcm-vrte
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Install the library and set the include path to the installed include directory
install(TARGETS rb-dm-dcm-vrte
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
    PUBLIC_HEADER DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
    INCLUDES DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
)
