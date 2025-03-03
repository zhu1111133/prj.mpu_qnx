# @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)
project(RbdiagServiceValidationTestApp)

add_dependencies(bt RbdiagServiceValidationTestApp)

add_executable(RbdiagServiceValidationTestApp EXCLUDE_FROM_ALL
    "src/ServiceValidationApp.cpp"
    "src/ValidationRoutineControlServiceAppl.cpp"
    "src/main.cpp"
)

# Treat warnings as errors
target_compile_options(RbdiagServiceValidationTestApp PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_link_libraries(RbdiagServiceValidationTestApp
    PRIVATE
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    ${com-communication-manager_LIBRARIES}
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:socket>"
    Threads::Threads
    "$<BUILD_INTERFACE:${TEST_APP_UTILS}>"
)

target_include_directories(RbdiagServiceValidationTestApp PRIVATE
"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../Utils>"
)