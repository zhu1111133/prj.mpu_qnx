list(APPEND UT_CERTIFICATE_SUBDIRS
CertificateContainer_UT
RamCertContainer_UT
CertSlotManager_UT
CertificateContainerFactory_UT
CertificateIOIHandleIdUtils_UT
WolfsslCertLib_UT
CertConfigFactory_UT
EcuCfgCertManagerConfig_UT
EcuCfgCertManagerConfigTable_UT
)

set(UT_DAEMON_BINS "")

foreach(UT_SUBDIR IN LISTS UT_CERTIFICATE_SUBDIRS)
  add_subdirectory(${UT_SUBDIR})
  set(BINARY "${UT_SUBDIR}")
  list(APPEND UT_DAEMON_BINS ${BINARY})
endforeach()

if(${DO_COVERAGE} MATCHES "True")
  codecoverage("${UT_DAEMON_BINS}")
endif()
