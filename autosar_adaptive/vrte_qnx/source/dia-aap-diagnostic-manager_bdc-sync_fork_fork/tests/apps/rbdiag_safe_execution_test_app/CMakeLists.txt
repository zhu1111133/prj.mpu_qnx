# @copyright 2023 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project(RbdiagSafeExecutionTestApp)

add_dependencies(bt RbdiagSafeExecutionTestApp)

add_executable(RbdiagSafeExecutionTestApp EXCLUDE_FROM_ALL
    src/SafeExecutionTestRunner.cpp
    src/SafeExecutionTestRunner.h
    src/EventSafeExecutionTest.cpp
    src/EventSafeExecutionTest.h
    src/MonitorSafeExecutionTest.cpp
    src/MonitorSafeExecutionTest.h
    src/main.cpp
)

# Treat warnings as errors
target_compile_options(RbdiagSafeExecutionTestApp PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_include_directories(RbdiagSafeExecutionTestApp PRIVATE
    src
)

target_link_libraries(RbdiagSafeExecutionTestApp PRIVATE
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    ${com-communication-manager_LIBRARIES}
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:rcheck>"
    "$<$<PLATFORM_ID:QNX>:tracelog>"
)
