add_library(powerctl SHARED
  hb_powerctl.c
  hb_pwr_cblib.c
  )

target_compile_definitions(powerctl PRIVATE PWR_LOG_IDENT="hb_pwr_lib")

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

target_link_libraries(powerctl
  pthread
  )

file(GLOB_RECURSE POWERCTL_LIB_HEADERS
  ${CMAKE_CURRENT_SOURCE_DIR}/../../include false
  "${CMAKE_CURRENT_SOURCE_DIR}/../../include/*.h")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(powerctl
  PROPERTIES VERSION ${POWERCTL_VERSION_STRING}
  SOVERSION ${POWERCTL_VERSION_MAJOR}
  PUBLIC_HEADER "${POWERCTL_LIB_HEADERS}")



# find_package(cJSON CONFIG REQUIRED)
# Your project's source files
add_executable(pwrctl_cb hb_pwr_cb.c log.c utils.c)
target_compile_definitions(pwrctl_cb PRIVATE PWR_LOG_IDENT="hb_pwr_cb")
target_link_libraries(pwrctl_cb PUBLIC)

add_executable(hb_pms hb_pwr_service.c log.c)
target_link_libraries(hb_pms
  pthread
  )

install(
  TARGETS
    powerctl hb_pms
  RUNTIME
    COMPONENT Runtime
  LIBRARY
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/lib
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/include
  )

install(
  TARGETS
    powerctl hb_pms
  RUNTIME
    COMPONENT Runtime
  LIBRARY
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/lib
  PUBLIC_HEADER
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/include
  )

install(
  TARGETS
    pwrctl_cb
  RUNTIME
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/lib/systemd/system-sleep/
)

install(FILES hobot_pms.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/system)
