#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2024-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# ---- Options Summary ----

# ------------------------------------------------------------------------------------------------------------------------
# | Option                           | Availability | Default                                                            |
# |==================================|==============|====================================================================|
# | BUILD_SHARED_LIBS                | Top-Level    | OFF                                                                |
# | BUILD_TESTING                    | Top-Level    | OFF                                                                |
# | CMAKE_INSTALL_CMAKEDIR           | Top-Level    | "${CMAKE_INSTALL_LIBDIR}/cmake/${package_name}-${PROJECT_VERSION}" |
# | CMAKE_INSTALL_INCLUDEDIR         | Top-Level    | "include/{package_name}-${PROJECT_VERSION}"                        |
# |----------------------------------|--------------|--------------------------------------------------------------------|
# | ARA_CORE_BUILD_SHARED_LIBS       | Always       | "${BUILD_SHARED_LIBS}"                                             |
# | ARA_CORE_BUILD_TESTING           | Always       | "${BUILD_TESTING}" AND "${PROJECT_IS_TOP_LEVEL}"                   |
# |----------------------------------|--------------|--------------------------------------------------------------------|
# | _ARA_CORE_USE_CCACHE             | Always       | OFF                                                                |
# | _ARA_CORE_BUILD_EXAMPLES         | Always       | OFF                                                                |
# | _ARA_CORE_ENABLE_WERROR          | Always       | ON                                                                 |
# | _ARA_CORE_UT_COVERAGE_ANNOTATION | Always       | ON                                                                 |
# | _ARA_CORE_GCOV_INSTRUMENT        | Always       | OFF                                                                |
# | _ARA_CORE_ADDRESS_SANITIZER      | Always       | OFF                                                                |
# | _ARA_CORE_LEAK_SANITIZER         | Always       | OFF                                                                |
# | _ARA_CORE_THREAD_SANITIZER       | Always       | OFF                                                                |
# | _ARA_CORE_UNDEFINED_SANITIZER    | Always       | OFF                                                                |
# ------------------------------------------------------------------------------------------------------------------------


# ---- Bad Options; Remove? ----

# The below options have mostly been kept for compatibility, but they should
# ideally be removed, and reasons are given below.
# If it is decided to keep them, the leading `_` should be removed from the
# name, and the table above should be updated.
#
# The following options were kept for compatibility but should be removed:
# _ARA_CORE_USE_CCACHE:
#   This one can actually be kept, but feels unnecessary.
#   No downside to having it always enabled if building as a top level project?
# _ARA_CORE_BUILD_EXAMPLES:
#   Examples should be their own target marked EXCLUDE_FROM_ALL.
#   They should not need an option to prevent them from being built.
# _ARA_CORE_GCOV_INSTRUMENT:
# _ARA_CORE_ADDRESS_SANITIZER:
# _ARA_CORE_LEAK_SANITIZER:
# _ARA_CORE_THREAD_SANITIZER:
# _ARA_CORE_UNDEFINED_SANITIZER:
#   All the above options do is set compiler and linker flags.
#   A very important rule is that this should not be done in the CMake source.
#   Instead, these should be set in a CMake(User)Presets.json file.
#
# The following options can be removed entirely in future:
# _ARA_CORE_ENABLE_WERROR:
#   CMake 3.24+ has the target property COMPILE_WARNING_AS_ERROR which is
#   initialized by the global property CMAKE_COMPILE_WARNING_AS_ERROR.
#   Use these official properties instead.
#
# The following options were kept and renamed:
# ARA_CORE_BUILD_TESTING (was ARA_ENABLE_TESTS):
#   This option should match the officially accepted global option
#   BUILD_TESTING (CTest uses this).
#   It should also be library specific and not clash with options for other
#   libraries. Read the Build Testing section further down for more thoughts on
#   the matter.

option(_ARA_CORE_USE_CCACHE                "Use ccache for accelerated rebuilds?"        OFF)
option(_ARA_CORE_BUILD_EXAMPLES            "Build ara::core examples"                    OFF)
option(_ARA_CORE_ENABLE_WERROR             "Build with -Werror enabled"                   ON)
option(_ARA_CORE_GCOV_INSTRUMENT           "Enable gcov/lcov for Native Linux builds"    OFF)
option(_ARA_CORE_UT_COVERAGE_ANNOTATION    "Support annotations in code coverage report"  ON)

# For sanitizers, see https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html
# to better understand which options can be combined
option(_ARA_CORE_ADDRESS_SANITIZER         "adds -fsanitize=address compiler flag"       OFF)
option(_ARA_CORE_LEAK_SANITIZER            "adds -fsanitize=leak    compiler flag"       OFF)
option(_ARA_CORE_THREAD_SANITIZER          "adds -fsanitize=thread compiler flag"        OFF)
option(_ARA_CORE_UNDEFINED_SANITIZER       "adds -fsanitize=undefined compiler flag"     OFF)


# ---- Build Shared Libs ----

# Sometimes it's useful to be able to single out a dependency to be built as
# static or shared, even if obtained from source.
if(PROJECT_IS_TOP_LEVEL)
    option(BUILD_SHARED_LIBS "Build library targets as SHARED" OFF)
endif()
option(
    ARA_CORE_BUILD_SHARED_LIBS
    "Override BUILD_SHARED_LIBS for ${package_name} library"
    ${BUILD_SHARED_LIBS}
)
set(build_type STATIC)
if(ARA_CORE_BUILD_SHARED_LIBS)
    set(build_type SHARED)
endif()
# don't mark BUILD_SHARED_LIBS as advanced
mark_as_advanced(ARA_CORE_BUILD_SHARED_LIBS)


# ---- Enable Testing ----

# By default tests aren't enabled even with BUILD_TESTING unless the library is
# built as a top-level project.
# This is in order to cut down on unnecessary compile times, since it's unlikely
# for users to want to run the tests of their dependencies.
set(build_testing )
if(PROJECT_IS_TOP_LEVEL)
    option(BUILD_TESTING "Build tests" OFF)
endif()
if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    set(build_testing ON)
endif()
option(
    ARA_CORE_BUILD_TESTING
    "Override BUILD_TESTING for ${package_name} library"
    ${build_testing}
)

# don't mark BUILD_TESTING as advanced
mark_as_advanced(ARA_CORE_BUILD_TESTING)


# ---- Install Include Directory ----

# Adds an extra directory to the include path by default, so that when you link
# against the target, you get `<prefix>/include/<package>-X.Y.Z` added to your
# include paths rather than `<prefix>/include`.
# This doesn't affect include paths used by consumers of this project, but helps
# prevent consumers from having access to other projects in the same include
# directory (e.g. /usr/include).
# The variable type is STRING rather than PATH, because otherwise passing
# -DCMAKE_INSTALL_INCLUDEDIR=include on the command line would expand to an
# absolute path with the base being the current CMake directory, leading to
# unexpected errors.
if(PROJECT_IS_TOP_LEVEL)
    set(
        CMAKE_INSTALL_INCLUDEDIR "include/${package_name}-${PROJECT_VERSION}"
        CACHE STRING "CMake top level include location relative to the install prefix"
    )
    # set it back to a PATH type for GUI assistance
    set_property(CACHE CMAKE_INSTALL_INCLUDEDIR PROPERTY TYPE PATH)
    # marked as advanced in GNUInstallDirs version, so we follow their lead
    mark_as_advanced(CMAKE_INSTALL_INCLUDEDIR)
    # CMAKE_INSTALL_FULL_INCLUDEDIR will be generated by GNUInstallDirs below
endif()


# do not include earlier or we can't set CMAKE_INSTALL_INCLUDEDIR above
# include required for CMAKE_INSTALL_LIBDIR below
include(GNUInstallDirs)


# ---- Install CMake Directory ----

# This allows package maintainers to freely override the installation path for
# the CMake configs.
# The path is versioned so that multiple installed versions can coexist
# together and uses the full version to aid in debugging.
# This doesn't affect search paths used by consumers of this project.
# The variable type is STRING rather than PATH, because otherwise passing
# -DCMAKE_INSTALL_CMAKEDIR=lib/cmake on the command line would expand to an
# absolute path with the base being the current CMake directory, leading to
# unexpected errors.
#
# Note: in order to get the latest compatible version by default, you should
# set CMAKE_FIND_PACKAGE_SORT_ORDER to NATURAL before calling find_package.
if(PROJECT_IS_TOP_LEVEL)
    set(
        CMAKE_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/${package_name}-${PROJECT_VERSION}"
        CACHE STRING "(unofficial) CMake top level config location relative to the install prefix"
    )
    # set it back to a PATH type for GUI assistance
    set_property(CACHE CMAKE_INSTALL_CMAKEDIR PROPERTY TYPE PATH)
    # depends on CMAKE_INSTALL_LIBDIR which is marked as advanced in GNUInstallDirs
    mark_as_advanced(CMAKE_INSTALL_CMAKEDIR)
    # generate absolute path version
    GNUInstallDirs_get_absolute_install_dir(
        CMAKE_INSTALL_FULL_CMAKEDIR
        CMAKE_INSTALL_CMAKEDIR
        CMAKEDIR
    )
elseif(NOT CMAKE_INSTALL_CMAKEDIR AND NOT CMAKE_SKIP_INSTALL_RULES)
    # required because this is unofficial and has no default set by GNUInstallDirs
    message(FATAL_ERROR "Cache variable CMAKE_INSTALL_CMAKEDIR was not defined; must be set manually")
endif()
