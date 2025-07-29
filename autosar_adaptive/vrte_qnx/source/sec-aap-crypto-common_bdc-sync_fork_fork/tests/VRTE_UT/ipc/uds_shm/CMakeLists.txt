# @copyright 2022 DENSO CORPORATION. All rights reserved.

set(MOCKS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/mocks)

add_subdirectory(Shm_UT)
add_subdirectory(ConnectionId_UT)

if(${CMAKE_SYSTEM_NAME} MATCHES "QNX")
  add_subdirectory(qnx)
else()
  add_subdirectory(linux)
endif()
