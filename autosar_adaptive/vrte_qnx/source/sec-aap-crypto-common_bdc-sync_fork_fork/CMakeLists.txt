cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

project(crypto)

set(REPONAME "crypto")

include(${CMAKE_SOURCE_DIR}/cmake/conan-options.cmake)

# use ccache if installed
find_program(CCACHE_EXE ccache)
if (CCACHE_EXE)
  message(STATUS "Using ccache")
  set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_EXE})
  set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_EXE})
endif()

message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
message(STATUS "USE_ARACOM=${USE_ARACOM}")
message(STATUS "USE_ARACOM_SERVER=${USE_ARACOM_SERVER}")
message(STATUS "CMAKE_BUILD_TYPE=" ${CMAKE_BUILD_TYPE})
message(STATUS "CMAKE_SYSTEM_NAME=" ${CMAKE_SYSTEM_NAME})
message(STATUS "CMAKE_CXX_STANDARD=${CMAKE_CXX_STANDARD}")

if(DO_COVERAGE)
    find_package(Coverage REQUIRED)
endif()

# Enable crypto provider SDK
option(ENABLE_SDK "Build Crypt Provider SDK" ON)
message(STATUS "ENABLE_SDK=${ENABLE_SDK}")

option(USE_LOCAL_PROVIDER "Use local crypto provider in API" OFF)
message(STATUS "USE_LOCAL_PROVIDER=${USE_LOCAL_PROVIDER}")

# library side only ara::com is used , daemon ara::com & uds-shm
option(USE_ARACOM "using ara::com for ipc library" OFF)
message(STATUS "USE_ARACOM=${USE_ARACOM}")

option(STRIP_BINS "Strip binaries" ON)
message(STATUS "STRIP_BINS=${STRIP_BINS}")

# for development use only
option(VERBOSE_LOGGING "Override log level and set it to verbose" OFF)
message(STATUS "VERBOSE_LOGGING=${VERBOSE_LOGGING}")

option(ENABLE_HEAP_TESTS "Build heap tests" OFF)
message(STATUS "ENABLE_HEAP_TESTS=${ENABLE_HEAP_TESTS}")

if (VERBOSE_LOGGING)
  add_compile_definitions(VERBOSE_LOGGING)
endif()

if (USE_LOCAL_PROVIDER)
  add_compile_definitions(USE_LOCAL_PROVIDER)
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  option(USE_ASAN "Use address sanitizer" OFF)
  message(STATUS "USE_ASAN=${USE_ASAN}")

  option(USE_TSAN "Use thread sanitizer" OFF)
  message(STATUS "USE_TSAN=${USE_TSAN}")

  option(USE_VALGRIND "Use valgrind" OFF)
  message(STATUS "USE_VALGRIND=${USE_VALGRIND}")
endif()

# path resolution of SDK headers through cmake
if (ENABLE_SDK)
  configure_file(cmake/crypto-provider-sdkConfig.cmake.in
      "${CMAKE_BINARY_DIR}/crypto-provider-sdkConfig.cmake"
      @ONLY)
  configure_file(cmake/crypto-provider-sdkConfigVersion.cmake.in
      "${CMAKE_BINARY_DIR}/crypto-provider-sdkConfigVersion.cmake"
      @ONLY)

  install(
    FILES
        "${CMAKE_BINARY_DIR}/crypto-provider-sdkConfig.cmake"
        "${CMAKE_BINARY_DIR}/crypto-provider-sdkConfigVersion.cmake"
    DESTINATION "lib/cmake/crypto-provider-sdk"
    COMPONENT dev)
endif()

# Default flags
string(APPEND CMAKE_CXX_FLAGS " -fpic")

option(ENABLE_GCOV_COVERAGE "Enable gcov code coverage" OFF)
message(STATUS "ENABLE_GCOV_COVERAGE=${ENABLE_GCOV_COVERAGE}")
if (ENABLE_GCOV_COVERAGE)
  if (DO_COVERAGE)
    message(FATAL_ERROR "Cannot have CRYPTO_ENABLE_GCOV_COVERAGE and DO_COVERAGE enabled at the same time")
  else()
    include(cmake/CodeCoverage.cmake)
  endif()
endif()

if (USE_ASAN)
  message(STATUS "Using address sanitizer")
  string(APPEND CMAKE_CXX_FLAGS " -fsanitize=address,leak,undefined")
endif()

if(USE_TSAN)
  if(USE_ASAN)
    message(FATAL_ERROR "Cannot have both thread and address sanitizer active")
  else()
    message(STATUS "Using thread sanitizer")
    string(APPEND CMAKE_CXX_FLAGS " -fsanitize=thread,undefined")
  endif()
endif()

if(USE_ASAN OR USE_TSAN)
  # EXM uses -fno-rtti and sanitizers are compiled with rtti
  string(APPEND CMAKE_CXX_FLAGS " -fno-sanitize=vptr")
endif()

if((USE_ASAN OR USE_TSAN) AND USE_VALGRIND)
  message(FATAL_ERROR "Cannot have both sanitizer(s) and valgrind active")
endif()

if (USE_VALGRIND)
  find_program(VALGRIND_EXE valgrind REQUIRED)
  set(VALGRIND_CMD ${VALGRIND_EXE} --leak-check=full --track-fds=yes --track-origins=yes --error-exitcode=1 --errors-for-leak-kinds=all --show-leak-kinds=all)
endif()

find_package(core-types CONFIG REQUIRED)
find_package(wolfssl CONFIG REQUIRED)
find_package(flatcfg-lib CONFIG REQUIRED)
find_package(Flatbuffers CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)

# generate crypto provider enum
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/crypto-provider-code-gen
  -i ${CMAKE_SOURCE_DIR}/source/crypto_api/config/CryptoProviders.json
  -t ${CMAKE_SOURCE_DIR}/tools/crypto-provider-code-gen/templates
  -o ${CMAKE_BINARY_DIR}/crypto-provider-code-gen
  RESULTS_VARIABLE CP_CODE_GEN_RESULT
)
if (CP_CODE_GEN_RESULT EQUAL "0")
  message(STATUS "Crypto provider code generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate crypto provider code: ${CP_CODE_GEN_RESULT}")
endif()

# copy generated file to their correct location
file(
  COPY ${CMAKE_BINARY_DIR}/crypto-provider-code-gen/CryptoProvidersIds.hpp
  DESTINATION ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/
)
file(
  COPY ${CMAKE_BINARY_DIR}/crypto-provider-code-gen/Entrypoint.hpp
  DESTINATION ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/providers/
)

# generate fbs headers here so they can be also used in tests for secure keystore
flatbuffers_generate_headers(
  TARGET seccfg_generate_schema_header
  SCHEMAS ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs
  INCLUDE_PREFIX ${CMAKE_CURRENT_BINARY_DIR}/svc/config/seccfg
  FLAGS --cpp --scoped-enums --gen-object-api
)

####flatcfg.bin and header generation using vrteb
include(vrteb_fs_cli)

file(GLOB ARXML_FILES_FlATCFG ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/CryptoQtManifest/Manifest/*.arxml)

##generate flatcfg header and bin
vrteb_generate_flatcfg(
  FLATCFG_LIB flatcfg-gen-crypto
  OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/svc/config/flatcfg
  ARXML ${ARXML_FILES_FlATCFG}
  DSL ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl
  VERBOSE
  GENERATE_CPP TRUE
)
# make sure the target is always built
add_custom_target(flatcfg-gen-crypto_all ALL)
add_dependencies(flatcfg-gen-crypto_all flatcfg-gen-crypto)

# Set the variable where to find the DSLs for subdirectory builds
set(${REPONAME}_DSLS
  "${CMAKE_CURRENT_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl"
  CACHE INTERNAL "EcucfgDsl files for ${REPONAME}"
)
# Where to install DSL files in the conan package
set(DSL_INSTALL_DIR "studioartifacts/dsls")
# Install the DSL files to studioartifacts
install(
  FILES
  ${${REPONAME}_DSLS}
  DESTINATION "${DSL_INSTALL_DIR}"
  COMPONENT lib.dev
)

include_directories(
  ${CMAKE_SOURCE_DIR}/source
  ${CMAKE_SOURCE_DIR}/source/util
  ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc
  ${CMAKE_SOURCE_DIR}/source/crypto_api/src
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/util
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/crypto/cryp
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/crypto/common
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/crypto/x509
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/ara/crypto/keys
  ${CMAKE_SOURCE_DIR}/source/importfmt
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/
)

add_subdirectory(source)

if (ENABLE_TESTS)
  enable_testing()

  add_subdirectory(arxml/generic_log_cfg)
  add_subdirectory(tests)
endif()
