#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017-18 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required (VERSION 3.3)
project (dia_vrte_dcm)

set(DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM rb-dm-dcm-vrte CACHE INTERNAL "")

set (DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM_SRC
    VersionInfo_LibrbDmDcmVrte.cpp
    dia_vrte_application_state_management_adapter/dia_dyn_VrteAppStateManagementAdapter.cpp
    dia_vrte_application_state_management_adapter/dia_VrteAppStateManagementAdapter.cpp
    dia_vrte_application_state_management_adapter/dia_ApplicationStateManagementAdapterVRTE.cpp
    dia_vrte_logger/dia_vrte_logger.cpp
    dia_vrte_logger/dia_VrteTraceAdapter.cpp
    dia_vrte_logger/dia_dyn_VrteTraceAdapter.cpp
    dia_DiagConversationAdapter.cpp
    dia_TesterPresentListener.cpp
    dia_VRTEPluginDcm.cpp
    dia_dyn_VRTEPluginDcm.cpp
)


add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM} SHARED ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM_SRC})

# Treat warnings as errors
target_compile_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM} PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

#add target includes
target_include_directories (${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM}
    PRIVATE
        dia_vrte_logger
        dia_vrte_application_state_management_adapter
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM}
    PUBLIC
        ${DIA_DIAGNOSTIC_MANAGER_LIB_ARACOM_SERVICE_INTERFACES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
        ${RB_DIAGNOSTIC_MANAGER_LIB_ENGINE}
        ${RB_DIAGNOSTIC_MANAGER_LIB_UKERNEL}
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# Install the library and set the include path to the installed include directory
install(TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_DCM}
    LIBRARY DESTINATION ${REPONAME}/lib
        COMPONENT plugin.runtime
    PUBLIC_HEADER DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
    INCLUDES DESTINATION ${REPONAME}/include
        COMPONENT plugin.dev
)
