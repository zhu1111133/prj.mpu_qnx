message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")
message(STATUS "Configure ${LIB_NAME_KEYS} in ${CMAKE_BUILD_TYPE}")

set(LIB_NAME_KEYS "api_keys")

add_library(${LIB_NAME_KEYS} OBJECT
KeySlotHandler.cpp
KeySlotImpl.cpp
KeyStorageProviderHandler.cpp
KeyStorageProviderImpl.cpp
)

target_compile_options(${LIB_NAME_KEYS} PRIVATE "-Werror")

target_include_directories(
  ${LIB_NAME_KEYS}
  INTERFACE
  $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
  ${CMAKE_SOURCE_DIR}/source/crypto_api/src

)

target_link_libraries(${LIB_NAME_KEYS}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
  crypto_client_ipc
)

install(
  TARGETS ${LIB_NAME_KEYS}
  EXPORT ${targets_export_name}
)