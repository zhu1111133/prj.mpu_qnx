# Build Package is determined by conan package file therefore default always OFF
option(BUILD_PACKAGE_DAEMON "Build daemon package [default: OFF]" OFF)
option(BUILD_PACKAGE_LIB "Build lib package [default: OFF]" OFF)
option(BUILD_PACKAGE_RECOVERY_LIB "Build recovery-lib package [default: OFF]" OFF)
option(BUILD_PACKAGE_TEST_BT "Build binary test package [default: OFF]" OFF)
option(BUILD_PACKAGE_TEST_CT "Build component test package [default: OFF]" OFF)
option(BUILD_PACKAGE_TEST_UT "Build unit test package [default: OFF]" OFF)

option(ENABLE_SANITIZER_ASAN "Build with address sanitizer (ASAN) [default: off]" OFF)
option(ENABLE_SANITIZER_UBSAN "Build with undefined behavior sanitizer (UBSAN) [default: off]" OFF)
option(ENABLE_SANITIZER_TSAN "Build with thread sanitizer (TSAN) [default: off]" OFF)

# Build options not controlled by conan package files
set(LOG_METHOD "dlt" CACHE STRING "Target logging method (disabled, console, dlt)")
option(UT_COVERAGE "Support coverage measurement by the unit test executables [default: ON]" ON)
