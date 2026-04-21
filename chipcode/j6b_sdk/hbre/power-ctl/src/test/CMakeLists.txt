cmake_minimum_required(VERSION 3.14)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
  hb_powerctl
  hb_powerctl_test.c
)

target_include_directories(hb_powerctl
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )
target_link_libraries(hb_powerctl
  powerctl
  )

install(
  TARGETS
    hb_powerctl
  RUNTIME
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/bin
  LIBRARY
    COMPONENT Runtime
  PUBLIC_HEADER
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/include
  )
