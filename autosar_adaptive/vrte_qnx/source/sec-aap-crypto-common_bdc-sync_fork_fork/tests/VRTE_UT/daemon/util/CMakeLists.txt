add_subdirectory(InputStream_UT)
add_subdirectory(OutputStream_UT)
add_subdirectory(Util_UT)

if(${DO_COVERAGE} MATCHES "True")
  set(BINS
    DaemonUtil_UT
    InputStream_UT
    OutputStream_UT
  )
  codecoverage("${BINS}")
endif()
