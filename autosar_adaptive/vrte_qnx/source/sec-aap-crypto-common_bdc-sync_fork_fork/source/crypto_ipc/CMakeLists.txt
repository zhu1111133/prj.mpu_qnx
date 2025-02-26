# @copyright 2021 DENSO CORPORATION. All rights reserved.

# -------------------------------------------------------------------------------

set(LIB_NAME_CLIENT crypto_client_ipc)

add_library(${LIB_NAME_CLIENT} OBJECT
  src/ConnectionFactory.cpp
)

target_compile_options(${LIB_NAME_CLIENT} PRIVATE "-Werror")

target_include_directories(${LIB_NAME_CLIENT}
  PRIVATE
  inc/
)

target_link_libraries(
  ${LIB_NAME_CLIENT}
  PUBLIC
  ${log-framework-if_LIBRARIES}
  ${core-types_LIBRARIES}
)

# -------------------------------------------------------------------------------

set(LIB_NAME_SERVER crypto_server_ipc)

add_library(${LIB_NAME_SERVER} STATIC
  src/ListenerFactory.cpp
)

target_compile_options(${LIB_NAME_SERVER} PRIVATE "-Werror")

target_include_directories(${LIB_NAME_SERVER} PRIVATE inc/)

target_link_libraries(
  ${LIB_NAME_SERVER}
  PUBLIC
  ${log-framework-if_LIBRARIES}
  ${core-types_LIBRARIES}
)

# ---------------------------------------------------------------------------------
# flavor specific settings

add_subdirectory(src/uds_shm)
if(USE_ARACOM_SERVER OR USE_ARACOM)
  if (USE_ARACOM_SERVER)
    add_definitions(-DUSE_ARACOM_SERVER)
  endif()
  if(USE_ARACOM)
    add_definitions(-DUSE_ARACOM)
  endif()
  add_subdirectory(src/ara_com)
endif()

# ----------------------------------------------------------------------------------

# this just adds the target to the export set
install(
  TARGETS ${LIB_NAME_CLIENT}
  EXPORT ${targets_export_name}
  ARCHIVE DESTINATION lib
)
