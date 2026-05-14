cmake_minimum_required(VERSION 3.12)
project(VRTE)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

message("CCache fix - clear CMAKE_DEPFILE_FLAGS_C (original value: ${CMAKE_DEPFILE_FLAGS_C})")
set(CMAKE_DEPFILE_FLAGS_C "")
message("CCache fix - clear CMAKE_DEPFILE_FLAGS_C (original value: ${CMAKE_DEPFILE_FLAGS_CXX})")
set(CMAKE_DEPFILE_FLAGS_CXX "")


message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>>              PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_MINIMUM_REQUIRED_VERSION:    ${CMAKE_MINIMUM_REQUIRED_VERSION}")
message(STATUS ">>>> CMAKE_VERSION:                     ${CMAKE_VERSION}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>>                                           ")


set(DEBUG_SYMBOLS_POSTFIX "")
set(STRIPPED_TARGET_POSTFIX "")

add_compile_options(-Wl,-z,defs)
add_compile_options(-D_FORTIFY_SOURCE=2 -O2)

#set(ARCHITECTURE "aarch64")
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(VRTE_SDK_ROOT "$ENV{VRTE_SDK_ROOT}")
set(RB_CFG_PATH "$ENV{RB_CFG_PATH}")
set(RB_INSTALL_PATH "$ENV{RB_INSTALL_PATH}")
set(PROJECT_VARIANT "$ENV{PROJECT_VARIANT}")
include(${VRTE_SDK_ROOT}/lib/cmake/com-communication-manager/VrteComApi.cmake)
include(vrteb_strip_debug)
include(vrteb_strip_debug RESULT_VARIABLE STRIP_DEBUG)
if(${STRIP_DEBUG} STREQUAL "NOTFOUND") # checking if strip debug information cmake file is present.
    message(FATAL_ERROR "!!!! vrteb_strip_debug.cmake could not be found! - stripping is not possible")
endif ()

if(DEFINED ENV{ROOT_CUSTOMER_PATH})
  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")
  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
else()
  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")
endif()

if ("${TARGET}" STREQUAL "QNX")
  message(STATUS "It is QNX platform")
endif()

#set(CMAKE_INSTALL_PREFIX "${RB_INSTALL_PATH}")

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug" AND "$ENV{RB_CUSTOMER_NAME}" STREQUAL "ppj_fvg4")
  # message(STATUS "Deploy VRTE target files from $ENV{VRTE_TARGET_ROOT}/opt/vrte")
  # As per discussion with security team, we have to rollout security DAC feature for debug build type. 
  # So,below lines are commented out 
  # install(DIRECTORY $ENV{VRTE_TARGET_ROOT}/opt/vrte DESTINATION opt USE_SOURCE_PERMISSIONS)
  # include(${RB_CFG_PATH}/j6b_single.cmake)
  include(${RB_CFG_PATH}/j6b_single_sec.cmake)
elseif("$ENV{RB_BUILD_TYPE}" STREQUAL "release" AND "$ENV{RB_CUSTOMER_NAME}" STREQUAL "ppj_fvg4")
  include(${RB_CFG_PATH}/j6b_single_sec.cmake)
else()
  include(${RB_CFG_PATH}/j6b_single.cmake)
endif()
