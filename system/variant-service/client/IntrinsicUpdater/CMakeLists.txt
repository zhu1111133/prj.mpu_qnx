# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

add_executable(IntrinsicUpdater IntrinsicUpdater.cpp)

set(INTERFACES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../w3-up1-pub-interface/)

target_link_libraries(IntrinsicUpdater
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
        #${CMAKE_CURRENT_LIST_DIR}/../../client/trans_helper/lib/libtrans_helper.so
        ${CMAKE_CURRENT_LIST_DIR}/../../client/update_xxtrinsics/lib/libupdate_xxtrinsics.so
        ${PROJ_ROOT}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte/lib/librb-dlt.so
)

target_include_directories(IntrinsicUpdater
    PRIVATE
        ${com-communication-manager_INCLUDE_DIRS}
        ${log-framework-if_INCLUDE_DIRS}
        ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
        ${PROJ_ROOT}/../com/CEL/Component/_inc
        ${CMAKE_CURRENT_LIST_DIR}/../../client/vfc_include
        ${CMAKE_CURRENT_LIST_DIR}/../../client/trans_helper/include
        ${CMAKE_CURRENT_LIST_DIR}/../../client/update_xxtrinsics/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../../driveos/qnx_sdp71/target/qnx7/usr/include/eigen3/
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../../driveos/qnx_sdp71/target/qnx7/usr/include/OpenCV/4.3.0/
        ${INTERFACES_DIR}/pub_calib/include/calibration
        ${INTERFACES_DIR}/pub_ara_com_gw/include/ara_com_gw
        ${INTERFACES_DIR}/pub_sensor_abst/include
        ${INTERFACES_DIR}/pub_degrade/include/common
        ${INTERFACES_DIR}/pub_degrade/include/calibration
)

# create an executable which uses the generated static libraries above.
#install the binary
if(${WAVE3_VARIANT} STREQUAL "WAVE3.3_P")
add_definitions(-DWAVE3_3P)
vrteb_strip_debug(TARGET_NAME IntrinsicUpdater INSTALL_STRIPPED_DIR /${WAVE3.3_PRIMARY_PATH}/opt/app/variantServer/bin)
install(FILES ${CMAKE_CURRENT_LIST_DIR}/../trans_helper/lib/libtrans_helper.so DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/variantServer/bin)
elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.3_S")
add_definitions(-DWAVE3_3S)
vrteb_strip_debug(TARGET_NAME IntrinsicUpdater INSTALL_STRIPPED_DIR /${WAVE3.3_SECONDARY_PATH}/opt/app/variantServer/bin)
install(FILES ${CMAKE_CURRENT_LIST_DIR}/../trans_helper/lib/libtrans_helper.so DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/variantServer/bin)
elseif(${WAVE3_VARIANT} STREQUAL "WAVE3.2")
add_definitions(-DWAVE3_2)
vrteb_strip_debug(TARGET_NAME IntrinsicUpdater INSTALL_STRIPPED_DIR /${WAVE3.2_PATH}/opt/app/variantServer/bin)
install(FILES ${CMAKE_CURRENT_LIST_DIR}/../trans_helper/lib/libtrans_helper.so DESTINATION /${WAVE3.3_PRIMARY_PATH}/opt/app/variantServer/bin)
endif()
