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
cmake_minimum_required(VERSION 3.4)

if (POLICY CMP0048)
  cmake_policy(SET CMP0048 NEW)
endif (POLICY CMP0048)

project(vrte-googletest)
set(GOOGLETEST_VERSION 1.11)

if (VRTE_SHAREDLIB)
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)
  set(BUILD_SHARED_LIBS "-DBUILD_SHARED_LIBS=ON")
endif()

enable_testing()

include(CMakeDependentOption)
include(GNUInstallDirs)

set (GTEST_DISABLE_PTHREAD "-Dgtest_disable_pthreads=ON")
#Compiler definitions are different based on the different targets supported
if("${CMAKE_SYSTEM_NAME}" MATCHES "Linux")
add_compile_definitions(GTEST_OS_WINDOWS=0 GTEST_OS_AIX=0 GTEST_OS_CYGWIN=0 GTEST_OS_FUCHSIA=0 GTEST_OS_HPUX=0 GTEST_OS_IOS=0 GTEST_OS_LINUX_ANDROID=0 GTEST_OS_MAC=0 GTEST_OS_NACL=0 GTEST_OS_OPENBSD=0 GTEST_OS_SOLARIS=0 GTEST_OS_SYMBIAN=0 GTEST_OS_WINDOWS_BOSCH=0 GTEST_OS_WINDOWS_DESKTOP=0 GTEST_OS_WINDOWS_MINGW=0 GTEST_OS_WINDOWS_MOBILE=0  GTEST_OS_WINDOWS_PHONE=0 GTEST_OS_WINDOWS_RT=0 GTEST_OS_ZOS=0)
add_compile_definitions(GTEST_HAS_ABSL=0 GTEST_DONT_DEFINE_ASSERT_EQ=0 GTEST_DONT_DEFINE_ASSERT_GE=0 GTEST_DONT_DEFINE_ASSERT_GT=0 GTEST_DONT_DEFINE_ASSERT_LE=0 GTEST_DONT_DEFINE_ASSERT_LT=0 GTEST_DONT_DEFINE_ASSERT_NE=0 GTEST_DONT_DEFINE_FAIL=0 GTEST_DONT_DEFINE_SUCCEED=0 GTEST_DONT_DEFINE_TEST=0 GTEST_FOR_GOOGLE_=0 GTEST_HAS_DOWNCAST_=0 GTEST_HAS_MUTEX_AND_THREAD_LOCAL_=0 GTEST_HAS_NOTIFICATION_=0 GTEST_USES_PCRE=0 GTEST_USES_SIMPLE_RE=0)
elseif("${CMAKE_SYSTEM_NAME}" MATCHES "QNX")
add_compile_definitions(GTEST_OS_WINDOWS=0 GTEST_OS_LINUX=0 GTEST_OS_AIX=0 GTEST_OS_CYGWIN=0 GTEST_OS_FUCHSIA=0 GTEST_OS_HPUX=0 GTEST_OS_IOS=0 GTEST_OS_LINUX_ANDROID=0 GTEST_OS_MAC=0 GTEST_OS_NACL=0 GTEST_OS_OPENBSD=0 GTEST_OS_SOLARIS=0 GTEST_OS_SYMBIAN=0 GTEST_OS_WINDOWS_BOSCH=0 GTEST_OS_WINDOWS_DESKTOP=0 GTEST_OS_WINDOWS_MINGW=0 GTEST_OS_WINDOWS_MOBILE=0  GTEST_OS_WINDOWS_PHONE=0 GTEST_OS_WINDOWS_RT=0 GTEST_OS_ZOS=0)
add_compile_definitions(GTEST_HAS_ABSL=0 GTEST_DONT_DEFINE_ASSERT_EQ=0 GTEST_DONT_DEFINE_ASSERT_GE=0 GTEST_DONT_DEFINE_ASSERT_GT=0 GTEST_DONT_DEFINE_ASSERT_LE=0 GTEST_DONT_DEFINE_ASSERT_LT=0 GTEST_DONT_DEFINE_ASSERT_NE=0 GTEST_CAN_STREAM_RESULTS_=0 GTEST_DONT_DEFINE_FAIL=0 GTEST_DONT_DEFINE_SUCCEED=0 GTEST_DONT_DEFINE_TEST=0 GTEST_ENV_HAS_TR1_TUPLE_=0 GTEST_FOR_GOOGLE_=0 GTEST_HAS_DOWNCAST_=0 GTEST_HAS_MUTEX_AND_THREAD_LOCAL_=0 GTEST_HAS_NOTIFICATION_=0 GTEST_USES_PCRE=0 GTEST_USES_SIMPLE_RE=0)
endif()

#add_definitions("")

if (EXISTS ${CMAKE_SOURCE_DIR}/variant-options.cmake)
  include(${CMAKE_SOURCE_DIR}/variant-options.cmake)
endif()
include(${CMAKE_SOURCE_DIR}/internal-options.cmake)

add_subdirectory( googletest )

#This is to suppress 
#_MSC_VER               (googletest is compiled for QNX qcc compiler, and could not verified for any of _MSC_VER values)
#BARE_METAL             (Defining this leads to issue in capturing right variable values of the pathname / a directory in the given file-system)
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/googletest/googletest/src/gtest-all.cc  DIRECTORY googletest/googletest/ PROPERTIES COMPILE_OPTIONS "-Wno-error=undef")


# set(CMAKE_INSTALL_PREFIX "usr/" CACHE STRING "" FORCE)
