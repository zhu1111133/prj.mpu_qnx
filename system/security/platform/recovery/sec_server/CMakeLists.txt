cmake_minimum_required(VERSION 3.0.0)

set(PROJECT_NAME "sec_server")

add_executable(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sec_server.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sec_log.cpp)

link_directories($ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/)


target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra -Wno-interference-size -Wno-conversion)

target_link_libraries(${PROJECT_NAME} PRIVATE slog2 socket)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        include
        $ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/usr/include/
)

install(TARGETS ${PROJECT_NAME} DESTINATION usr/bin/)
