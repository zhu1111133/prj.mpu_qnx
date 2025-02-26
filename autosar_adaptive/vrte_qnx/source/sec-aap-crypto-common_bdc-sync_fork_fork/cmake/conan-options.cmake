# Build Package is determined by conan package file therefore default always OFF

option(ENABLE_DAEMON "Build daemon package" OFF)
message(STATUS "ENABLE_DAEMON=${ENABLE_DAEMON}")

option(ENABLE_API "Build lib package" OFF)
message(STATUS "ENABLE_API=${ENABLE_API}")

option(ENABLE_TESTS "Build test package" OFF)
message(STATUS "ENABLE_TESTS=${ENABLE_TESTS}")

option(ENABLE_API_UT "Build Api ut test package" OFF)
message(STATUS "ENABLE_API_UT=${ENABLE_API_UT}")

option(ENABLE_DAEMON_UT "Build Daemon ut test package" OFF)
message(STATUS "ENABLE_DAEMON_UT=${ENABLE_DAEMON_UT}")

option(ENABLE_BT "Build binary test package" OFF)
message(STATUS "ENABLE_BT=${ENABLE_BT}")

option(ENABLE_SCT "Build component test package" OFF)
message(STATUS "ENABLE_SCT=${ENABLE_SCT}")

option(DO_COVERAGE "Support coverage measurement by the unit test executables" OFF)
message(STATUS "DO_COVERAGE=${DO_COVERAGE}")
