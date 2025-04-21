cmake_minimum_required(VERSION 3.0.0)
set(INSTALL_PATH ".")

set(EXE_APP_NAME "fuseoperation")
set(PROJECT_NAME ${EXE_APP_NAME})


project(${PROJECT_NAME} VERSION 1.0.0)

link_directories($ENV{OUTPUT_HBROOTFS_DIR}/usr/lib $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)

add_executable(${PROJECT_NAME} src/main.cpp
                               src/fuse_bank_handle.cpp)


target_link_libraries(${PROJECT_NAME}
    PUBLIC
    autosense
    efuse
    PRIVATE
)

# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file
target_include_directories(${PROJECT_NAME} 
    PRIVATE
        inc
        $ENV{OUTPUT_HBROOTFS_DIR}/include/
)

#install the binary
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)