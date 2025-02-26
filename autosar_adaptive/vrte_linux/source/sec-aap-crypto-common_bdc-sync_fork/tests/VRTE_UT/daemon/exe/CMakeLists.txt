
add_subdirectory(FlagParser_UT)
add_subdirectory(IpcConnectionHandler_UT)
add_subdirectory(ServiceEntrypoint_UT)

if(${UCE_UCM})
  add_subdirectory(UcmTriggerReceiver_UT)
  set(UCM_UT "DaemonExeUcmTriggerReceiver_UT")
endif()

if(${DO_COVERAGE} MATCHES "True")
  set(BINS
    ${UCM_UT}
    DaemonExeFlagParser_UT
    DaemonExeIpcConnectionHandler_UT
    DaemonExeServiceEntrypoint_UT
  )
  codecoverage("${BINS}")
endif()
