cmake_minimum_required(VERSION 3.0.0)
project(Exe_EincServer VERSION 1.0.0)

# import ara::com
find_package(com-communication-manager)
include_directories(${com-communication-manager_INCLUDE_DIRS})
link_directories(${com-communication-manager_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${com-communication-manager_LIBRARIES})
message(STATUS "com-communication-manager_INCLUDE_DIRS=${com-communication-manager_INCLUDE_DIRS}")

# import ara::log
find_package(log-framework-if CONFIG REQUIRED)
include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
link_directories(${LOG_FRAMEWORK_IF_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${LOG_FRAMEWORK_IF_LIBRARIES})
message(STATUS "LOG_FRAMEWORK_IF_INCLUDE_DIRS=${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")

# import ara::core
find_package(log-framework-core CONFIG REQUIRED)
include_directories(${CORE_TYPES_INCLUDE_DIRS})
link_directories(${CORE_TYPES_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${CORE_TYPES_LIBRARIES})
message(STATUS "CORE_TYPES_INCLUDE_DIRS=${CORE_TYPES_INCLUDE_DIRS}")


# import vrte_crc_lib
find_package(vrte_crc_lib CONFIG REQUIRED)
include_directories(${VRTE_CRC_LIB_INCLUDE_DIRS})
link_directories(${VRTE_CRC_LIB_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${VRTE_CRC_LIB_LIBRARIES})
message(STATUS "VRTE_CRC_LIB_INCLUDE_DIRS=${VRTE_CRC_LIB_INCLUDE_DIRS}")

# ARA::PHM
find_package(ara-phm CONFIG REQUIRED)
include_directories(${ARA_PHM_INCLUDE_DIRS})
link_directories(${ARA_PHM_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${ARA_PHM_LIBRARIES})
message(STATUS "ARA_PHM_INCLUDE_DIRS=${ARA_PHM_INCLUDE_DIRS}")

# ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)
include_directories(${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS})
link_directories(${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${ARA_PHM_LIBRARIES})
message(STATUS "EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS=${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}")

############################### Proxy / Skeleton Generation ###########################

if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
set(ARXML_FILES ${Vrte_cfg_path}/executable/einc_app/einc_server_component.arxml
                ${Com_interface_path}/einc_interface.arxml
                # ${ROOT_PROJECT_PATH}/com/vrte/interfaces/SWTestInject.arxml
                # ${ROOT_PROJECT_PATH}/com/vrte/interfaces/SWTestInject_Deployment.arxml
                # ${ROOT_PROJECT_PATH}/customers/jetour/vrte_cfg/instances/SWTestInjct_ServiceInstanceManifest.arxml
)
elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
set(ARXML_FILES ${Vrte_cfg_path}/executable/einc_app/einc_server_component.arxml
                ${Com_interface_path}/einc_interface.arxml
                ${Com_interface_path}/SWTestInject.arxml
                ${Com_interface_path}/SWTestInject_Deployment.arxml
                ${Vrte_cfg_path}/../instances/SWTestInjct_ServiceInstanceManifest.arxml
    )
endif()

#add_definitions("-DUSE_PROFILE_07")

#generate C++ src files from ARXML files
include(vrteb_fs_cli)

set(SKELETON_LIB_INC_SERVER SKELETON_LIB_INC_SERVER)
vrteb_generate_comapi(
    SERVICE com.bosch.wave3.einc.eincinterface
    OUTDIR ${CMAKE_BINARY_DIR}/../gen
    SKELETON_LIB ${SKELETON_LIB_INC_SERVER}
    ARXML ${ARXML_FILES}
)

list(APPEND AP_LIB_LIST ${SKELETON_LIB_INC_SERVER})

# set(PROXY_LIB_OF_INJECT PROXY_LIB_OF_INJECT)
# vrteb_generate_comapi(
#     SERVICE com.bosch.wave3.testinject.swtestinject
#     OUTDIR ${CMAKE_BINARY_DIR}/../gen
#     PROXY_LIB ${PROXY_LIB_OF_INJECT}
#     ARXML ${ARXML_FILES}
# )
# list(APPEND AP_LIB_LIST ${PROXY_LIB_OF_INJECT})

set(PHM_ARXML_FILES ${Vrte_cfg_path}/executable/einc_app/einc_phm_component.arxml)

set(PHM_LIB phm_lib)
vrteb_generate_phm(
    OUTDIR ${CMAKE_BINARY_DIR}/../gen
    PHM_LIB ${PHM_LIB}
    MANUAL_DEP
    OTHER_TOOL_OPTIONS "-ftl" "${ARA_PHM_FTL_INSTALL_DIR}"
    ARXML ${PHM_ARXML_FILES}
)
list(APPEND AP_LIB_LIST ${PHM_LIB})

message("J6E Project currently does not support compiling variable BUILD_TYPE")
add_definitions(-D_W3_DEBUG_)

add_executable(Exe_EincServer exe/einc_server_main.cpp
                            src/einc_skeleton_impl.cpp
                                src/einc_task.cpp
                            ../common/src/einc_config.cpp
                            ../common/src/einc_log.cpp
                            ../einc_safety/src/einc_safety_handler.cpp)

# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file

target_include_directories(${PROJECT_NAME} 
    PUBLIC
        ${com-communication-manager_INCLUDE_DIRS}
        ${CORE_TYPES_INCLUDE_DIRS}
        ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}/log
        ${VRTE_CRC_LIB_INCLUDE_DIRS}/vrte_crc_lib
        ${ARA_PHM_INCLUDE_DIRS}
        ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}
    PRIVATE
        ${CMAKE_BINARY_DIR}/../gen
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../e2e
        ${CMAKE_CURRENT_SOURCE_DIR}/../einc_safety/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../protocol/include
)

# HORIZON
if (DEFINED ENV{HR_TARGET_VENDOR})
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    set(HR_TOP_DIR "$ENV{HR_TOP_DIR}")
    set(HR_SDK_LIBS
        ${HR_TOP_DIR}/install/aarch64le/lib/libdiaglib.so
        ${HR_TOP_DIR}/install/aarch64le/lib/libalog.so)

    target_include_directories(${PROJECT_NAME}
        PRIVATE
            ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk_qnx/hbre/libfusa/diaglib/include
    )
    else()
    message("OUTPUT_DIR ENV is $ENV{OUTPUT_DIR}")
    set(HR_SDK_LIBS
        $ENV{OUTPUT_DIR}/hbrootfs/usr/lib/libdiaglib.so
        $ENV{OUTPUT_DIR}/hbrootfs/usr/lib/libalog.so)
    target_include_directories(${PROJECT_NAME}
        PRIVATE
            ${ROOT_PROJECT_PATH}/chipcode/j6e_sdk/hbre/libfusa/diaglib/include
    )
    endif()
    list(APPEND AP_LIB_LIST ${HR_SDK_LIBS})
endif()


# ORIN 
if (DEFINED RB_ADCC_INSTALL_PATH)
    set(NV_SDK_DIR ${ROOT_PROJECT_PATH}/chipcode/driveos/safety/drive-qnx-safety)
    set(NV_EPL_DIR ${ROOT_PROJECT_PATH}/chipcode/driveos/safety/drive-qnx-safety/auto-safety/ccplex_sf/SafetyServices)
    target_link_options(${PROJECT_NAME} PUBLIC "-Wl,-rpath-link,${NV_SDK_DIR}/lib-target")
    target_link_options(${PROJECT_NAME} PUBLIC "-Wl,-rpath-link,${NV_SDK_DIR}/nvidia-bsp/aarch64le/usr/lib")
    target_link_directories(
        ${PROJECT_NAME}
        PUBLIC
        "${NV_SDK_DIR}/lib-target"
        "${NV_SDK_DIR}/nvidia-bsp/aarch64le/usr/lib"
    )
    target_include_directories(${PROJECT_NAME}
        PRIVATE
            ${NV_SDK_DIR}/include
            ${NV_EPL_DIR}
    )
    list(APPEND AP_LIB_LIST NvEpl)
endif()

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        ${VSOMEIP_LIBRARIES}
    PRIVATE
        ${AP_LIB_LIST}
        inc
)

#install the binary
# orin
if (DEFINED RB_ADCC_INSTALL_PATH)
install(TARGETS Exe_EincServer RUNTIME DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/einc/bin)
install(FILES exe/config/Jetour/einc_config.json DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/einc/etc/inc_cfg)
else()
# J6X
install(TARGETS Exe_EincServer RUNTIME DESTINATION /opt/app/einc/bin)


message(STATUS "RB_CUSTOMER_NAME is ${RB_CUSTOMER_NAME}.")
if($ENV{RB_CUSTOMER_NAME} STREQUAL "jetour_qnx")
    message(STATUS "The project name is 'Jetour'.")
    install(FILES exe/config/Jetour/einc_config.json DESTINATION /opt/app/einc/etc/inc_cfg)
elseif($ENV{RB_CUSTOMER_NAME} STREQUAL "zeekr_qnx")
    message(STATUS "The project name is 'Zeekr'.")
    install(FILES exe/config/Zeekr/einc_config.json DESTINATION /opt/app/einc/etc/inc_cfg)
else()
    message(STATUS "Default project name is 'Jetour'.")
    install(FILES exe/config/Jetour/einc_config.json DESTINATION /opt/app/einc/etc/inc_cfg)
endif()

endif()
