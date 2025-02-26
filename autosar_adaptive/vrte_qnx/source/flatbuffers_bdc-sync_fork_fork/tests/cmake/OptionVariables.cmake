# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# ---- Options Summary ----

# ---------------------------------------------------------------------------------------------------------
# | Option                                        | Availability | Default                                |
# |===============================================|==============|========================================|
# | CMAKE_INSTALL_TESTDIR                         | Always       | "${CMAKE_INSTALL_DATAROOTDIR}/test"    |
# |-----------------------------------------------|--------------|----------------------------------------|
# | ARA_TEST_CTC_COVERAGE                         | Always       | OFF                                    |
# | ARA_TEST_CREATE_TARGETS_MATCHING              | Always       | "^(.*)$"                               |
# | ARA_TEST_INSTALL_EXCLUDE_FROM_ALL             | Always       | ON                                     |
# ---------------------------------------------------------------------------------------------------------


# ---- Test Install Directory ----

# Normally tests would be installed in CMAKE_INSTALL_BINDIR by default since
# they're executables.
# This is undesirable, so this variable exists to override the install location
# of test binaries separately.
# It's not project-specific because it's ok for it to be shared with and
# overridden by parent projects.
# The variable type is STRING rather than PATH, because otherwise passing
# -DCMAKE_INSTALL_TESTDIR=share/test on the command line would be expanded to
# an absolute path with the base being the current CMake directory, leading to
# errors.
#
# Note: this is not an official CMake variable.
set(
    CMAKE_INSTALL_TESTDIR "${CMAKE_INSTALL_DATAROOTDIR}/test"
    CACHE STRING "(unofficial) CMake top level test location relative to the install prefix"
)
# set it back to a PATH type for GUI assistance
set_property(CACHE CMAKE_INSTALL_TESTDIR PROPERTY TYPE PATH)
# depends on CMAKE_INSTALL_DATAROOTDIR which is marked as advanced in GNUInstallDirs
mark_as_advanced(CMAKE_INSTALL_TESTDIR)
# generate absolute path version
GNUInstallDirs_get_absolute_install_dir(
    CMAKE_INSTALL_FULL_TESTDIR
    CMAKE_INSTALL_TESTDIR
    DATAROOTDIR
)


# ---- CTC Coverage ----

# Normally enabling code coverage would be done with compiler and linker flags.
# Unfortunately CTC requires using a special CMake function and target to link
# the CTC library to the binary, so we need a special option for it.
# There is no project-specific version of this option because it is expected
# that a build would be covered as a whole, not piecemeal.
option(
    ARA_TEST_CTC_COVERAGE
    "Enable CTC code coverage for tests in ARA projects"
    OFF
)
mark_as_advanced(ARA_TEST_CTC_COVERAGE)


# --- Test Build Selection ----

# This option provides a way to selectively enable/disable tests based on
# target name (not suite/case name, or name passed to create_test).
# Regex must be written according to CMake Regex Specification.
# By default all test targets are enabled.
# There is no project-specific version of this option because the ARA version
# is flexible enough to cover project-specific use cases.
set(
    ARA_TEST_CREATE_TARGETS_MATCHING "^(.*)$"
    CACHE STRING "Only test targets matching regex in ARA projects are created and registered with CTest"
)
mark_as_advanced(ARA_TEST_CREATE_TARGETS_MATCHING)


# ---- Default Test Installation ----

# Normally one would not want to install tests by default when running
# `cmake --install .` so they are marked as EXCLUDE_FROM_ALL.
# Unfortunately, conan v1 does not properly support CMake's install command,
# and will run `--build target=install` to install everything (there is no
# option to select an install component).
# This option exists to select whether EXCLUDE_FROM_ALL should be used for the
# ${test_target_name} component. It is not used for sub-components matching
# ${test_target_name}-${kind}.
# Instead of providing a project-specific version of this option, consumers can
# use ARA_TEST_CREATE_TARGETS_MATCHING to disable tests they want to be
# excluded from installation, or they can manually install specific test
# components.
option(
    ARA_TEST_INSTALL_EXCLUDE_FROM_ALL
    "Toggle whether 'EXCLUDE_FROM_ALL' option is used on test install components in ${PROJECT_NAME} project"
    ON
)
mark_as_advanced(ARA_TEST_INSTALL_EXCLUDE_FROM_ALL)
set(test_exclude_from_all "")
if(ARA_TEST_INSTALL_EXCLUDE_FROM_ALL)
    set(test_exclude_from_all EXCLUDE_FROM_ALL)
endif()
