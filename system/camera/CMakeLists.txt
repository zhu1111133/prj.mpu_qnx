cmake_minimum_required(VERSION 3.12)

set(EXE_APP_NAME "Exe_CameraTest")
set(PROJECT_NAME ${EXE_APP_NAME})
project(${PROJECT_NAME} LANGUAGES CXX)

########   FINDING NEEDED VRTE PACKAGES BELOW  #######

# ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

# ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

set(ARXML_FILES
    # Component Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/CameraTest/CameraTest_Component.arxml
    # Executable Specific
    ${RB_CFG_PATH}/j6e_single_machine/executable/CameraTest/Exe_CameraTest_ExecutionManifest.arxml


    ${ROOT_PROJECT_PATH}/com/vrte/interfaces/CameraTest_Interface.arxml
)

### generate C++ src files from ARXML files
include(vrteb_fs_cli)

# trigger generation of skeletons via vrteb module
set(SOFTWARE_COMPONENT_NAME CameraTestService)
vrteb_generate_comapi(
    SERVICE
        com.bosch.wave3.cameratest.cameratestitf

    OUTDIR ${CMAKE_BINARY_DIR}/gen
    PROXY_LIB ${SOFTWARE_COMPONENT_NAME}_proxy_lib
    SKELETON_LIB ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
    ARXML ${ARXML_FILES}
)

file(GLOB ALL_SRC   "${CMAKE_CURRENT_LIST_DIR}/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/camera/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/utils/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/gles/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/log/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/display/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/render/*.cpp"
                    "${CMAKE_CURRENT_LIST_DIR}/service/*.cpp")

include_directories($ENV{OUTPUT_HBROOTFS_DIR}/include/
                    $ENV{OUTPUT_HBROOTFS_DIR}/include/libdrm/
                    $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
                    $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/cjson/
                    $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/cairo/
                    $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/include/
                    $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
                    ${CMAKE_CURRENT_LIST_DIR}
                    wayland
                    camera
                    log
                    render
                    utils
                    display
                    gles
                    freetype/include/freetype2
                    service
                    ${com-communication-manager_INCLUDE_DIRS}
                    ${log-framework-if_INCLUDE_DIRS}
                    ${CMAKE_BINARY_DIR}/gen)

set(WAYLAND_PROTOCOLS_OUT_DIR ${CMAKE_CURRENT_LIST_DIR}/wayland)

add_subdirectory(wayland)

link_directories($ENV{OUTPUT_HBROOTFS_DIR}/usr/lib/ $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)

add_executable(${PROJECT_NAME}  ${ALL_SRC})

target_link_libraries(${EXE_APP_NAME}
    PUBLIC
        xdg_common
        drm
        GLESv2
        EGL
        hbmem
        alog
        gbm
        wayland-client
        wayland-egl
        pthread
        dl
        ffi
        cjson
        gdcbin
        cam
        vpf
        idu
        vio
        freetype
        png
        z
        brotlidec
        brotlicommon
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
    PRIVATE
        ${SOFTWARE_COMPONENT_NAME}_skeleton_lib
    )

add_executable(CameraServiceClientTest
    test/CameraServiceClient.cpp
    test/CameraClient.cpp
    log/logger.cpp)

target_link_libraries(CameraServiceClientTest
    PUBLIC
        xdg_common
        drm
        GLESv2
        EGL
        hbmem
        alog
        gbm
        wayland-client
        wayland-egl
        pthread
        dl
        ffi
        cjson
        gdcbin
        cam
        vpf
        idu
        vio
        freetype
        png
        z
        brotlidec
        brotlicommon
        ${com-communication-manager_LIBRARIES}
        ${LOG_FRAMEWORK_IF_LIBRARIES}
    PRIVATE
        ${SOFTWARE_COMPONENT_NAME}_proxy_lib
)

#install the binary
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/camera/bin)
vrteb_strip_debug(TARGET_NAME CameraServiceClientTest INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/camera/bin)