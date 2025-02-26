#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

list(APPEND UT_DAEMON_SUBDIRS
  KeySlotManager_UT
  KeyStorageProviderFactory_UT
  RuntimeKeyContainer_UT
  KeyStorageProvider_UT
  FileSystemKeyStoreManager_UT
  HeapRuntimeObject_UT
  DeploymentManager_UT
  DeploymentConfigFileManager_UT
  HardwareKeyStoreManager_UT
  HardwareRuntimeObject_UT
  HardwareEphemeralObjectManager_UT
  HardwareEphemeralObject_UT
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
