cmake_minimum_required(VERSION 3.0.0)

project(einc)

message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>>              PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_C_COMPILER:   ${CMAKE_C_COMPILER}")
message(STATUS ">>>> CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS ">>>> CMAKE_AR:           ${CMAKE_AR}")
message(STATUS ">>>> CMAKE_SYSTEM_NAME:  ${CMAKE_SYSTEM_NAME}")
message(STATUS ">>>> TARGET:  ${TARGET}")
message(STATUS ">>>> CMAKE_RANLIB:       ${CMAKE_RANLIB}")
message(STATUS ">>>> CMAKE_LINKER:       ${CMAKE_LINKER}")
message(STATUS ">>>> ------------------------------------------")
message(STATUS ">>>> CMAKE_MINIMUM_REQUIRED_VERSION:    ${CMAKE_MINIMUM_REQUIRED_VERSION}")
message(STATUS ">>>> CMAKE_VERSION:                     ${CMAKE_VERSION}")

if (DEFINED RB_ADCC_INSTALL_PATH)
message(STATUS ">>>> RB_ADCC_INSTALL_PATH:       ${RB_ADCC_INSTALL_PATH}")
message(STATUS ">>>> CMAKE_INSTALL_PREFIX:       ${CMAKE_INSTALL_PREFIX}")
set(CMAKE_INSTALL_PREFIX ${RB_ADCC_INSTALL_PATH})
endif()


if (DEFINED ENV{HR_TARGET_VENDOR})
    message(STATUS ">>>> ---------------------HORIZON---------------------")
    add_definitions(-DHORIZON)
endif()


# ENV for J6X project
if (DEFINED ENV{RB_CUSTOMER_NAME})
  message(STATUS ">>>> ------------------------------------------")
  message(STATUS ">>>> RB_CUSTOMER_NAME:       $ENV{RB_CUSTOMER_NAME}")
  message(STATUS ">>>> ------------------------------------------")

  if ($ENV{RB_CUSTOMER_NAME} STREQUAL "zeekr_qnx")
    add_definitions(-DZEEKR)
  endif()

  
  set(Vrte_cfg_path ${ROOT_PROJECT_PATH}/customers/$ENV{RB_CUSTOMER_NAME}/vrte_cfg/j6b_single_machine)
  set(Com_interface_path ${ROOT_PROJECT_PATH}/com/vrte/interfaces/)
  
  if(DEFINED ENV{ROOT_CUSTOMER_PATH})

    message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")

    # For Introduced Vrte version
    include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)

  else()

    message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")

  endif()

endif()


# ENV for oriny project
if((DEFINED RB_CUSTOMER_NAME) AND (RB_CUSTOMER_NAME STREQUAL "Chery"))
  message(STATUS ">>>> ------------------------------------------")
  message(STATUS ">>>> RB_CUSTOMER_NAME:       ${RB_CUSTOMER_NAME}")
  message(STATUS ">>>> ------------------------------------------")

  set(Vrte_cfg_path ${ROOT_PROJECT_PATH}/customers/Chery/vrte_cfg/e0x_eea5.x_machine)
  set(Com_interface_path ${ROOT_PROJECT_PATH}/com/interfaces/)
add_definitions(-DVRTE_R2408)
add_definitions(-DORIN)
endif()


set(__OS__ "UNKNOWN")
if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    add_definitions(-DQNX)
    set(__OS__ "QNX")
elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    add_definitions(-DLINUX)
    set(__OS__ "LINUX")
else()
    message(FATAL_ERROR "Unsupported operating system: ${CMAKE_SYSTEM_NAME}")
endif()


# RB_BUILD_TYPE
# if defien RB_BUILD_TYPE and RB_BUILD_TYPE == debug   add define inject_fault
if (DEFINED RB_BUILD_TYPE)
    if (RB_BUILD_TYPE STREQUAL "debug")
        add_definitions(-DINJECT_FAULT)
        add_subdirectory(einc_client)
    endif()
endif()

if (DEFINED ENV{HR_TARGET_MODE})
    if ($ENV{RB_BUILD_TYPE} STREQUAL "debug")
        add_definitions(-DINJECT_FAULT)
        add_subdirectory(einc_client)
    endif()
endif()

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wconversion")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_subdirectory(einc_server)
add_subdirectory(protocol)
