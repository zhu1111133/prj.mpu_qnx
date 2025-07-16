# @copyright 2023 Robert Bosch GmbH. All rights reserved.

include(GNUInstallDirs)

# ---- Options Summary ----

# -----------------------------------------------------------------------------------------------------------------
# | Option                       | Availability  | Default                                                        |
# |==============================|===============|================================================================|
# | BUILD_SHARED_LIBS            | Top-Level     | OFF                                                            |
# | BUILD_TESTING                | Top-Level     | OFF                                                            |
# | CMAKE_INSTALL_INCLUDEDIR     | Top-Level     | "include/${package_name}-${PROJECT_VERSION}"                   |
# |------------------------------|---------------|----------------------------------------------------------------|
# | ARA_VERSION                  | Always        | ""                                                             |
# |------------------------------|---------------|----------------------------------------------------------------|
# | ARA_PER_BUILD_SHARED         | Always        | ${BUILD_SHARED_LIBS}                                           |
# | ARA_PER_BUILD_TESTING        | Always        | ${BUILD_TESTING}                                               |
# | ARA_PER_INSTALL_CMAKEDIR     | Always        | "${CMAKE_INSTALL_LIBDIR}/cmake/${package_name}"                |
# | ARA_PER_INSTALL_STUDIODIR    | Always        | "${CMAKE_INSTALL_DATAROOTDIR}/studioartifacts/${package_name}" |
# -----------------------------------------------------------------------------------------------------------------


# ---- ARA Version -----

# Version of Adaptive AUTOSAR API we want to expose and build.
# Used as a macro defined in library source code, and subdirectory in /include.
# If this isn't set, some relative paths might be interpreted as absolute, so we require it to be set.
set(
    ARA_VERSION ""
    CACHE STRING "Version of Adaptive AUTOSAR API to build (expected format: ar-YY-MM)"
)
if(NOT ARA_VERSION)
    message(FATAL_ERROR "Option 'ARA_VERSION' cannot be left empty")
elseif(NOT "${ARA_VERSION}" MATCHES "^(ar-[0-9][0-9]-[0-9][0-9])$")
    message(FATAL_ERROR "Option 'ARA_VERSION' does not match expected format 'ar-YY-MM', value provided: ${ARA_VERSION}")
endif()
# normally folder variable would be snake_case because it's not a public option (it's a local variable)
# kept upper case for backwards compatibility so we don't need to change 100 tests' CMake files
string(REPLACE "-" "_" ARA_VERSION_FOLDER "${ARA_VERSION}")


# ---- Build Shared ----

# Sometimes it's useful to be able to single out a dependency to be built as
# static or shared, even if obtained from source.
if(PROJECT_IS_TOP_LEVEL)
    option(BUILD_SHARED_LIBS "Build shared libs" OFF)
endif()
option(
    ARA_PER_BUILD_SHARED
    "Override 'BUILD_SHARED_LIBS' option for ${package_name} library"
    ${BUILD_SHARED_LIBS}
)
mark_as_advanced(ARA_PER_BUILD_SHARED)
set(build_type STATIC)
if(ARA_PER_BUILD_SHARED)
    set(build_type SHARED)
endif()


# ---- Build Testing ----

# By default tests aren't enabled even with BUILD_TESTING unless the library is
# built as a top level project.
# This is in order to cut down on unnecessary compile times, since it's unlikely
# for users to want to run the tests of their dependencies.
if(PROJECT_IS_TOP_LEVEL)
    option(BUILD_TESTING "Build tests" OFF)
endif()
option(
    ARA_PER_BUILD_TESTING
    "Override 'BUILD_TESTING' option for ${package_name} library"
    #${BUILD_TESTING}
    OFF
)
mark_as_advanced(ARA_PER_BUILD_TESTING)


# ---- Install Include Directory ----

# Adds an extra directory to the include path by default, so that when you link
# against the target, you get `<prefix>/include/${package_name}-X.Y.Z` added to your
# include paths rather than `<prefix>/include`.
# This doesn't affect the include paths used by consumers of this project.
# The variable type is STRING rather than PATH, because otherwise passing -DCMAKE_INSTALL_INCLUDEDIR=include on the
# command line would be expanded to an absolute path with the base being the current CMake directory, leading to errors.
if(PROJECT_IS_TOP_LEVEL)
    set(
        CMAKE_INSTALL_INCLUDEDIR "include/${package_name}-${PROJECT_VERSION}"
        CACHE STRING ""
    )
    # marked as advanced in GNUInstallDirs version, so we follow their lead
    mark_as_advanced(CMAKE_INSTALL_INCLUDEDIR)
endif()


# ---- Install CMake Directory ----

# Allow package maintainers to freely override the installation path for CMake configs.
# This needs to be here because ${CMAKE_INSTALL_LIBDIR} is set in GNUInstallDirs.
# Make sure to update OptionVariables.cmake if this option is changed.
# The variable type is STRING rather than PATH, because otherwise passing -DCMAKE_INSTALL_INCLUDEDIR=include on the
# command line would be expanded to an absolute path with the base being the current CMake directory, leading to errors.
set(
    ARA_PER_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/${package_name}"
    CACHE STRING "CMake ${package_name} package config location relative to the install prefix"
)
# depends on CMAKE_INSTALL_LIBDIR which is marked as advanced in GNUInstallDirs, so we follow their lead
mark_as_advanced(ARA_PER_INSTALL_CMAKEDIR)


# ---- Install STUDIO Artifacts  Directory ----

# Allow package maintainers to freely override the installation path for STUDIO artifacts.
# This needs to be here because ${CMAKE_INSTALL_DATAROOTDIR} is set in GNUInstallDirs.
# Make sure to update OptionVariables.cmake if this option is changed.
# The variable type is STRING rather than PATH, because otherwise passing -DCMAKE_INSTALL_INCLUDEDIR=include on the
# command line would be expanded to an absolute path with the base being the current CMake directory, leading to errors.
set(
    ARA_PER_INSTALL_STUDIODIR "${CMAKE_INSTALL_DATAROOTDIR}/studioartifacts/${package_name}"
    CACHE STRING "CMake ${package_name} package STUDIO artifacts location relative to install prefix"
)
# depends on CMAKE_INSTALL_DATAROOTDIR which is marked as advanced in GNUInstallDirs, so we follow their lead
mark_as_advanced(ARA_PER_INSTALL_STUDIODIR)
