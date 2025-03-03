cmake_minimum_required(VERSION 3.0.0)
set(PROJECT_NAME "Recover_tool_verify")
set(SOURCES
    src/main.cpp
    src/sign_verify.cpp
)
link_directories($ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/)

add_executable(${PROJECT_NAME}  src/main.cpp src/sign_verify.cpp)
target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra  -Wno-interference-size  -Wno-conversion)
target_link_libraries(${PROJECT_NAME}
    PUBLIC
    crypto
    PRIVATE
)
    target_include_directories(${PROJECT_NAME}
    PRIVATE
       include
       $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/
       )
    #install the binary
    vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/recovery_tool_signature_verify/bin)
    install(TARGETS ${PROJECT_NAME}  DESTINATION ${C_CHAIN_OUTPUT_DIR}/bin)



