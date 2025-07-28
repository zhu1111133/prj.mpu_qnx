add_subdirectory(datastore_UT)

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("DaemonDatastore_UT")
endif()
