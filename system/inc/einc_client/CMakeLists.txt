cmake_minimum_required(VERSION 3.0.0)
project(einctest VERSION 1.0.0)

# import ara::com
find_package(com-communication-manager)
include_directories(${com-communication-manager_INCLUDE_DIRS})
link_directories(${com-communication-manager_LIBRARY_DIRS})
list(APPEND AP_LIB_LIST ${com-communication-manager_LIBRARIES})
message(STATUS "com-communication-manager_INCLUDE_DIRS=${com-communication-manager_INCLUDE_DIRS}")

############################### Proxy / Skeleton Generation ###########################

if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")

set(ARXML_FILES ${Vrte_cfg_path}/executable/einc_app/einc_server_component.arxml
                ${Com_interface_path}/einc_interface.arxml
                # ${ROOT_PROJECT_PATH}/com/vrte/interfaces/SWTestInject.arxml
                )

elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")

set(ARXML_FILES ${Vrte_cfg_path}/executable/einc_app/einc_server_component.arxml
                ${Com_interface_path}/einc_interface.arxml
                ${Com_interface_path}/SWTestInject.arxml)
endif()

#generate C++ src files from ARXML files
include(vrteb_fs_cli)

set(PROXY_LIB_OF_INC_CLIENT PROXY_LIB_OF_INC_CLIENT)
message("CMAKE_BINARY_DIR : ${CMAKE_BINARY_DIR}")
vrteb_generate_comapi(
    SERVICE com.bosch.wave3.einc.eincinterface
    OUTDIR ${CMAKE_BINARY_DIR}/../gen
    PROXY_LIB ${PROXY_LIB_OF_INC_CLIENT}
    ARXML ${ARXML_FILES}
)

add_executable(${PROJECT_NAME} exe/einc_client_main.cpp
                           ../common/src/einc_config.cpp
                           ../common/src/einc_log.cpp
                           src/einc_client_handler.cpp
                           src/einc_test_case.cpp
                           src/einc_test_loopback_handler.cpp)

# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${com-communication-manager_INCLUDE_DIRS}
    PRIVATE
        ${CMAKE_BINARY_DIR}/../gen
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/inc
        ${CMAKE_CURRENT_SOURCE_DIR}/../protocol/include
)

link_directories(${CMAKE_BINARY_DIR}/../gen)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        ${com-communication-manager_LIBRARIES}
    PRIVATE
        ${PROXY_LIB_OF_INC_CLIENT}
)



if (DEFINED RB_ADCC_INSTALL_PATH)
install(TARGETS einctest RUNTIME DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/einc/bin)
else()
install(TARGETS einctest RUNTIME DESTINATION /opt/app/einc/bin)
endif()