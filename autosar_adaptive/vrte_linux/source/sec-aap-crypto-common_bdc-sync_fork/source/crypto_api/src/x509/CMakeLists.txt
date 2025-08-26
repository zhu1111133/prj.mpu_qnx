set(lib_name "api_x509")

message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")
message(STATUS "Configure ${lib_name} in ${CMAKE_BUILD_TYPE}")

add_library(${lib_name} OBJECT
  CertificateCreator.cpp
  CertificateImpl.cpp
  CertificateHandler.cpp
  X509DNImpl.cpp
  X509ProviderImpl.cpp
  X509ProviderHandler.cpp
  X509PublicKeyInfoImpl.cpp
)

target_compile_options(${lib_name} PRIVATE "-Werror")

target_include_directories(
  ${lib_name}
  INTERFACE
  $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
  inc/
  # For IpcConnectionHelper.hpp
  ../
)

target_link_libraries(${lib_name}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
  crypto_client_ipc
)

install(
  TARGETS ${lib_name}
  EXPORT ${targets_export_name}
)
