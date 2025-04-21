cmake_minimum_required(VERSION 3.0.0)

set(PROJECT_NAME "hbmdecrypt_testsample")

set(SOURCES
    hbmdecrypt_sample.cpp
)

link_directories($ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/ $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    crypto
    hbmdecrypt
    PRIVATE
)

target_include_directories(${PROJECT_NAME} 
    PRIVATE
        ../inc
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/
        $ENV{OUTPUT_HBROOTFS_DIR}/../target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/
)

#install the binary
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/hbmdecrypt_sample/bin)