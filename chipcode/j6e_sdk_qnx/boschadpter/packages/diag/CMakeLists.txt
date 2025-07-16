cmake_minimum_required(VERSION 3.12)
project(DIAG)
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

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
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
set(CUSTOMER_VARIANT "$ENV{RB_CUSTOMER_NAME}")
set(HR_TOP_DIR "$ENV{HR_TOP_DIR}")
include(${VRTE_ARCH_ROOT}/prebuild.cmake)
include(${VRTE_SDK_ROOT}/lib/cmake/com-communication-manager/VrteComApi.cmake)
include(vrteb_strip_debug)
include(vrteb_strip_debug RESULT_VARIABLE STRIP_DEBUG)
if(${STRIP_DEBUG} STREQUAL "NOTFOUND") # checking if strip debug information cmake file is present.
    message(FATAL_ERROR "!!!! vrteb_strip_debug.cmake could not be found! - stripping is not possible")
endif ()

#set(CMAKE_INSTALL_PREFIX "${RB_INSTALL_PATH}")
set(INSTALL_PATH ".")

if(DEFINED ENV{ROOT_CUSTOMER_PATH})
  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")
  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
  set(VRTE_R2408_ENABLED TRUE)
else()
  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")
endif()

if(${TARGET} STREQUAL "QNX")
add_definitions(-DQNX_ENABLED )
#add_compile_options( -fpermissive)
  message(STATUS "HR_TARGET ${TARGET}")
endif()

set(HR_BSP_INC
    ${HR_TOP_DIR}/install/usr/include/
)

set(HR_BSP_LIBS
    ${HR_TOP_DIR}/install/aarch64le/lib/libgpio_client.so.1
    ${HR_TOP_DIR}/install/aarch64le/lib/libufs_health.so.1
)

set(HR_FUSA_INC
    ${HR_TOP_DIR}/install/usr/include/
)
set(HR_FUSA_LIBS
    ${HR_TOP_DIR}/install/aarch64le/lib/libalog.so.1
    ${HR_TOP_DIR}/install/aarch64le/lib/libdiaglib.so.1
)

message(STATUS ">>>> HR_BSP_INC:                ${HR_BSP_INC}")
message(STATUS ">>>> HR_BSP_LIBS:               ${HR_BSP_LIBS}")
message(STATUS ">>>> HR_FUSA_INC:               ${HR_FUSA_INC}")
message(STATUS ">>>> HR_FUSA_LIBS:              ${HR_FUSA_LIBS}")

message(STATUS ">>>> INSTALL_PATH:                     ${INSTALL_PATH}")
message(STATUS ">>>> CUSTOMER_VARIANT:                 ${CUSTOMER_VARIANT}")

if(${CUSTOMER_VARIANT} STREQUAL "jetour_qnx" )

add_subdirectory(${ROOT_PROJECT_PATH}/system/diag/jetour diag_prj)

elseif(${CUSTOMER_VARIANT} STREQUAL "zeekr_qnx")

add_subdirectory(${ROOT_PROJECT_PATH}/system/diag/zeekr diag_prj)

elseif(${CUSTOMER_VARIANT} STREQUAL "lynkco_qnx")

add_subdirectory(${ROOT_PROJECT_PATH}/system/diag/lynkco diag_prj)

endif()