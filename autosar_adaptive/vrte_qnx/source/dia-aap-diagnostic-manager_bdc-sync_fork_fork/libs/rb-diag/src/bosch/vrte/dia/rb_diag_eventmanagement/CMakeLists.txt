# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

set(RB_DIAG_EVENTMANAGEMENT_OBJ_LIB "rb-diag-eventmanagement-obj" CACHE INTERNAL "")
add_library(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB} OBJECT
    "ara_com/CAraComRbDiagMonitorSkeleton.cpp"
    "ara_com/CAraComRbDiagMonitorSkeleton.h"
    "ara_com/CAraComRbDiagConditionSkeleton.cpp"
    "ara_com/CAraComRbDiagConditionSkeleton.h"
    "ara_com/CAraComRbDiagEnableConditionsProxy.cpp"
    "ara_com/CAraComRbDiagEnableConditionsProxy.h"
    "CEnableConditionsProxyManager.h"
    "CEnableConditionsProxyManager.cpp"
    "CMonitorInternalDebouncing.cpp"
    "CMonitorInternalDebouncing.h"
    "CMonitorCounterBasedDebouncing.cpp"
    "CMonitorCounterBasedDebouncing.h"
)

target_link_libraries(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB}
    PRIVATE
        "$<BUILD_INTERFACE:${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}_comapi>"
        "$<BUILD_INTERFACE:${RB_DIAG_COMMON_OBJ_LIB}>"
)

target_include_directories(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB}
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

coverage_ctc_instrument_target(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB})

# Make code relocatable so it can be used in shared library
set_target_properties(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
