cmake_minimum_required(VERSION 3.14)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
  pwr_test_client
  pwr_test_client.c
)

add_executable(
  hb_powerctl
  hb_powerctl_test.c
)

target_include_directories(pwr_test_client
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )
target_link_libraries(pwr_test_client
  powerctl
  )

target_include_directories(hb_powerctl
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )
target_link_libraries(hb_powerctl
  powerctl
  )

install(
  TARGETS
    pwr_test_client
    hb_powerctl
  RUNTIME
    COMPONENT Runtime
  LIBRARY
    COMPONENT Runtime
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/include
  )
