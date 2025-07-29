# ################################################
# Global hard-coded settings
#
# These settings shall shall not be configurable
# ################################################

# Set the C++ standard for all targets.
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS ON)

# Enable all warnings
add_compile_options(-Wall -Wextra -Wunused -Wpedantic -Werror)

# TODO: Wmaybe-uninitialized wrongly pops up ands no way found yet to disable it for specific variables
# without doing redundant zero-initializations
add_compile_options(-Wno-maybe-uninitialized)

# TODO: Disable noexcept-type warning, for some reason this pops up in iceoryx
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wno-noexcept-type>)

# ################################################
# Global non-configurable settings
#
# These settings cannot be changed
# ################################################

# PIPC_SYTEM_NAME is used for system-specific inclusions etc.
if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
  set(PIPC_SYSTEM_NAME "qnx")
else()
  set(PIPC_SYSTEM_NAME "linux")
endif()

# Always export the CMake compile commands, helpful for debugging the build and required for language servers
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ################################################
# Global configurable settings
#
# These settings can be changed
# ################################################

option(PIPC_BUILD_STANDALONE "Build pipc in a standalone configuration (will only install standalone headers and deactivate testing)" OFF)
option(PIPC_BUILD_DAEMON "Enable building of pipc daemon" ON)
option(PIPC_ENABLE_CONCEPTS_PLAYGROUND "Enable build of experimental code for new concepts" OFF)
option(PIPC_ENABLE_TESTING "Enable build of tests for the PIPC library" ON)
option(PIPC_ENABLE_BENCHMARKS "Enable build of benchmarks for the PIPC library" OFF)
option(PIPC_ENABLE_IOX_BENCHMARKS "Enable build of benchmarks for iceoryx" OFF)
option(PIPC_ENABLE_EXTERNAL_QUEUE_BENCHMARKS "Enable build of benchmarks for external queues" OFF)
option(PIPC_ENABLE_COVERAGE_CTC "Enable source code instrumentation for code coverage with CTC" OFF)
option(PIPC_ENABLE_VRTE_PIPELINE_BUILD "Enable tweaks to build PIPC in the VRTE pipeline" OFF)

option(PIPC_FETCH_GTEST_AUTOMATICALLY "Enable fetching of gtest directly from github" ON)
# In DevAzure pipeline, FetchContent_Populate() is not permitted (as we use the conan packages)
if(PIPC_ENABLE_VRTE_PIPELINE_BUILD)
  set(PIPC_FETCH_GTEST_AUTOMATICALLY OFF CACHE BOOL "Enable fetching of gtest directly from github" FORCE)
endif()

set(PIPC_MAX_LOG_LEVEL "PIPC_LOG_LEVEL_WARN" CACHE STRING "Maximum log level to be considered during compilation")
# In case we build with a CMake GUI, we get a nice dropdown list with the set_property command
set_property(
  CACHE PIPC_MAX_LOG_LEVEL PROPERTY STRINGS
  PIPC_LOG_LEVEL_OFF
  PIPC_LOG_LEVEL_FATAL
  PIPC_LOG_LEVEL_ERROR
  PIPC_LOG_LEVEL_WARN
  PIPC_LOG_LEVEL_INFO
  PIPC_LOG_LEVEL_DEBUG
  PIPC_LOG_LEVEL_VERBOSE
)

option(PIPC_ENABLE_SANITIZER "Enable gcc sanitier" OFF)
if(PIPC_ENABLE_SANITIZER)
  add_compile_options(-fno-omit-frame-pointer -fsanitize=address)
  add_link_options(-fno-omit-frame-pointer -fsanitize=address)
endif()

# ################################################
# Code dependent on the settings
#
# Any code dependent on settings from above
# shall be put here.
# ################################################
if(PIPC_ENABLE_TESTING)
  # Enable ctest here, otherwise it can't be run from the main build dir
  enable_testing()

  if(NOT PIPC_FETCH_GTEST_AUTOMATICALLY)
    find_package(GTest REQUIRED)
  endif()
endif()
