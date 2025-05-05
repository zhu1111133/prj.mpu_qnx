cmake_minimum_required(VERSION 3.0.0)

set(PROJECT_NAME "RSAPSSVerification")
set(C_CHAIN_OUTPUT_DIR "./")
set(SOURCES
    src/sign_verify.cpp
)

link_directories($ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/)

add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Werror -Wno-interference-size  -Wno-conversion)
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

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib)
vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR ${C_CHAIN_OUTPUT_DIR}/lib)


add_subdirectory(example example)




