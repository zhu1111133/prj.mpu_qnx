list(APPEND UT_DAEMON_SUBDIRS
  FlatCfgParser_UT
  EcuCfgKeyManagerConfig_UT
  ConfigFactory_UT
)

set(UT_DAEMON_BINS "")

foreach(UT_SUBDIR IN LISTS UT_DAEMON_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
  set(BINARY "${UT_SUBDIR}")
  list(APPEND UT_DAEMON_BINS ${BINARY})
endforeach()

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("${UT_DAEMON_BINS}")
endif()

add_subdirectory(seccfg)
