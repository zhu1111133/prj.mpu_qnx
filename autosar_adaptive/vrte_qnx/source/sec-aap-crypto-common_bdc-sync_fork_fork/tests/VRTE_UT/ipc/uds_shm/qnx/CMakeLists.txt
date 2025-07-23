# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_subdirectory(Connection_UT)

if (ENABLE_DAEMON_UT)
  add_subdirectory(AcceptHandler_UT)
  add_subdirectory(Listener_UT)
endif()
