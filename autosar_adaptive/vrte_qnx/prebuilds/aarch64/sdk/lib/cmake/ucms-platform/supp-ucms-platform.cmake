## ============================================================================
## Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

message(STATUS)
message(STATUS "Loading 'supp-ucms-platform.cmake' file...")
message(STATUS)

###############################################################################
## Find and detect the UCMS packages
################################################################################
if(NOT DEFINED ucms-build_FOUND)
  find_package(ucms-build CONFIG REQUIRED)
endif(NOT DEFINED ucms-build_FOUND)

if(NOT DEFINED ucms-ipc_FOUND)
  find_package(ucms-ipc CONFIG REQUIRED)
endif(NOT DEFINED ucms-ipc_FOUND)

if(NOT DEFINED ucms-safe-tar_FOUND)
  find_package(ucms-safe-tar CONFIG REQUIRED)
endif(NOT DEFINED ucms-safe-tar_FOUND)

if(NOT DEFINED ucms-platform-if_FOUND)
  find_package(ucms-platform-if CONFIG REQUIRED)
endif(NOT DEFINED ucms-platform-if_FOUND)

################################################################################
## Find and detect the core-types library
################################################################################
if(NOT DEFINED core-types_FOUND)
  find_package(core-types REQUIRED)
  message(STATUS "-- core-types_FOUND              : ${core-types_FOUND}")
  message(STATUS "-- core-types_CONFIG_DIR         : ${core-types_CONFIG_DIR}")
  message(STATUS "-- core-types_INCLUDE_DIRS       : ${core-types_INCLUDE_DIRS}")
  message(STATUS "-- core-types_LIBRARY_DIRS       : ${core-types_LIBRARY_DIRS}")
  message(STATUS "-- core-types_LIBRARIES          : ${core-types_LIBRARIES}")
endif(NOT DEFINED core-types_FOUND)

################################################################################
## Find and detect the flatcfg library
################################################################################
if(NOT DEFINED  flatcfg-lib_FOUND)
  find_package(flatcfg-lib REQUIRED)
  message(STATUS "-- flatcfg_FOUND                  : ${flatcfg_FOUND}")
  message(STATUS "-- flatcfg-lib_CONFIG_DIR         : ${flatcfg-lib_CONFIG_DIR}")
  message(STATUS "-- flatcfg-lib_INCLUDE_DIRS       : ${flatcfg-lib_INCLUDE_DIRS}")
  message(STATUS "-- flatcfg-lib_LIBRARY_DIRS       : ${flatcfg-lib_LIBRARY_DIRS}")
  message(STATUS "-- flatcfg-lib_LIBRARIES          : ${flatcfg-lib_LIBRARIES}")
endif(NOT DEFINED flatcfg-lib_FOUND)

################################################################################
## log-framework-if library detection and interface export
################################################################################
if(NOT DEFINED log-framework-if_FOUND)
  find_package(log-framework-if CONFIG REQUIRED)
  message(STATUS "LOG_FRAMEWORK_IF_FOUND found!")
  message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS   : ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
  message(STATUS "LOG_FRAMEWORK_IF_LIBRARY_DIRS   : ${LOG_FRAMEWORK_IF_LIBRARY_DIRS}")
  message(STATUS "LOG_FRAMEWORK_IF_LIBRARIES      : ${LOG_FRAMEWORK_IF_LIBRARIES}")
endif(NOT DEFINED log-framework-if_FOUND)

################################################################################
## vrte_crc_lib library detection and interface export
################################################################################
if(NOT DEFINED VRTE_CRC_LIB_FOUND)
  find_package(vrte_crc_lib CONFIG REQUIRED)
  message(STATUS "VRTE_CRC_LIB found!")
  message(STATUS "VRTE_CRC_LIB_VERSION       : ${VRTE_CRC_LIB_VERSION}")
  message(STATUS "VRTE_CRC_LIB_LIBRARIES     : ${VRTE_CRC_LIB_LIBRARIES}")
  message(STATUS "VRTE_CRC_LIB_INCLUDE_DIRS  : ${VRTE_CRC_LIB_INCLUDE_DIRS}")
  message(STATUS "VRTE_CRC_LIB_LIBRARY_DIRS  : ${VRTE_CRC_LIB_LIBRARY_DIRS}")
endif(NOT DEFINED VRTE_CRC_LIB_FOUND)

################################################################################
## exm-aap-execution-manager library detection and interface export
################################################################################
if(NOT DEFINED exm-executionclient-lib_FOUND)
  find_package(exm-executionclient-lib REQUIRED)
  message(STATUS "EXM_EXECUTIONCLIENT_LIB found!")
  message(STATUS "EXM_EXECUTIONCLIENT_LIB_VERSION       : ${EXM_EXECUTIONCLIENT_LIB_VERSION}")
  message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARIES     : ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}")
  message(STATUS "EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS  : ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}")
  message(STATUS "EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS  : ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS}")
endif(NOT DEFINED exm-executionclient-lib_FOUND)

################################################################################
## Find and detect the COM framework
################################################################################
if(NOT DEFINED com-communication-manager_FOUND)
  find_package(com-communication-manager CONFIG REQUIRED)
  message(STATUS "com-communication-manager_FOUND           : ${com-communication-manager_FOUND}")
  message(STATUS "com-communication-manager_INCLUDE_DIRS    : ${com-communication-manager_INCLUDE_DIRS}")
  message(STATUS "COM_COMMUNICATION_MANAGER_TEMPLATES_DIR   : ${com-communication-manager_TEMPLATES_DIR}")
endif()

################################################################################
## STM arxml variables
################################################################################
if(NOT DEFINED stm-project-if_FOUND)
  find_package(stm-project-if CONFIG REQUIRED)
  message(STATUS "${STM_AAP_STATE_MANAGER_IF_DATA_TYPES_ARXML}")
  message(STATUS "${STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_DEFAULT_FG_ARXML}")
  message(STATUS "${STM_AAP_STATE_MANAGER_IF_TRIGGERINOUT_MACHINE_STATE_ARXML}")
  message(STATUS "${STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_DATA_TYPE_ARXML}")
  message(STATUS "${STM_AAP_STATE_MANAGER_IF_UPDATE_REQUEST_ARXML}")
  message(STATUS "${STM_AAP_STATE_MANAGER_IPC_DEPLOYMENT}")
endif(NOT DEFINED stm-project-if_FOUND)

################################################################################
## search for crypto package
################################################################################
find_package(crypto REQUIRED CONFIG)

################################################################################
## calculate the offset to the source relative path
################################################################################
string(LENGTH ${PROJECT_SOURCE_DIR} UCMS_SRCSTRP_LEN)
math(EXPR UCMS_SRCSTRP_LEN "${UCMS_SRCSTRP_LEN}+1")

################################################################################
## Privite for UCMS src/ interface library
################################################################################
if(NOT TARGET UCMS::ucms-platform-private-supp)
  add_library(UCMS::ucms-platform-private-supp INTERFACE IMPORTED GLOBAL)

  # target_link_libraries(UCMS::ucms-platform-private-supp
  # )

  # target_compile_options(UCMS::ucms-platform-private-supp
  # )

  target_compile_definitions(UCMS::ucms-platform-private-supp
    INTERFACE $<$<BOOL:${UCMS_HAVE_PROGNAME}>:UCMS_HAVE_PROGNAME=1>
    INTERFACE $<$<BOOL:${UCMS_HAVE_POSIX_GETDENTS}>:UCMS_HAVE_POSIX_GETDENTS=1>
    INTERFACE $<$<BOOL:${UCMS_TLSF_ALLOCATOR}>:UCMS_TLSF_ALLOCATOR=1>
    INTERFACE $<$<BOOL:${UCMS_TLSF_NEWDELETE}>:UCMS_TLSF_NEWDELETE=1>
    INTERFACE $<$<BOOL:${UCMS_PMR_CONTAINERS}>:UCMS_PMR_CONTAINERS=1>
    INTERFACE $<$<BOOL:${UCMS_MEMCHECK_RCHECK}>:UCMS_MEMCHECK_RCHECK=1>
    INTERFACE $<$<BOOL:${UCMS_THREAD_EXM}>:UCMS_THREAD_EXM=1>
    INTERFACE $<$<BOOL:${UCMS_THREAD_POSIX}>:UCMS_THREAD_POSIX=1>
    INTERFACE $<$<BOOL:${UCMS_INSTRUMENT_FUNCTIONS_FD}>:UCMS_INSTRUMENT_FUNCTIONS_FD=1>
  )

  # target_include_directories(UCMS::ucms-platform-private-supp
  # )

endif(NOT TARGET UCMS::ucms-platform-private-supp)


################################################################################
## Common interface library for UCMS modules libraries
################################################################################
if(NOT TARGET UCMS::ucms-platform-common-supp)
  add_library(UCMS::ucms-platform-common-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-common-supp
    INTERFACE $<$<PLATFORM_ID:QNX>:slog2>
  )

  # target_compile_options(UCMS::ucms-platform-common-supp
  # )

  target_compile_definitions(UCMS::ucms-platform-common-supp
    INTERFACE UCMS_SRCSTRP_LEN=${UCMS_SRCSTRP_LEN}
    INTERFACE $<$<BOOL:${UCMS_INSTRUMENT_FUNCTIONS_FD}>:UCMS_INSTRUMENT_FUNCTIONS_FD=1>
  )

  # target_include_directories(UCMS::ucms-platform-common-supp
  # )

endif(NOT TARGET UCMS::ucms-platform-common-supp)

################################################################################
## An interface library for the ucms-platform-lib
################################################################################
if(NOT TARGET UCMS::ucms-platform-lib-supp)
  add_library(UCMS::ucms-platform-lib-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-lib-supp
    INTERFACE UCMS::ucms-platform-common-supp
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${flatcfg-lib_LIBRARIES}
  )

  # target_compile_options(UCMS::ucms-platform-lib-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-lib-supp
  # )

  target_include_directories(UCMS::ucms-platform-lib-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
    INTERFACE ${flatcfg-lib_INCLUDE_DIRS}
  )

  # target_include_directories(UCMS::ucms-platform-lib-supp SYSTEM
  # )
endif(NOT TARGET UCMS::ucms-platform-lib-supp)

################################################################################
## An interface library for the ucms-platform-gen
################################################################################
if(NOT TARGET UCMS::ucms-platform-gen-supp)
  add_library(UCMS::ucms-platform-gen-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-gen-supp
    INTERFACE UCMS::ucms-platform-common-supp
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${flatcfg-lib_LIBRARIES}
    INTERFACE ${com-communication-manager_LIBRARIES}
  )

  # target_compile_options(UCMS::ucms-platform-gen-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-gen-supp
  # )

  target_include_directories(UCMS::ucms-platform-gen-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
    INTERFACE ${flatcfg-lib_INCLUDE_DIRS}
    INTERFACE ${com-communication-manager_INCLUDE_DIRS}
  )

  # target_include_directories(UCMS::ucms-platform-gen-supp SYSTEM
  # )
endif(NOT TARGET UCMS::ucms-platform-gen-supp)

################################################################################
## An interface library for the ucms-platform-app
################################################################################
if(NOT TARGET UCMS::ucms-platform-app-supp)
  add_library(UCMS::ucms-platform-app-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-app-supp
    INTERFACE UCMS::ucms-platform-common-supp
  )

  # target_compile_options(UCMS::ucms-platform-app-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-app-supp
  # )

  # target_include_directories(UCMS::ucms-platform-app-supp
  # )

  # target_include_directories(UCMS::ucms-platform-app-supp SYSTEM
  # )
endif(NOT TARGET UCMS::ucms-platform-app-supp)

################################################################################
## An interface library for the ucms-platform-rte
################################################################################
if(NOT TARGET UCMS::ucms-platform-rte-supp)
  add_library(UCMS::ucms-platform-rte-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-rte-supp
    INTERFACE UCM::ucms-safe-tar
    INTERFACE UCMS::ucms-ipc
    INTERFACE UCMS::ucms-platform-common-supp
    INTERFACE ${CRYPTO_LIBRARIES}
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${flatcfg-lib_LIBRARIES}
    INTERFACE ${LOG_FRAMEWORK_IF_LIBRARIES}
    INTERFACE ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    INTERFACE ${com-communication-manager_LIBRARIES}
    INTERFACE ${VRTE_CRC_LIB_LIBRARIES}
  )

  # target_compile_options(UCMS::ucms-platform-rte-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-rte-supp
  # )

  target_include_directories(UCMS::ucms-platform-rte-supp SYSTEM
    INTERFACE ${core-types_INCLUDE_DIRS}
    INTERFACE ${flatcfg-lib_INCLUDE_DIRS}
    INTERFACE ${com-communication-manager_INCLUDE_DIRS}
    INTERFACE ${VRTE_CRC_LIB_INCLUDE_DIRS}
  )
endif(NOT TARGET UCMS::ucms-platform-rte-supp)

################################################################################
## An interface library for the ucms-platform-ara
################################################################################
if(NOT TARGET UCMS::ucms-platform-ara-supp)
  add_library(UCMS::ucms-platform-ara-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-ara-supp
    INTERFACE UCMS::ucms-platform-common-supp
    INTERFACE ${CRYPTO_LIBRARIES}
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${flatcfg-lib_LIBRARIES}
    INTERFACE ${LOG_FRAMEWORK_IF_LIBRARIES}
    INTERFACE ${com-communication-manager_LIBRARIES}
  )

  # target_compile_options(UCMS::ucms-platform-ara-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-ara-supp
  # )

  target_include_directories(UCMS::ucms-platform-ara-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
    INTERFACE ${flatcfg-lib_INCLUDE_DIRS}
    INTERFACE ${com-communication-manager_INCLUDE_DIRS}
  )

endif(NOT TARGET UCMS::ucms-platform-ara-supp)

################################################################################
## An interface library for the ucms-platform-exe
################################################################################
if(NOT TARGET UCMS::ucms-platform-exe-supp)
  add_library(UCMS::ucms-platform-exe-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-exe-supp
    INTERFACE UCMS::ucms-platform-common-supp
  )

  # target_compile_options(UCMS::ucms-platform-exe-supp
  # )

  # target_compile_definitions(UCMS::ucms-platform-exe-supp
  # )

  # target_include_directories(UCMS::ucms-platform-exe-supp
  # )

  # target_include_directories(UCMS::ucms-platform-exe-supp SYSTEM
  # )
endif(NOT TARGET UCMS::ucms-platform-exe-supp)

################################################################################
## An interface library for UT scripts
################################################################################
if(NOT TARGET UCMS::ucms-platform-ut-supp)
  add_library(UCMS::ucms-platform-ut-supp INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ucms-platform-ut-supp
    INTERFACE UCMS::ucms-platform-common-supp
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${flatcfg-lib_LIBRARIES}
  )

  target_include_directories(UCMS::ucms-platform-ut-supp
    INTERFACE ${core-types_INCLUDE_DIRS}
    INTERFACE ${flatcfg-lib_INCLUDE_DIRS}
  )

endif(NOT TARGET UCMS::ucms-platform-ut-supp)

message(STATUS)
message(STATUS "Loading 'supp-ucms-platform.cmake' file...: Done.")
message(STATUS)
