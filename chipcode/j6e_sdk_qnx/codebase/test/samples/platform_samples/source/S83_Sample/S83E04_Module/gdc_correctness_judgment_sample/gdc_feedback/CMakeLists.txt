cmake_minimum_required(VERSION 3.16)
project(gdc_feedback)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

# lib
link_directories(
    $ENV{OUTPUT_HBROOTFS_DIR}/lib
	$ENV{OUTPUT_HBROOTFS_DIR}/usr/lib
	$ENV{DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu
)

# include
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    $ENV{OUTPUT_HBROOTFS_DIR}/../../../hbre/camsys/libvio/include
	$ENV{OUTPUT_HBROOTFS_DIR}/../../../hbre/camsys/libcam/include
	$ENV{OUTPUT_HBROOTFS_DIR}/include
	$ENV{OUTPUT_HBROOTFS_DIR}/include/android
	$ENV{DEPLOY_ROOTFS_DEV_DIR}/include
)

# add c files
file(GLOB_RECURSE SOURCES "./*.c")
add_executable(${PROJECT_NAME} ${SOURCES})
add_compile_definitions(ENABLE_HBPLAYER)

target_link_libraries(${PROJECT_NAME}
    gdcbin vpf cam hbmem c m cjson dl pthread vio alog hbplayer )
