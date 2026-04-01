add_library(powerctl SHARED
  hb_powerctl.c
  )

target_compile_definitions(powerctl PRIVATE)

set (header_version "0x0")
execute_process(COMMAND bash -c "git rev-parse --short=8 HEAD 2>/dev/null || echo 0"
  OUTPUT_VARIABLE header_version
  )
string(STRIP header_version header_version)
message(STATUS "header version: ${header_version}")

target_compile_definitions(powerctl PUBLIC
  -DPOWERCTL_HEADER_SHA1=0x${header_version}
  )
include_directories(
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )
target_include_directories(powerctl
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )

file(GLOB_RECURSE POWERCTL_LIB_HEADERS
  ${CMAKE_CURRENT_SOURCE_DIR}/../../include false
  "${CMAKE_CURRENT_SOURCE_DIR}/../../include/*.h")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(powerctl
  PROPERTIES VERSION ${POWERCTL_VERSION_STRING}
  SOVERSION ${POWERCTL_VERSION_MAJOR}
  PUBLIC_HEADER "${POWERCTL_LIB_HEADERS}")

install(
  TARGETS
    powerctl
  RUNTIME
    COMPONENT Runtime
  LIBRARY
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/lib
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/include
  )

install(
  TARGETS
    powerctl
  RUNTIME
    COMPONENT Runtime
  LIBRARY
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/lib
  PUBLIC_HEADER
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/include
  )
