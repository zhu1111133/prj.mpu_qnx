# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# ---- Options Summary ----

# ----------------------------------------------------------------------------------------------
# | Option                                | Availability | Default                             |
# |=======================================|==============|=====================================|
# | CMAKE_INSTALL_TESTDIR                 | Always       | "${CMAKE_INSTALL_DATAROOTDIR}/test" |
# |---------------------------------------|--------------|-------------------------------------|
# | ARA_PER_CREATE_TEST_TARGETS_MATCHING  | Always       | "^(.*)$"                            |
# | ARA_PER_INSTALL_TEST_EXCLUDE_FROM_ALL | Always       | ON                                  |
# ---------------------------------------------------------------------------------------------


# ---- Test Install Directory ----

# Normally tests would be install in CMAKE_INSTALL_BINDIR by default since
# they're executables.
# This is undesirable, so this variable exists to override the install location
# of test binaries separately.
# It's not prefixed with ARA_PER because it's ok for it to be shared and
# overridden by parent projects.
# The variable type is STRING rather than PATH, because otherwise passing -DCMAKE_INSTALL_TESTDIR=share/test on the
# command line would be expanded to an absolute path with the base being the current CMake directory, leading to errors.
# Note: this is not an official CMake variable
set(
    CMAKE_INSTALL_TESTDIR "${CMAKE_INSTALL_DATAROOTDIR}/test"
    CACHE STRING "(unofficial) Default test install location"
)
mark_as_advanced(CMAKE_INSTALL_TESTDIR)


# ---- Test Build Selection ----

# This option provides a way to selectively disable/enable tests based on target
# name (not suite/case name, or name passed to create_test).
# Regex must be written according to CMake Regex Specification.
# By default all test targets are enabled.
set(
    ARA_PER_CREATE_TEST_TARGETS_MATCHING "^(.*)$"
    CACHE STRING "Only test targets matching regex are created and registered with CTest"
)
mark_as_advanced(ARA_PER_CREATE_TEST_TARGETS_MATCHING)


# ---- Default Test Installation ----

# Normally one would not want to install tests by default when running `cmake --install .` so they are marked as
# EXCLUDE_FROM_ALL.
# Unfortunately, conan v1 does not properly support CMake's install command, and will run `--build target=install` to
# install everything (there is no option to select an install component).
# This option exists to select whether EXCLUDE_FROM_ALL should be used for ara-per-test component. It is not used for
# sub-components matching ara-per-test-${kind}.
option(
    ARA_PER_INSTALL_TEST_EXCLUDE_FROM_ALL
    "Toggle whether 'EXCLUDE_FROM_ALL' option is used on ara-per-test component for ${package_name} library"
    ON
)
mark_as_advanced(ARA_PER_INSTALL_TEST_EXCLUDE_FROM_ALL)
set(test_exclude_from_all "")
if(ARA_PER_INSTALL_TEST_EXCLUDE_FROM_ALL)
    set(test_exclude_from_all EXCLUDE_FROM_ALL)
endif()
