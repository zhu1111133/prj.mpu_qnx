cmake_minimum_required(VERSION 3.15)
set(EXEC_NAME SecOCLogger_UT)

add_executable(
  ${EXEC_NAME}
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/logging/SecOCLogger.cpp
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/CommonStubs/LoggerStub.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/SecOCLogger_UT.cpp
  )

  target_include_directories(${EXEC_NAME} 
  PRIVATE 
  ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonMocks/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonStubs/
  ${CMAKE_SOURCE_DIR}/include/
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte
)


message(STATUS "ut CRYPTO_INCLUDE_DIRS=${CRYPTO_INCLUDE_DIRS}")

target_link_libraries(${EXEC_NAME} GTest::gtest_main GTest::gmock_main)

install(TARGETS ${EXEC_NAME} DESTINATION share/test/bin)
