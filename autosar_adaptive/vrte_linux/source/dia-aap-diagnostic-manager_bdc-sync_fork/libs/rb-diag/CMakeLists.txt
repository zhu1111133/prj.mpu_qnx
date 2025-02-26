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
project (rb-diag)

set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG "rb-diag" CACHE INTERNAL "")
set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INCLUDE "include" CACHE INTERNAL "")
set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb_diag-interfaces.arxml"
    CACHE INTERNAL ""
)
set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_COMPONENTS_ARXMLS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb_diag.arxml"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-rb_diag-composition.arxml"
    CACHE INTERNAL ""
)
set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_MANIFEST_ARXMLS
    ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS}
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_COMPONENTS_ARXMLS}
    CACHE INTERNAL ""
)

# Treat warnings as errors for this directory
add_compile_options(
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

add_library(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG} SHARED)
# Our own private headers
target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    PRIVATE
        src
)
# Public API headers
target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INCLUDE}>"
)

# Make sure we don't have any left unresolved references after linking
set(no_undefined_linkers "QCC" "GNU")
if(CMAKE_CXX_COMPILER_ID IN_LIST no_undefined_linkers)
    target_link_options(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
        PRIVATE
            "LINKER:--no-undefined"
    )
endif()

# ara::com API
add_vrte_comapi_library("${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}_comapi"
    PROXIES
        "ara/diag/internal/diagnosticconversation"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition"
    SKELETONS
        "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor"
        "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition"
    ARXMLS
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_COMPONENTS_ARXMLS}
)

# Make code relocatable so it can be used in shared library
set_property(TARGET "${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}_comapi"
    PROPERTY POSITION_INDEPENDENT_CODE ON
)


# Sources are added in the subdirectories
add_subdirectory(src/bosch/vrte/dia)
# This is added after because it depends on the targets created under src/bosch/vrte/dia
add_subdirectory(src/ara/diag)

# Dependencies
###############

# Old school dependencies
target_include_directories(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    PUBLIC
        "$<BUILD_INTERFACE:${core-types_INCLUDE_DIRS}>"
    PRIVATE
        ${EXM_AAP_EXECUTION_MANAGER_COMMON_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}
)

target_link_libraries(${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    PRIVATE
        "$<BUILD_INTERFACE:${core-types_LIBRARIES}>"
        "$<BUILD_INTERFACE:${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}>"
        "$<BUILD_INTERFACE:${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB}>"
        "$<BUILD_INTERFACE:${RB_DIAG_UDSSERVICES_OBJ_LIB}>"
        "$<BUILD_INTERFACE:${RB_DIAG_COMMON_OBJ_LIB}>"
        ${com-communication-manager_LIBRARIES}
        "${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}_comapi"
)

# To make the target available from subdir
add_library(dia-diagnostic-manager::${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG} ALIAS ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG})

##copy the ara/diag header files to the include/ directory
install(
    DIRECTORY include/
    DESTINATION "${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INCLUDE}"
    COMPONENT lib.dev
)

## Install the library and set the include path to the installed include directory
install(
    TARGETS ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    EXPORT dia-diagnostic-managerTargets
    LIBRARY
        DESTINATION lib
        COMPONENT lib.runtime
)
