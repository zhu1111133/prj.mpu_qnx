# @copyright 2022 DENSO CORPORATION. All rights reserved.

set(LIB_NAME "crypto_daemon_lib")

# include all daemon sources for build
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# add the generated files
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/certificates/CertificateContainerGetCertLib.cpp.in
  CertificateContainerGetCertLib.cpp
)
list(APPEND SOURCES CertificateContainerGetCertLib.cpp)

# exclude the certificate libraries as per configuration
# TODO: Need a better exclusion logic when more libraries need to be supported
if (${CERTLIB} STREQUAL "wolfssl")
  list(FILTER SOURCES EXCLUDE REGEX ".*/certlib/openssl/.*")
elseif(${CERTLIB} STREQUAL "openssl")
  list(FILTER SOURCES EXCLUDE REGEX ".*/certlib/wolfssl/.*")
endif()

add_library(${LIB_NAME} OBJECT ${SOURCES})

target_compile_options(${LIB_NAME} PRIVATE "-Werror")

target_link_libraries(${LIB_NAME}
  PUBLIC
  ${wolfssl_LIBRARIES}
  ${core-types_LIBRARIES}
  ${log-framework-if_LIBRARIES}
  PRIVATE
  seccfg_generate_schema_header
  flatcfg-gen-crypto
  ${flatcfg-lib_LIBRARIES}
)

target_include_directories(${LIB_NAME}
  PUBLIC
  $<BUILD_INTERFACE:${wolfssl_INCLUDE_DIRS}>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/handlers>
  PRIVATE
  ${flatcfg-lib_INCLUDE_DIRS}
)

# needed by wolfssl
if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  target_link_libraries(${LIB_NAME} PUBLIC rt)
  target_link_libraries(${LIB_NAME} PUBLIC dl)
endif()
if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
  target_link_libraries(${LIB_NAME} PUBLIC socket)
endif()

if (USE_LOCAL_PROVIDER)
  # this just adds the target to the export set
  install(
    TARGETS ${LIB_NAME}
    EXPORT ${targets_export_name}
    ARCHIVE DESTINATION lib
  )
  install(
    TARGETS seccfg_generate_schema_header
    EXPORT ${targets_export_name}
    ARCHIVE DESTINATION lib
  )
  install(
    TARGETS crypto_providers_specifiers_schema_header
    EXPORT ${targets_export_name}
    ARCHIVE DESTINATION lib
  )
endif()
