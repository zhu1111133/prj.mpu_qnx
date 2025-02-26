# =================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2020-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

cmake_minimum_required(VERSION 3.8.2)
# Save original compiler settings, before CMake modifies them
# This is needed for the clang-tidy setup to work correctly
if(NOT ORIGINAL_CC)
    set(ORIGINAL_CC "$ENV{CC}")
endif()

project(rb-phm)

include(${CMAKE_SOURCE_DIR}/internal-options.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/format.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/phm-central-settings.cmake)

if(BUILD_PACKAGE_TEST_BT
    OR BUILD_PACKAGE_TEST_CT
    OR BUILD_PACKAGE_TEST_UT)
    include(${CMAKE_SOURCE_DIR}/cmake/phm-testing.cmake)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type: RelWithDebInfo" FORCE)
list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)
list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/tools/config_generator)

# Deactivate compatibility mode. New behaviour is that bin will be placed in a subdir with the sw-cluster name(if defined) by vrte_fs
set(VRTEB_FLATC_BIN_COMPATIBILITY_MODE FALSE)

# Variant for ARA version
if(${ARA_VERSION} STREQUAL "ar-21-11")
    add_compile_definitions(ARA_20_11=0)
    add_compile_definitions(ARA_21_11=1)
    set(ARA_HEADER "ar_21_11")
else()
    message(FATAL_ERROR "Unsupported ARA_VERSION ${ARA_VERSION}")
endif()

# Compiler flag - Position Independent Code (fpic) to link with internal static libraries
# Compiler flag - Convert compiler warning to error (Werror)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpic -Werror")

# set -ldl only for Linux BT
if(BUILD_PACKAGE_TEST_BT AND (${CMAKE_SYSTEM_NAME} STREQUAL "Linux"))
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ldl")
endif()

if(BUILD_PACKAGE_TEST_BT AND TEST_BT_HEAP_VERIFICATION)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DBINARY_TEST_ENABLE_HEAP_MEASUREMENT")
endif()

if(ENABLE_SANITIZER_ASAN AND ENABLE_SANITIZER_TSAN)
    message(FATAL_ERROR "ASAN and TSAN cannot be used in combination")
endif()

if(ENABLE_SANITIZER_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()
if(ENABLE_SANITIZER_UBSAN)
    # Turn off vptr as it leads to compile issues
    add_compile_options(-fsanitize=undefined -fno-sanitize=vptr -fno-omit-frame-pointer)
    add_link_options(-fsanitize=undefined -fno-sanitize=vptr)
endif()
if(ENABLE_SANITIZER_TSAN)
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
endif()

# Environment variable from ara-dev
if($ENV{ARA_COVERAGE_ENABLED})
    set(COVERAGE_ENABLED ON)
endif()

message(STATUS "###################################")
message(STATUS "# CMake build type: " ${CMAKE_BUILD_TYPE})
message(STATUS "# Build Package phm-daemon: " ${BUILD_PACKAGE_DAEMON})
message(STATUS "# Build Package phm-lib: " ${BUILD_PACKAGE_LIB})
message(STATUS "# Build Package phm-recovery-lib: " ${BUILD_PACKAGE_RECOVERY_LIB})
message(STATUS "# Build unit tests: " ${BUILD_PACKAGE_TEST_UT})
message(STATUS "# Build component tests: " ${BUILD_PACKAGE_TEST_CT})
message(STATUS "# Build binary tests: " ${BUILD_PACKAGE_TEST_BT})
message(STATUS "# Heap verification in binary tests: " ${TEST_BT_HEAP_VERIFICATION})
message(STATUS "# Adaptive Autosar version: " ${ARA_VERSION})
message(STATUS "# Logging method: " ${LOG_METHOD})
message(STATUS "# Code coverage measurement for unit tests: " ${COVERAGE_ENABLED})
message(STATUS "# Following CXX flags are set:")
message(STATUS "#   " ${CMAKE_CXX_FLAGS})
message(STATUS "###################################")

# Process the CMake find_package template files
configure_file(${CMAKE_SOURCE_DIR}/cmake/ara-phmConfig.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/ara-phmConfig.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/ara-phmConfigVersion.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/ara-phmConfigVersion.cmake @ONLY)

configure_file(${CMAKE_SOURCE_DIR}/cmake/ara-phm-recovery-notificationConfig.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/ara-phm-recovery-notificationConfig.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/ara-phm-recovery-notificationConfigVersion.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/ara-phm-recovery-notificationConfigVersion.cmake @ONLY)

configure_file(${CMAKE_SOURCE_DIR}/cmake/ara-phm-daemonConfig.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/ara-phm-daemonConfig.cmake @ONLY)

# Command to create the output directory "lib" where the generated PHM library file can be stored
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Set OS specific linker flag to support different OSs
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    # Linux based OSs need the linker flag "-lrt"
    set(OS_SPECIFIC_LIBS "-lrt" CACHE INTERNAL "")
else()
    set(OS_SPECIFIC_LIBS "" CACHE INTERNAL "")
endif()


# Find dependencies
include(find_wrapper)
include(clang-tidy)

if(BUILD_PACKAGE_DAEMON
    OR BUILD_PACKAGE_TEST_BT
    OR BUILD_PACKAGE_TEST_CT
    OR BUILD_PACKAGE_TEST_UT)
    find_wrapper(com-communication-manager)
    find_wrapper(core-types)
    find_wrapper(exm-executionclient-lib)
    find_wrapper(exm-processstate-client-lib)
    find_wrapper(exm-stateclient-lib)
    find_wrapper(flatcfg-lib)
    find_wrapper(log-framework-if)
    find_wrapper(pipc_sa)
endif()

if(BUILD_PACKAGE_TEST_UT)
    if(COVERAGE_ENABLED)
        find_package(Coverage REQUIRED)
    endif()
endif()

if(BUILD_PACKAGE_LIB)
    find_wrapper(core-types)
    find_wrapper(flatcfg-lib)
    find_wrapper(log-framework-if)
    find_wrapper(pipc_sa)
endif()

if(BUILD_PACKAGE_RECOVERY_LIB)
    find_wrapper(com-communication-manager)
    find_wrapper(core-types)
    find_wrapper(exm-stateclient-lib)
    find_wrapper(log-framework-if)
endif()

if(BUILD_PACKAGE_TEST_BT)
    find_wrapper(saf-tester-daemon)
endif()

# Add special targets to only build/install certain parts.
# These can be called with:
# _build> cmake --build . --target <target>
# _build> cmake --install . --component <component>
add_custom_target(package_daemon)
add_custom_target(install_daemon
    COMMAND "${CMAKE_COMMAND}"
    --install .
    --component=package_daemon
    COMMENT "Install Daemon Binaries"
    DEPENDS package_daemon
)

add_custom_target(package_lib)
add_custom_target(install_lib
    COMMAND "${CMAKE_COMMAND}"
    --install .
    --component=package_lib
    COMMENT "Install Phm lib Binaries"
    DEPENDS package_lib
)

add_custom_target(package_recovery_lib)
add_custom_target(install_recovery_lib
    COMMAND "${CMAKE_COMMAND}"
    --install .
    --component=package_recovery_lib
    COMMENT "Install Recovery lib Binaries"
    DEPENDS package_recovery_lib
)

if(BUILD_PACKAGE_TEST_BT
    OR BUILD_PACKAGE_LIB)
    add_custom_target(package_test_bt)
    add_custom_target(install_test_bt
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=package_test_bt
        COMMENT "Install BT"
        DEPENDS package_test_bt
    )
endif()

if(BUILD_PACKAGE_TEST_CT)
    add_custom_target(package_test_ct)
    add_custom_target(install_test_ct
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=package_test_ct
        COMMENT "Install SCT"
        DEPENDS package_test_ct
    )
endif()

if(BUILD_PACKAGE_TEST_UT)
    add_custom_target(package_test_ut)
    add_custom_target(install_test_ut
        COMMAND "${CMAKE_COMMAND}"
        --install .
        --component=package_test_ut
        COMMENT "Install UT"
        DEPENDS package_test_ut
    )
endif()

# Build Software Components
add_subdirectory(studioartifacts)
add_subdirectory(source)

if(BUILD_PACKAGE_DAEMON)
install(
    FILES ${PROJECT_BINARY_DIR}/find_package/ara-phm-daemonConfig.cmake
    DESTINATION cmake/
    COMPONENT package_daemon)
endif()

if(BUILD_PACKAGE_RECOVERY_LIB)
    install(
        FILES ${PROJECT_BINARY_DIR}/find_package/ara-phm-recovery-notificationConfig.cmake
        DESTINATION lib/cmake/ara-phm-recovery-notification
        COMPONENT package_recovery_lib)
    install(
        FILES ${PROJECT_BINARY_DIR}/find_package/ara-phm-recovery-notificationConfigVersion.cmake
        DESTINATION lib/cmake/ara-phm-recovery-notification
        COMPONENT package_recovery_lib)
    install(
        TARGETS rb-phm-recovery-notification
        DESTINATION lib
        COMPONENT package_recovery_lib)
    install(
        DIRECTORY include/${ARA_HEADER}/ara/phm/
        DESTINATION include/ara/phm
        COMPONENT package_recovery_lib
        FILES_MATCHING PATTERN recovery_action.h PATTERN supervised*.h PATTERN Supervised*.h PATTERN phm_error_domain.h)
    install(
        FILES include/${ARA_HEADER}/mocks/MockRecoveryAction.hpp
        DESTINATION share/include/mocks/ara/phm
        COMPONENT package_recovery_lib)
endif()

if(BUILD_PACKAGE_LIB)
    install(
        FILES ${PROJECT_BINARY_DIR}/find_package/ara-phmConfig.cmake
        DESTINATION lib/cmake/ara-phm
        COMPONENT package_lib)
    install(
        FILES ${PROJECT_BINARY_DIR}/find_package/ara-phmConfigVersion.cmake
        DESTINATION lib/cmake/ara-phm
        COMPONENT package_lib)
    install(
        TARGETS rb-phm
        DESTINATION lib
        COMPONENT package_lib)
    install(
        DIRECTORY include/${ARA_HEADER}/ara/phm/
        DESTINATION include/ara/phm
        COMPONENT package_lib
        FILES_MATCHING PATTERN Supervised*.h PATTERN supervised*.h PATTERN phm_error_domain.h)
    install(
        FILES include/${ARA_HEADER}/mocks/MockSupervisedEntity.hpp
        DESTINATION share/include/mocks/ara/phm
        COMPONENT package_lib)
    install(
        FILES include/${ARA_HEADER}/mocks/MockSupervisedEntityImplWrapper.hpp
        DESTINATION share/include/mocks/ara/phm
        COMPONENT package_lib)
endif()

# Generate phm headers to be included in the SCA run
add_subdirectory(tests/framework/phm_code_generation)

if(BUILD_PACKAGE_TEST_BT)
    add_subdirectory(tests/framework/ted-utils)
    add_subdirectory(tests/framework/phmtest-plugin)
    add_subdirectory(tests/framework/exm-plugin)
    add_subdirectory(tests/framework/exm-mock-lib)
    add_subdirectory(tests/phm_m2m/)
    add_subdirectory(tools/resource_monitor)
    add_subdirectory(tools/heap_trace)
endif()

if(BUILD_PACKAGE_LIB)
    add_subdirectory(tests/VRTE_BT)
endif()

if(BUILD_PACKAGE_TEST_CT)
    add_subdirectory(tests/VRTE_SCT)
endif()

if(BUILD_PACKAGE_TEST_UT)
    add_subdirectory(tests/VRTE_UT)
endif()

# Generate dependencies graph dot files at _build/_info_graphviz
set(GRAPHVIZ_OUTPUT "_info_graphviz")
add_custom_target(
    graph_dep_dot
    COMMAND ${CMAKE_COMMAND} "--graphviz=${GRAPHVIZ_OUTPUT}/phm.dot" .
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
)