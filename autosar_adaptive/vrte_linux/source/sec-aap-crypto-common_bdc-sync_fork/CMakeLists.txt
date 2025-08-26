cmake_minimum_required(VERSION 3.13)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

project(crypto)

set(CMAKE_CXX_STANDARD 14)
set(REPONAME "crypto")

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

option(IGNORE_EXT_CFLAGS "Ignore external CFLAGS/CXXFLAGS" OFF)
message(STATUS "IGNORE_EXT_CFLAGS=${IGNORE_EXT_CFLAGS}")
if (IGNORE_EXT_CFLAGS)
  set(CMAKE_C_FLAGS "")
  set(CMAKE_CXX_FLAGS "")
endif()

option(ENABLE_API "Build crypto api code(i.e. source code)" ON)
message(STATUS "ENABLE_API=${ENABLE_API}")
option(ENABLE_DAEMON "Build crypto api code(i.e. source code)" ON)
message(STATUS "ENABLE_DAEMON=${ENABLE_DAEMON}")

option(ENABLE_TESTS "Build crypto tests" ON)
message(STATUS "ENABLE_TESTS=${ENABLE_TESTS}")

option(ENABLE_UT "Build unit tests" ON)
message(STATUS "ENABLE_UT=${ENABLE_UT}")

 # Enable component tests
option(ENABLE_SCT "Build component tests" ON)
message(STATUS "ENABLE_SCT=${ENABLE_SCT}")

option(ENABLE_QT "Build qualification tests" ON)
message(STATUS "ENABLE_QT=${ENABLE_QT}")

option(DO_COVERAGE "Enable coverage" OFF)
message(STATUS "DO_COVERAGE=${DO_COVERAGE}")

option(USE_LOCAL_PROVIDER "Use local crypto provider in API" OFF)
message(STATUS "USE_LOCAL_PROVIDER=${USE_LOCAL_PROVIDER}")

# library side only ara::com is used , daemon ara::com & uds-shm
option(USE_ARACOM "using ara::com for ipc library" OFF)
message(STATUS "USE_ARACOM=${USE_ARACOM}")

option(STRIP_BINS "Strip binaries" ON)
message(STATUS "STRIP_BINS=${STRIP_BINS}")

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

if(${CMAKE_BUILD_TYPE} MATCHES "Release")
  add_compile_definitions(RELEASE_PRINT)
endif()

# Default flags
string(APPEND CMAKE_CXX_FLAGS " -Wall -Wextra -fno-omit-frame-pointer -fpic")

# warnings to ignore
string(APPEND CMAKE_CXX_FLAGS " -Wno-unused-parameter")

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

find_package(core-types REQUIRED)
if(core-types_FOUND)
  message(STATUS "core-types was found")
else()
  message(FATAL_ERROR "core-types was not found!")
endif()

find_package(wolfssl REQUIRED)
if(wolfssl_FOUND)
  message(STATUS "wolfssl was found")
else()
  message(FATAL_ERROR "wolfssl was not found!")
endif()

find_package(flatcfg-lib REQUIRED)
if(flatcfg-lib_FOUND)
  message(STATUS "flatcfg-lib was found")
else()
  message(FATAL_ERROR "flatcfg-lib was not found!")
endif()

find_package(Flatbuffers CONFIG REQUIRED)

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
set(ARXML_FILES_FlATCFG
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/CryptoQTApp_CryptoMappings.arxml
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/CryptoQTApp_Design.arxml
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/CryptoQTApp_ExecutionManifest.arxml
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/prp_type1_MachineManifest.arxml
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/prpClass1_SWCluster.arxml
                ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/CryptoQtManifest/Manifest/ucm_aap_pkgmanager_ApplicationDesign.arxml
)
set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/svc/config/flatcfg/crypto_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/svc/config/flatcfg/prp_class1_swcl/crypto__prp_class1_SWCL_flatcfg.json")

include(vrteb_fs_cli)

set(flatcfg-crypto-build flatcfg-gen-crypto)
##generate flatcfg header and bin
vrteb_generate_ecucfg(
   OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/svc/config/flatcfg
   ECUCFG_LIB ${flatcfg-crypto-build}
   ARXML ${ARXML_FILES_FlATCFG}
   DSL "${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl"
   HEADER_SCHEMA ${fbs_bin}
   BINARY_SCHEMA ${fbs_bin}
   BINARY_JSON_DATA ${json_bin}
   ECUCFG_COMMAND "flatbuffers"
   VERBOSE
)

add_library(
    flatcfg_generate_schema_header STATIC
    ${CMAKE_CURRENT_BINARY_DIR}/svc/config/flatcfg/flatc/crypto_flatcfg_generated.h
)
target_link_libraries(flatcfg_generate_schema_header ${flatcfg-crypto-build})
set_target_properties(flatcfg_generate_schema_header PROPERTIES LINKER_LANGUAGE CXX)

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
)

add_subdirectory(source)

if (ENABLE_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()
