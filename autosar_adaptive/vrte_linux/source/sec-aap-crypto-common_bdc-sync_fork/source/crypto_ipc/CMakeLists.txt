cmake_minimum_required(VERSION 3.13)

project(crypto_ipc)

message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")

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

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  target_link_libraries(${LIB_NAME_CLIENT} PUBLIC rt)
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
  target_compile_definitions(${LIB_NAME_CLIENT} PRIVATE QNX)
  target_link_libraries(${LIB_NAME_CLIENT} PUBLIC socket c)
endif()

# -------------------------------------------------------------------------------

set(LIB_NAME_SERVER crypto_server_ipc)

add_library(${LIB_NAME_SERVER} STATIC
  src/ListenerFactory.cpp
)

target_compile_options(${LIB_NAME_SERVER} PRIVATE "-Werror")

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  target_link_libraries(${LIB_NAME_SERVER} PUBLIC pthread rt)
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
  target_compile_definitions(${LIB_NAME_SERVER} PRIVATE QNX)
  target_link_libraries(${LIB_NAME_SERVER} PUBLIC socket c)
endif()

target_include_directories(${LIB_NAME_SERVER} PRIVATE inc/)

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
