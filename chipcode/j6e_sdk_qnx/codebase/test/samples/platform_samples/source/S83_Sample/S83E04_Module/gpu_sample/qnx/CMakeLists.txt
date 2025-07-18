cmake_minimum_required(VERSION 3.17.2)

project(gpu_sample)

# Add include path
include_directories($ENV{HR_TOP_DIR}/hbre/libhbmem/inc
                    $ENV{HR_TOP_DIR}/hbre/camsys/include
                    $ENV{HR_TOP_DIR}/hbre/camsys/libcam/include
                    $ENV{HR_TOP_DIR}/hbre/camsys/libvio/include
                    $ENV{HR_TOP_DIR}/hbre/camsys/libvpf/include
                    $ENV{HR_TOP_DIR}/hbre/libdisp/inc
		    $ENV{QNX_TARGET}/usr/include
                    $ENV{SRC_INSTALL_DIR}/../usr/include
                    src/common
                    src/gles/common
                    thirdparty/include)
# Add lib search path
link_directories($ENV{QNX_TARGET}/aarch64le/lib/
                 $ENV{QNX_TARGET}/aarch64le/usr/lib/
                 $ENV{SRC_INSTALL_DIR}/lib/
                 $ENV{SRC_INSTALL_DIR}/usr/lib/)

# Generate static libs
add_subdirectory(src/common)
add_subdirectory(src/gles/common)

# Generate sample bin files
# 1. gles
add_subdirectory(src/gles/buf_import)
add_subdirectory(src/gles/stitch_4v_3m_instanced_draw)
