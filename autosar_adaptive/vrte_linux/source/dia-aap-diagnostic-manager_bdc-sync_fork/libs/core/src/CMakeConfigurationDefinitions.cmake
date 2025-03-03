# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
#
# Configuration Parameter for uCore build setup
#
option (USE_FLAT_LIB_INSTALL "Install shared objects under /lib instead of /lib/<projectname>/" OFF)
option (SDK_INSTALL "Install headers as well as the binaries" ON)

# UTs ON/OFF
option (BUILD_TESTING "BUILD_TESTING [default: OFF]" OFF)

# Traces ON/OFF
option (VERBOSE_OUTPUT "Setting the built output to be verbose" OFF)

# Code Coverage
set (BUILD_COVERAGE "none" CACHE STRING "Which coverage instrumentation to use (none, ctc or gcov) [default: none]")
set_property(CACHE BUILD_COVERAGE PROPERTY STRINGS "none" "ctc" "gcov")

#
set (CUSTOM_UNITTEST_EXEC_POSTFIX  "" CACHE STRING "Postfix added to UnitTest executable")

# Generate from single UT binary scripts to run on class level
option(BUILD_UT_CREATE_SCRIPT_PER_CLASS "BUILD_UT_CREATE_SCRIPT_PER_CLASS [default: OFF]" OFF)