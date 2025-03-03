cmake_minimum_required(VERSION 3.15)
set(EXEC_NAME SecOCHelper_UT)

add_executable(
  ${EXEC_NAME}
  ${CMAKE_CURRENT_SOURCE_DIR}/SecOCHelper_UT.cpp
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/secoc/SecOCHelper.cpp
  )

  target_include_directories(${EXEC_NAME} PRIVATE 
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/secoc
  ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonMocks/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonStubs/
  ${CMAKE_SOURCE_DIR}/source/
  ${CRYPTO_INCLUDE_DIRS} 
      PUBLIC
  ${CMAKE_SOURCE_DIR}/include/
  )

message(STATUS "ut CRYPTO_INCLUDE_DIRS=${CRYPTO_INCLUDE_DIRS}")

target_link_libraries(${EXEC_NAME} PRIVATE ${FVM_STUB_LIBRARIES}
                                           GTest::gtest_main GTest::gmock_main)

install(TARGETS ${EXEC_NAME} DESTINATION share/test/bin)
