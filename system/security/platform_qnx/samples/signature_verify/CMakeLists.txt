cmake_minimum_required(VERSION 3.0.0)
set(INSTALL_PATH ".")

set(EXE_APP_NAME "rsaverify")
set(PROJECT_NAME ${EXE_APP_NAME})


project(${PROJECT_NAME} VERSION 1.0.0)

link_directories($ENV{HR_TOP_DIR}/install/aarch64le/lib/ $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/ $ENV{HR_TOP_DIR}/../../autosar_adaptive/vrte_linux/prebuilds/aarch64/target/vrte/lib/)

add_executable(${PROJECT_NAME} src/main.cpp)


target_link_libraries(${PROJECT_NAME}
    PUBLIC
    crypto
    hsm_crypto
    secure_storage
    teec
    alog
    PRIVATE
    ${LOG_LIBRARIES}
)

# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file
target_include_directories(${PROJECT_NAME} 
    PRIVATE
        $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/
        $ENV{HR_TOP_DIR}/install/usr/include/
)

#install the binary
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/secm/bin)
