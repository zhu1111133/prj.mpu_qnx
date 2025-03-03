cmake_minimum_required(VERSION 3.12)
set(C_CHAIN_OUTPUT_DIR "./")
#option(ENABLE_X86 "Enable x86" ON)
#option(ENABLE_AARCH64 "Enable aarch64" ON)
link_directories($ENV{HR_TOP_DIR}/build_tools/Compiler/qnx800/target/qnx/aarch64le/usr/lib/)

if(ENABLE_X86)
add_executable(signature_verify_test_client main.cpp)
target_link_libraries(signature_verify_test_client ${CMAKE_CURRENT_SOURCE_DIR}/../linux_x86_lib/libcrypto.so  ${CMAKE_CURRENT_SOURCE_DIR}/../linux_x86_lib/libRSAPSSVerification_linux-x86.so)
target_include_directories(signature_verify_test_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
else()
add_executable(signature_verify_test_client main.cpp)

target_link_libraries(signature_verify_test_client
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/libRSAPSSVerification.so
)
target_include_directories(signature_verify_test_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
install(TARGETS signature_verify_test_client DESTINATION ${C_CHAIN_OUTPUT_DIR}/bin)
endif()




