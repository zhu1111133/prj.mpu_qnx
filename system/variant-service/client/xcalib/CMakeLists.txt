# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

add_executable(xcalib_cli xcalib_cli.cpp)

set(INTERFACES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../w3-up1-pub-interface/)
add_definitions(-DVFC_ENABLE_FLOAT64_TYPE)

target_link_libraries(xcalib_cli
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
        ${CMAKE_CURRENT_LIST_DIR}/../../client/trans_helper/lib/libtrans_helper.so
        ${CMAKE_CURRENT_LIST_DIR}/../../client/trans_helper/lib/libopencv_core.so
)

target_include_directories(xcalib_cli
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${PROJ_ROOT}/../com/CEL/Component/_inc
        ${CMAKE_CURRENT_LIST_DIR}/../../client/vfc_include
        ${CMAKE_CURRENT_LIST_DIR}/../../client
        ${CMAKE_CURRENT_LIST_DIR}/../../client/trans_helper/include
        # ${CMAKE_CURRENT_SOURCE_DIR}/../../../../driveos/qnx_sdp71/target/qnx7/usr/include/eigen3/
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../../chipcode/j6e_sdk/test/samples/platform_samples/source/S83_Sample/S83E05_APA/11v_sample/J6/include/third_party/
        ${INTERFACES_DIR}/pub_calib/include/calibration
        ${INTERFACES_DIR}/pub_ara_com_gw/include/ara_com_gw
        ${INTERFACES_DIR}/pub_sensor_abst/include
        ${INTERFACES_DIR}/pub_degrade/include/common
        ${INTERFACES_DIR}/pub_degrade/include/calibration
)

# create an executable which uses the generated static libraries above.
#install the binary

vrteb_strip_debug(TARGET_NAME xcalib_cli INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/variantServer/bin)
install(FILES ${CMAKE_CURRENT_LIST_DIR}/../trans_helper/lib/libtrans_helper.so.j6e-0.1.9-linux_arm DESTINATION /${INSTALL_PATH}/opt/app/variantServer/bin)

