# @copyright 2023 DENSO CORPORATION. All rights reserved.

set(ut_ipc_udsshm_mock_INCLUDES
  ${MOCKS_DIR}
  mocks/
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux
)
compile_object(ut_ipc_udsshm_mockpolleventlist
  mocks/MockPollEventList.cpp
  "${ut_ipc_udsshm_mock_INCLUDES}"
)

add_subdirectory(Connection_UT)

if (ENABLE_DAEMON_UT)
  add_subdirectory(AcceptHandler_UT)
  add_subdirectory(Listener_UT)
  add_subdirectory(PollEventList_UT)
endif()
