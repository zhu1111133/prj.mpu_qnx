cmake_minimum_required(VERSION 3.15)

set(EXEC_NAME FVMImpl_UT)

add_executable(
  ${EXEC_NAME}
  ${CMAKE_CURRENT_SOURCE_DIR}/FVMImpl_UT.cpp
)

target_compile_definitions(${EXEC_NAME} PUBLIC __UT__)

target_include_directories(${EXEC_NAME}
  PUBLIC
  ${CMAKE_SOURCE_DIR}/include/
)

target_link_libraries(${EXEC_NAME} PRIVATE ${FVM_DUMMY_LIB} GTest::gtest_main
                                          GTest::gmock_main)

install(TARGETS ${EXEC_NAME} DESTINATION share/test/bin)
