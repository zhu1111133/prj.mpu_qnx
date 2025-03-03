# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# ---- Initialize Project ----

cmake_minimum_required(VERSION 3.21)

include(cmake/PreventInSourceBuilds.cmake)

# consumer calls find_package(<package_name>)
set(package_name "flatbuffers-lib")

project(
    vrte_flatbuffers
    VERSION 4.5.5
    DESCRIPTION "Google's cross platform serialization library architected for maximum memory efficiency, adapted for VRTE usage."
    HOMEPAGE_URL "https://dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatbuffers"
    LANGUAGES CXX
)

include(cmake/OptionVariables.cmake)


# ---- Declare Library ----

# target that we can modify (e.g. set properties or add sources)
# target name should not be same as ${PROJECT_NAME}, otherwise issues for consumer if they use add_subdirectory
set(target_name "vrte-flatbuffers-lib")
add_library(${target_name} INTERFACE)

# target consumer will link against (only imported and alias targets can contain ::)
# contains :: to cause CMake configuration error rather than linker error for consumer if target is missing
add_library(vrte::flatbuffers ALIAS ${target_name})

# add sources to target
add_subdirectory(include)
add_subdirectory(source)


# ---- Library Properties ----

set_target_properties(${target_name} PROPERTIES
    EXPORT_NAME "flatbuffers"
)

# header files from /include
target_include_directories(${target_name} SYSTEM INTERFACE
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

# we require C++17 to build
target_compile_features(${target_name} INTERFACE cxx_std_17)


# ---- Install Rules ----

if(NOT CMAKE_SKIP_INSTALL_RULES)
    include(cmake/InstallRules.cmake)
endif()


# ---- Build Tests ----

if(VRTE_FLATBUFFERS_BUILD_TESTING)

    # need to enable testing in case BUILD_TESTING is disabled
    # CTest expects that the top level project enabled testing
    if(PROJECT_IS_TOP_LEVEL)
        enable_testing()
    endif()

    # add tests
    add_subdirectory(tests)

endif()
