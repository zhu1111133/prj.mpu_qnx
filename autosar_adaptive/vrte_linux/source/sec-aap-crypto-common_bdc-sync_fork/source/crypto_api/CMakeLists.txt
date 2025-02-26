cmake_minimum_required(VERSION 3.13)

project(crypto_api LANGUAGES CXX)

set(lib_name "crypto_api")

message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")
message(STATUS "Configure ${lib_name} in ${CMAKE_BUILD_TYPE}")

# variables used for generating cmake package config files
set(CRYPTO_PACKAGE_VERSION 1.0.0)
set(cmake_package_name ${CMAKE_PROJECT_NAME} CACHE INTERNAL "")
set(targets_export_name ${cmake_package_name}Targets CACHE INTERNAL "")

file(GLOB SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/*.cpp)
file(GLOB SOURCES_LCP RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/lcp/*.cpp)
file(GLOB SOURCES_ENTRYPOINT RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/entrypoint/*.cpp)

add_library(${lib_name} SHARED ${SOURCES} ${SOURCES_LCP} ${SOURCES_ENTRYPOINT})
add_library(${cmake_package_name}::${lib_name} ALIAS ${lib_name})
# set_target_properties(${lib_name} PROPERTIES VERSION ${CRYPTO_PACKAGE_VERSION})

target_compile_options(${lib_name} PRIVATE "-Werror")

target_include_directories(
  ${lib_name}
  INTERFACE
  $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
  inc/
  ${CMAKE_CURRENT_SOURCE_DIR}/src
  )

target_link_libraries(${lib_name}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
  crypto_client_ipc
  importfmt_xaap
  api_x509
  api_keys
  )

if (USE_LOCAL_PROVIDER)
  target_link_libraries(
    ${lib_name}
    PUBLIC
    crypto_service_untrusted
    )
endif()

include(GNUInstallDirs)
include(${CMAKE_SOURCE_DIR}/cmake/generatePackageConfig.cmake)

install(
  TARGETS ${lib_name}
  EXPORT ${targets_export_name}
  DESTINATION lib
  )

install(
  DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/inc/ara
  DESTINATION include
  FILES_MATCHING
  PATTERN "*.h"
)

# generate algid code
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/algid-code-gen
  -i ${CMAKE_CURRENT_SOURCE_DIR}/config/AlgorithmIDs.json
  -o ${CMAKE_CURRENT_SOURCE_DIR}
  -t ${CMAKE_SOURCE_DIR}/tools/algid-code-gen/templates
  RESULTS_VARIABLE ALGID_GEN_RESULT
  )
if (ALGID_GEN_RESULT EQUAL "0")
  message(STATUS "AlgID code generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate AlgID code: ${ALGID_GEN_RESULT}")
endif()

if (STRIP_BINS)
  add_custom_command(TARGET ${lib_name} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${lib_name}>)
endif()

add_subdirectory(src/x509)
add_subdirectory(src/keys)
