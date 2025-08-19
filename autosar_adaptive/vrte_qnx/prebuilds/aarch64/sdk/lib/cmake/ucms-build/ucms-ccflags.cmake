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

################################################################################
## UCMS CMake interface libraries for various build scenarii: Start
################################################################################
message(STATUS)
message(STATUS "Loading 'ucms-ccflags.cmake' file...")
message(STATUS)

################################################################################
## Clear externally pushed C/CXX flags
################################################################################
unset(CMAKE_C_FLAGS CACHE)
unset(CMAKE_C_FLAGS CACHE)
unset(CMAKE_C_FLAGS_DEBUG CACHE)
unset(CMAKE_C_FLAGS_RELEASE CACHE)
unset(CMAKE_C_FLAGS_MINSIZEREL CACHE)
unset(CMAKE_C_FLAGS_RELWITHDEBINFO CACHE)

unset(CMAKE_CXX_FLAGS CACHE)
unset(CMAKE_CXX_FLAGS_DEBUG CACHE)
unset(CMAKE_CXX_FLAGS_RELEASE CACHE)
unset(CMAKE_CXX_FLAGS_MINSIZEREL CACHE)
unset(CMAKE_CXX_FLAGS_RELWITHDEBINFO CACHE)

################################################################################
## Detect compiler capabilities
################################################################################
include(CheckCCompilerFlag)
check_c_compiler_flag(-Wswitch-bool             CC_HAS_WSWITCH_BOOL)
check_c_compiler_flag(-Wsuggest-override        CC_HAS_WSUGGEST_OVERRIDE)
check_c_compiler_flag(-Wswitch-unreachable      CC_HAS_WSWITCH_UNREACHABLE)
check_c_compiler_flag(-Wsuggest-final-types     CC_HAS_WSUGGEST_FINAL_TYPES)
check_c_compiler_flag(-Wsuggest-final-methods   CC_HAS_WSUGGEST_FINAL_METHODS)
check_c_compiler_flag(-Wdelete-non-virtual-dtor CC_HAS_DELETE_NON_VIRTUAL_DTOR)
check_c_compiler_flag(-fprofile-abs-path        CC_HAS_FPROFILE_ABS_PATH)


################################################################################
## PIE/PIC targets
################################################################################
if(NOT TARGET UCMS::ccflags-pie)
  add_library(UCMS::ccflags-pie INTERFACE IMPORTED GLOBAL)

  # target_compile_options(UCMS::ccflags-pie
    # INTERFACE -fpie
  # )

  # target_link_libraries(UCMS::ccflags-pie
    # INTERFACE -Wl,--pic-executable
  # )
endif(NOT TARGET UCMS::ccflags-pie)

if(NOT TARGET UCMS::ccflags-pic)
  add_library(UCMS::ccflags-pic INTERFACE IMPORTED GLOBAL)

  target_compile_options(UCMS::ccflags-pic
    INTERFACE -fpic
  )
endif(NOT TARGET UCMS::ccflags-pic)

################################################################################
## Common C/C++ macro definitions used across UCM projects
################################################################################
if(NOT TARGET UCMS::ccflags-common)
  add_library(UCMS::ccflags-common INTERFACE IMPORTED GLOBAL)

  target_compile_definitions(UCMS::ccflags-common
    INTERFACE UCMS_MODULES_NUMBER=${UCMS_MODULES_NUMBER}
    INTERFACE UCMS_API_ARA_VERSION=${UCMS_API_ARA_VERSION}
    INTERFACE UCMS_STM_ARA_VERSION=${UCMS_STM_ARA_VERSION}

    INTERFACE $<$<BOOL:${VRTE_SW}>:UCMS_BUILD_SW=1>
    INTERFACE $<$<BOOL:${VRTE_UT}>:UCMS_BUILD_UT=1>
    INTERFACE $<$<BOOL:${VRTE_CT}>:UCMS_BUILD_CT=1>
    INTERFACE $<$<BOOL:${VRTE_BT}>:UCMS_BUILD_BT=1>
    INTERFACE $<$<BOOL:${UCMS_GTEST_TESTING}>:UCMS_GTEST_TESTING=1>
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:UCMS_GTEST_SOURCES=1>
    INTERFACE $<$<BOOL:${UCMS_SYSLOG_ENABLE}>:UCMS_SYSLOG_ENABLE=1>
    INTERFACE $<$<STREQUAL:$<UPPER_CASE:${UCMS_CPPTYPES}>,ARACORE>:UCMS_CPPTYPES_ARACORE=1>
    INTERFACE $<$<STREQUAL:$<UPPER_CASE:${UCMS_CPPTYPES}>,STDLIBC>:UCMS_CPPTYPES_STDLIBC=1>
    INTERFACE $<$<STREQUAL:$<UPPER_CASE:${UCMS_CPPTYPES}>,UCMCORE>:UCMS_CPPTYPES_UCMCORE=1>

    INTERFACE $<$<CONFIG:Debug>:BUILD_TYPE_DEBUG>
    INTERFACE $<$<CONFIG:Release>:BUILD_TYPE_RELEASE>
    INTERFACE $<$<CONFIG:MinsizeRel>:BUILD_TYPE_MINSIZEREL>
    INTERFACE $<$<CONFIG:RelWithDebInfo>:BUILD_TYPE_RELWITHDEBINFO>

    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:_LIBCPP_CHAR_TRAITS_REMOVE_BASE_SPECIALIZATION>

    # INTERFACE $<$<CONFIG:Debug>:BUILD_TYPE_STRING=\"Debug\">
    # INTERFACE $<$<CONFIG:Release>:BUILD_TYPE_STRING=\"Release\">
    # INTERFACE $<$<CONFIG:MinSizeRel>:BUILD_TYPE_STRING=\"MinSizeRel\">
    # INTERFACE $<$<CONFIG:RelWithDebInfo>:BUILD_TYPE_STRING=\"RelWithDebInfo\">
  )

  target_compile_options(UCMS::ccflags-common
    INTERFACE -fno-common
    INTERFACE -fstack-usage
    INTERFACE -fverbose-asm
    # INTERFACE -fstrict-aliasing
    # INTERFACE -fmerge-all-constants
    INTERFACE -fno-aggressive-loop-optimizations

    INTERFACE $<$<COMPILE_LANGUAGE:C>:-std=c11>
    # INTERFACE $<$<COMPILE_LANGUAGE:C>:-fdata-sections>
    # INTERFACE $<$<COMPILE_LANGUAGE:C>:-ffunction-sections>
    # INTERFACE $<$<COMPILE_LANGUAGE:C>:-fasynchronous-unwind-tables>

    # INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-std=c++14>
    # everything that is not QNX
    INTERFACE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<NOT:$<STREQUAL:${CMAKE_CXX_COMPILER_ID},QCC>>>:-std=c++14>
    # if this is not set QNX < 8.0 defaults to c++11, for QNX >= 8.0 default is c++17
    INTERFACE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<STREQUAL:${CMAKE_CXX_COMPILER_ID},QCC>,$<VERSION_LESS:${CMAKE_CXX_COMPILER_VERSION},12.0>>:-std=c++14>

    # INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-fvisibility-inlines-hidden>
    # INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-fasynchronous-unwind-tables>

    INTERFACE $<$<CONFIG:Debug>:-O${UCMS_DEBUG_LEVEL};-g>

    INTERFACE $<$<CONFIG:RelWithDebInfo>:-O2;-g>

    INTERFACE $<$<CONFIG:Release>:-O2;-s>
    # INTERFACE $<$<CONFIG:Release>:-fomit-frame-pointer>
    # INTERFACE $<$<CONFIG:Release>:-fdelete-null-pointer-checks>

    INTERFACE $<$<CONFIG:MinSizeRel>:-Os;-s>
    # INTERFACE $<$<CONFIG:MinSizeRel>:-fomit-frame-pointer>
    # INTERFACE $<$<CONFIG:MinSizeRel>:-fdelete-null-pointer-checks>
  )
endif(NOT TARGET UCMS::ccflags-common)

################################################################################
## POSIX build flags
################################################################################
if(NOT TARGET UCMS::ccflags-posix)
  add_library(UCMS::ccflags-posix INTERFACE IMPORTED GLOBAL)

  target_compile_definitions(UCMS::ccflags-posix
    INTERFACE _XOPEN_SOURCE=700
    INTERFACE _POSIX_C_SOURCE=200809L
    INTERFACE $<$<BOOL:${HAVE_PROGNAME}>:HAVE_PROGNAME=1>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:_GLIBCXX_USE_C99=1>
    INTERFACE $<$<PLATFORM_ID:Linux>:__STDC_WANT_LIB_EXT1__=1>

    INTERFACE $<$<CONFIG:Release>:_FORTIFY_SOURCE=2>
    INTERFACE $<$<CONFIG:MinSizeRel>:_FORTIFY_SOURCE=2>
    INTERFACE $<$<CONFIG:RelWithDebInfo>:_FORTIFY_SOURCE=2>

    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_QNX>
    INTERFACE $<$<PLATFORM_ID:QNX>:_QNX_SOURCE>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_XOPEN_EX>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_UNIX_MISC>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_POSIX1_199009>
    INTERFACE $<$<PLATFORM_ID:QNX>:__EXT_POSIX1_200112>
  )
endif(NOT TARGET UCMS::ccflags-posix)

################################################################################
## Strict C/C++ language build flags
################################################################################
if(NOT TARGET UCMS::ccflags-strict)
  add_library(UCMS::ccflags-strict INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ccflags-strict
    INTERFACE UCMS::ccflags-posix
    INTERFACE UCMS::ccflags-common
  )

  target_compile_options(UCMS::ccflags-strict
    INTERFACE -Wall
    INTERFACE -Wundef
    INTERFACE -Werror
    INTERFACE -Wextra
    INTERFACE -Wshadow
    INTERFACE -Wunused
    INTERFACE -Wformat
    INTERFACE -Winit-self
    INTERFACE -Wlogical-op
    INTERFACE -Wcast-align
    INTERFACE -Wconversion
    INTERFACE -Winvalid-pch
    INTERFACE -Wswitch-bool
    INTERFACE -Wfloat-equal
    INTERFACE -Wswitch-enum
    INTERFACE -Wwrite-strings
    INTERFACE -Wpointer-arith
    INTERFACE -Wswitch-default
    INTERFACE -Wmissing-braces
    INTERFACE -Wstrict-aliasing
    INTERFACE -Wformat-security
    INTERFACE -Wmissing-noreturn
    INTERFACE -Wstrict-overflow=5
    INTERFACE -Woverlength-strings
    INTERFACE -Wformat-truncation
    INTERFACE -Wstrict-aliasing=3
    INTERFACE -Wformat-nonliteral
    INTERFACE -Wimplicit-fallthrough

    INTERFACE $<$<AND:$<STREQUAL:${CMAKE_CXX_COMPILER_ID},QCC>,$<VERSION_GREATER_EQUAL:${CMAKE_CXX_COMPILER_VERSION},12.0>>:-Wno-uninitialized -Wno-infinite-recursion -Wno-deprecated>
    INTERFACE $<$<AND:$<STREQUAL:${CMAKE_CXX_COMPILER_ID},QCC>,$<NOT:$<VERSION_GREATER_EQUAL:${CMAKE_CXX_COMPILER_VERSION},12.0>>>:-Wuninitialized -Wdeprecated>
    INTERFACE $<$<NOT:$<STREQUAL:${CMAKE_CXX_COMPILER_ID},QCC>>:-Wuninitialized -Wdeprecated>

    INTERFACE $<$<COMPILE_LANGUAGE:C>:-Wimplicit>
    INTERFACE $<$<COMPILE_LANGUAGE:C>:-Wstrict-prototypes>
    INTERFACE $<$<COMPILE_LANGUAGE:C>:-Wmissing-prototypes>

    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Weffc++>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wsign-promo>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wold-style-cast>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wnon-virtual-dtor>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wctor-dtor-privacy>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Woverloaded-virtual>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wstrict-null-sentinel>

    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:
      $<$<BOOL:${CC_HAS_WSUGGEST_OVERRIDE}>:-Wsuggest-override>>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:
      $<$<BOOL:${CC_HAS_WSWITCH_UNREACHABLE}>:-Wswitch-unreachable>>
    # INTERFACE $<$<COMPILE_LANGUAGE:CXX>:
      # $<$<BOOL:${CC_HAS_WSUGGEST_FINAL_TYPES}>:-Wsuggest-final-types>>
    # INTERFACE $<$<COMPILE_LANGUAGE:CXX>:
      # $<$<BOOL:${CC_HAS_WSUGGEST_FINAL_METHODS}>:-Wsuggest-final-methods>>
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:
      $<$<BOOL:${CC_HAS_DELETE_NON_VIRTUAL_DTOR}>:-Wdelete-non-virtual-dtor>>
  )
endif(NOT TARGET UCMS::ccflags-strict)

################################################################################
## PEdantic C/C++ language build flags
################################################################################
if(NOT TARGET UCMS::ccflags-pedantic)
  add_library(UCMS::ccflags-pedantic INTERFACE IMPORTED GLOBAL)

  target_compile_options(UCMS::ccflags-pedantic
    INTERFACE $<$<BOOL:${UCMS_PEDANTIC_CPP}>:-pedantic>
    INTERFACE $<$<BOOL:${UCMS_PEDANTIC_CPP}>:-Wpedantic>
  )
endif(NOT TARGET UCMS::ccflags-pedantic)

################################################################################
## No-test C/C++ language build flags
################################################################################
if(NOT TARGET UCMS::ccflags-notest)
  add_library(UCMS::ccflags-notest INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ccflags-notest
    INTERFACE UCMS::ccflags-strict
    INTERFACE UCMS::ccflags-pedantic
  )
endif(NOT TARGET UCMS::ccflags-notest)

################################################################################
## Build multi-threaded application
################################################################################
if(NOT TARGET UCMS::ccflags-thread)
  add_library(UCMS::ccflags-thread INTERFACE IMPORTED GLOBAL)

  # INTERFACE $<$<PLATFORM_ID:Linux>:-static-libgcc>
  # INTERFACE $<$<PLATFORM_ID:Linux>:-static-libstdc++>
  target_link_libraries(UCMS::ccflags-thread
    INTERFACE Threads::Threads
    INTERFACE $<$<PLATFORM_ID:Linux>:rt>
  )
endif(NOT TARGET UCMS::ccflags-thread)

################################################################################
## POSIX build flags
################################################################################
if(NOT TARGET UCMS::ccflags-aracom)
  add_library(UCMS::ccflags-aracom INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ccflags-aracom
    INTERFACE UCMS::ccflags-posix
    INTERFACE UCMS::ccflags-thread
    INTERFACE UCMS::ccflags-common
  )
endif(NOT TARGET UCMS::ccflags-aracom)

################################################################################
## Code coverage build flags
################################################################################
if(NOT TARGET UCMS::ccflags-coverage)
  add_library(UCMS::ccflags-coverage INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ccflags-coverage
    INTERFACE gcov
  )

  target_compile_options(UCMS::ccflags-coverage
    INTERFACE -p
    INTERFACE -fprofile-arcs
    INTERFACE -ftest-coverage
    INTERFACE -fprofile-generate
  )
endif(NOT TARGET UCMS::ccflags-coverage)

################################################################################
## Instrumented build
################################################################################
if(NOT TARGET UCMS::ccflags-instrument)
  add_library(UCMS::ccflags-instrument INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ccflags-instrument
    INTERFACE $<$<PLATFORM_ID:QNX>:profilingS>
  )

  target_compile_options(UCMS::ccflags-instrument
    INTERFACE -finstrument-functions
  )
endif(NOT TARGET UCMS::ccflags-instrument)

################################################################################
## Memory checking build
################################################################################
if(NOT TARGET UCMS::ccflags-memcheck)
  add_library(UCMS::ccflags-memcheck INTERFACE IMPORTED GLOBAL)

  # The commented sections could be enabled if LD_PRELOAD does not work
  target_link_libraries(UCMS::ccflags-memcheck
    # INTERFACE $<$<PLATFORM_ID:QNX>:librcheck>
    # INTERFACE $<$<PLATFORM_ID:QNX>:libbacktrace>
  )

endif(NOT TARGET UCMS::ccflags-memcheck)

################################################################################
## Linker flags
################################################################################
if(NOT TARGET UCMS::ldflags-common)
  add_library(UCMS::ldflags-common INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::ldflags-common
    INTERFACE $<$<PLATFORM_ID:QNX>:slog2>
  )

  # INTERFACE -Wl,-Map=${CMAKE_BINARY_DIR}/ld-mapfile.txt
  # INTERFACE -Wl,--cref
  target_link_libraries(UCMS::ldflags-common
    # INTERFACE -Wl,--relax
    # INTERFACE -Wl,--as-needed
    # INTERFACE -Wl,--sort-common
    # INTERFACE -Wl,--gc-sections
    # INTERFACE -Wl,--discard-all
    # INTERFACE -Wl,--no-undefined
    # INTERFACE -Wl,--build-id=sha1
    # INTERFACE -Wl,--no-export-dynamic
    # INTERFACE -Wl,--copy-dt-needed-entries
    # INTERFACE -Wl,-zcombreloc,-znodlopen,-znow,-zrelro
    # INTERFACE -Wl,--error-unresolved-symbols,--warn-once
  )
endif(NOT TARGET UCMS::ldflags-common)

################################################################################
## Build flags for unit tests
################################################################################
if(NOT TARGET UCMS::mkflags-all-tests)
  add_library(UCMS::mkflags-all-tests INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-all-tests
    INTERFACE UCMS::ccflags-pie
    INTERFACE UCMS::ccflags-strict
    INTERFACE UCMS::ccflags-thread
    INTERFACE UCMS::ldflags-common
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gtest>
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gtest_main>
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gmock>
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gmock_main>
    INTERFACE $<$<BOOL:${UCMS_GNU_COVERAGE}>:UCMS::ccflags-coverage>
    INTERFACE $<$<BOOL:${UCMS_MEMCHECK_FUNCTIONS}>:UCMS::ccflags-memcheck>
    INTERFACE $<$<BOOL:${UCMS_INSTRUMENT_FUNCTIONS}>:UCMS::ccflags-instrument>
  )
endif(NOT TARGET UCMS::mkflags-all-tests)

################################################################################
## Build flags for unit tests
################################################################################
if(NOT TARGET UCMS::mkflags-utests)
  add_library(UCMS::mkflags-utests INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-utests
    INTERFACE UCMS::mkflags-all-tests
    INTERFACE $<$<BOOL:${UCMS_STRIP_UT}>:-Wl,--strip-all>
  )
endif(NOT TARGET UCMS::mkflags-utests)

################################################################################
## Build flags for component tests
################################################################################
if(NOT TARGET UCMS::mkflags-ctests)
  add_library(UCMS::mkflags-ctests INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-ctests
    INTERFACE UCMS::mkflags-all-tests
    INTERFACE $<$<BOOL:${UCMS_STRIP_CT}>:-Wl,--strip-all>
  )
endif(NOT TARGET UCMS::mkflags-ctests)

################################################################################
## Build flags for binary tests
################################################################################
if(NOT TARGET UCMS::mkflags-btests)
  add_library(UCMS::mkflags-btests INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-btests
    INTERFACE UCMS::mkflags-all-tests
    INTERFACE $<$<BOOL:${UCMS_STRIP_BT}>:-Wl,--strip-all>
  )
endif(NOT TARGET UCMS::mkflags-btests)

################################################################################
## Build flags for POSIX library
################################################################################
if(NOT TARGET UCMS::mkflags-library)
  add_library(UCMS::mkflags-library INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-library
    INTERFACE UCMS::ccflags-pic
    INTERFACE UCMS::ccflags-notest
    INTERFACE UCMS::ccflags-thread
    INTERFACE UCMS::ldflags-common
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gtest>
    INTERFACE $<$<BOOL:${UCMS_STRIP_SW}>:-Wl,--strip-all>
  )
endif(NOT TARGET UCMS::mkflags-library)

################################################################################
## Build flags for POSIX binary
################################################################################
if(NOT TARGET UCMS::mkflags-binary)
  add_library(UCMS::mkflags-binary INTERFACE IMPORTED GLOBAL)

  target_link_libraries(UCMS::mkflags-binary
    INTERFACE UCMS::ccflags-pie
    INTERFACE UCMS::ccflags-notest
    INTERFACE UCMS::ccflags-thread
    INTERFACE UCMS::ldflags-common
    INTERFACE $<$<BOOL:${UCMS_GTEST_SOURCES}>:GTest::gtest>
    INTERFACE $<$<BOOL:${UCMS_STRIP_SW}>:-Wl,--strip-all>
  )
endif(NOT TARGET UCMS::mkflags-binary)

################################################################################
## UCMS CMake interface libraries for various build scenarii: End
################################################################################
message(STATUS)
message(STATUS "Loading 'ucms-ccflags.cmake'...: Done")
message(STATUS)
