## ============================================================================
## Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

message(STATUS)
message(STATUS "Loading 'supp-ucms-ipc.cmake' file...")
message(STATUS)

################################################################################
## Find and detect the UCMS packages
################################################################################
if(NOT DEFINED ucms-build_FOUND)
  find_package(ucms-build CONFIG REQUIRED)
  message(STATUS "-- ucms-build_FOUND              : ${ucms-build_FOUND}")
endif(NOT DEFINED ucms-build_FOUND)

if(NOT DEFINED ucms-platform-if_FOUND)
  find_package(ucms-platform-if CONFIG REQUIRED)
endif(NOT DEFINED ucms-platform-if_FOUND)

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
## Find and detect the pipc_sa library
################################################################################
if(NOT DEFINED pipc_sa_FOUND)
  find_package(pipc_sa CONFIG REQUIRED)
  message(STATUS "-- pipc_sa_FOUND              : ${pipc_sa_FOUND}")
endif(NOT DEFINED pipc_sa_FOUND)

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
## CMake interface library for compiling/linking agains the IPC libraries
## @NOTE This one will go away once the interface libraries in ucms-build
## @NOTE are properly adjusted
################################################################################
if(NOT TARGET UCMS::ucms-ipc_ccflags)
  add_library(UCMS::ucms-ipc_ccflags INTERFACE IMPORTED GLOBAL)

  target_compile_options(UCMS::ucms-ipc_ccflags
    INTERFACE $<$<COMPILE_LANGUAGE:C>:-std=c11>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-std=c++14>
  )

  target_link_options(UCMS::ucms-ipc_ccflags
    INTERFACE  $<$<PLATFORM_ID:QNX>:-lang-c++>
  )

  target_compile_definitions(UCMS::ucms-ipc_ccflags
    INTERFACE _XOPEN_SOURCE=700
    INTERFACE _POSIX_C_SOURCE=200809L
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:_GLIBCXX_USE_C99=1>

    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_QNX>
    INTERFACE $<$<PLATFORM_ID:QNX>:_QNX_SOURCE>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_XOPEN_EX>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_UNIX_MISC>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_POSIX1_199009>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_POSIX1_200112>
  )

  target_link_libraries(UCMS::ucms-ipc_ccflags
    INTERFACE Threads::Threads
    INTERFACE $<$<PLATFORM_ID:Linux>:rt>
  )
endif(NOT TARGET UCMS::ucms-ipc_ccflags)

if(NOT TARGET UCMS::ucms-ipc-supp)
  add_library(UCMS::ucms-ipc-supp INTERFACE IMPORTED GLOBAL)


  target_link_libraries(UCMS::ucms-ipc-supp
    INTERFACE UCMS::ucms-ipc_ccflags
    INTERFACE ${flatcfg-lib_LIBRARIES}
    INTERFACE pipc_sa::pipc_sa
    INTERFACE ${core-types_LIBRARIES}
    INTERFACE ${ucms-platform-if_INCLUDE_DIRS}
  )

endif(NOT TARGET UCMS::ucms-ipc-supp)

message(STATUS)
message(STATUS "Loading 'supp-ucms-ipc.cmake' file...: Done.")
message(STATUS)
