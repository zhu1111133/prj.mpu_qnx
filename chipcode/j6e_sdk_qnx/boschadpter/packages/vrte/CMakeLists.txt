cmake_minimum_required(VERSION 3.12)
project(VRTE)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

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
set(VRTE_ARCH_ROOT "$ENV{VRTE_ARCH_ROOT}")
set(VRTE_SDK_ROOT "$ENV{VRTE_SDK_ROOT}")
set(RB_CFG_PATH "$ENV{RB_CFG_PATH}")
set(RB_INSTALL_PATH "$ENV{RB_INSTALL_PATH}")
include(${VRTE_ARCH_ROOT}/prebuild.cmake)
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

install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/crypto_daemon DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/dev-aap-dlt DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/dia-diagnostic-manager DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/etc DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/exm-aap-execution-manager DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/lib DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/rb-com DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/saf-aap-platform-health-management DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)
install(DIRECTORY  ${VRTE_ARCH_ROOT}/target/vrte/stm-project DESTINATION opt/vrte USE_SOURCE_PERMISSIONS)

if(EXISTS "${RB_CFG_PATH}/j6e_single.cmake")
  message("File: ${RB_CFG_PATH}/j6e_single.cmake exists")
  include(${RB_CFG_PATH}/j6e_single.cmake)
endif()



