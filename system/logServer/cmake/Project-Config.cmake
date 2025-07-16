################################################################################
## Separate platform
################################################################################

##  Set the variable PLATFORM_VAR to be used by the parent cmakelist
function(set_project_info)
    message(STATUS VRTE_SDK_PATH=${VRTE_SDK_PATH})
    message(STATUS RB_CFG_PATH=${RB_CFG_PATH})
    message(STATUS RB_ADCC_INSTALL_PATH=${RB_ADCC_INSTALL_PATH})
    message(STATUS RB_TARGET_VARIANT=${RB_TARGET_VARIANT})

    if(DEFINED RB_TARGET_VARIANT)
        set(PLATFORM_VAR "ORIN" PARENT_SCOPE)
        message("platform is ORIN")
    else()
        message("CUSTOMER_LOGSERVER:${CUSTOMER_LOGSERVER}")
        if("${CUSTOMER_LOGSERVER}" MATCHES "zeekr_qnx")
            set(PLATFORM_VAR "J6M" PARENT_SCOPE)
            message("platform is zeekr J6M")
        elseif("${CUSTOMER_LOGSERVER}" MATCHES "dongfeng")
            set(PLATFORM_VAR "J6M" PARENT_SCOPE)
            message("platform is DONGFENG J6M")
        else()
            set(PLATFORM_VAR "J6E" PARENT_SCOPE)
            message("not zeekr_qnx j6m,set platform is J6E")                     
        endif()
    endif()
    message(STATUS PLATFORM_VAR=${PLATFORM_VAR})
endfunction()

##  Set the variable TARGET_PLATFORMS_OS to be used by the parent cmakelist
function(set_target_platforms_os)

    message(STATUS CMAKE_SYSTEM_PROCESSOR=${CMAKE_SYSTEM_PROCESSOR})
    message(STATUS CMAKE_SYSTEM_NAME=${CMAKE_SYSTEM_NAME})
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
            set(TARGET_PLATFORMS_OS "linux_x86_64" PARENT_SCOPE )
        elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64")
            set(TARGET_PLATFORMS_OS "linux_aarch64" PARENT_SCOPE)
        else()
            set(TARGET_PLATFORMS_OS "linux_aarch64" PARENT_SCOPE)
        endif()
    elseif(CMAKE_SYSTEM_NAME STREQUAL "QNX")
        if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
            set(TARGET_PLATFORMS_OS "qnx_x86_64" PARENT_SCOPE)
        elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64")
            set(TARGET_PLATFORMS_OS "qnx_aarch64" PARENT_SCOPE)
        else()
            set(TARGET_PLATFORMS_OS "qnx_aarch64" PARENT_SCOPE)
        endif()
        else()
        set(TARGET_PLATFORMS_OS "unknown" PARENT_SCOPE)
    endif()

    message(STATUS TARGET_PLATFORMS_OS=${TARGET_PLATFORMS_OS})
endfunction()

##  Set the variable INSTALL_PATH_ROOT to be used by the parent cmakelist
function(set_install_path)

    set_project_info()
    message(STATUS PLATFORM_VAR=${PLATFORM_VAR})
    if (${PLATFORM_VAR} STREQUAL "J6E")
        set(INSTALL_PATH_ROOT "" PARENT_SCOPE)
    elseif(${PLATFORM_VAR} STREQUAL "J6M")
        set(INSTALL_PATH_ROOT "" PARENT_SCOPE)
    else()
        set(INSTALL_PATH_ROOT /${RB_ADCC_INSTALL_PATH}/ PARENT_SCOPE)
    endif()

                
    if (ENABLE_BUILD_IN_PROJ)
        set(INSTALL_PATH_ROOT build PARENT_SCOPE)
    endif(ENABLE_BUILD_IN_PROJ)

    message(STATUS INSTALL_PATH_ROOT=${INSTALL_PATH_ROOT})
endfunction(set_install_path)

##  Set the variable VRTE_SDK_ROOT/VRTE_TOOL_ROOT/ARXML_INTERFACE_ROOT_PATH/ARXML_EXECUTABLE_ROOT_PATH to be used by the parent cmakelist
function(set_vrte_path)
    set_project_info()
    set_target_platforms_os()

    message(STATUS "============================================")
    message(STATUS PLATFORM_VAR=${PLATFORM_VAR})
    message(STATUS TARGET_PLATFORMS_OS=${TARGET_PLATFORMS_OS})
    message(STATUS "============================================")

    if ("${PLATFORM_VAR}" MATCHES "ORIN") 
        if (("${TARGET_PLATFORMS_OS}" MATCHES "qnx_aarch64" ))
            
            # orin qnx
            set(VRTE_SDK_ROOT ${VRTE_SDK_PATH} CACHE STRING "vrte sdk root path" PARENT_SCOPE)
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_qnx8/ CACHE STRING "vrte tool path" PARENT_SCOPE)
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/e0x_eea5.x_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/e0x_eea5.x_machine/executable PARENT_SCOPE)
        endif()
    elseif("${PLATFORM_VAR}" MATCHES "J6E")
         # j6e qnx
        if (("${TARGET_PLATFORMS_OS}" MATCHES "qnx_aarch64" ))
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_qnx/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path" PARENT_SCOPE)
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_qnx8/ CACHE STRING "vrte tool path" PARENT_SCOPE)
<<<<<<< HEAD
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/executable/ PARENT_SCOPE)
=======
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/executable/ PARENT_SCOPE)
>>>>>>> 4c7eb3c07 (MPCGIV-2908 folder name to qnx)
        elseif (("${TARGET_PLATFORMS_OS}" MATCHES "linux_aarch64" ))
        # j6e linux
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_linux/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path" PARENT_SCOPE)
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path" PARENT_SCOPE)
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/executable/ PARENT_SCOPE)
        endif()

    elseif("${PLATFORM_VAR}" MATCHES "J6M")
        # j6M qnx
        if (("${TARGET_PLATFORMS_OS}" MATCHES "qnx_aarch64" ))
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_qnx/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path" PARENT_SCOPE)
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_qnx8/ CACHE STRING "vrte tool path" PARENT_SCOPE)
<<<<<<< HEAD
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/executable/ PARENT_SCOPE)
=======
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6e_single_machine/executable/ PARENT_SCOPE)
>>>>>>> 4c7eb3c07 (MPCGIV-2908 folder name to qnx)
        elseif (("${TARGET_PLATFORMS_OS}" MATCHES "linux_aarch64" ))
        # j6M linux
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_linux/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path" PARENT_SCOPE)
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path" PARENT_SCOPE)
            set(ARXML_INTERFACE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/interfaces PARENT_SCOPE)
            set(ARXML_EXECUTABLE_ROOT_PATH ${RB_CFG_PATH}/j6b_single_machine/executable/ PARENT_SCOPE)
        endif()
    endif()

    message(STATUS RB_CFG_PATH=${RB_CFG_PATH})
    message(STATUS VRTE_SDK_ROOT=${VRTE_SDK_ROOT})
    message(STATUS VRTE_TOOL_ROOT=${VRTE_TOOL_ROOT})
    message(STATUS ARXML_INTERFACE_ROOT_PATH=${ARXML_INTERFACE_ROOT_PATH})
    message(STATUS ARXML_EXECUTABLE_ROOT_PATH=${ARXML_EXECUTABLE_ROOT_PATH})

endfunction()

    

