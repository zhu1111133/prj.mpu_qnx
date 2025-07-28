cmake_minimum_required(VERSION 3.15)
set(EXEC_NAME SecOCAuthenticate_UT)

add_executable(
  ${EXEC_NAME}
  ${CMAKE_CURRENT_SOURCE_DIR}/SecOCAuthenticate_UT.cpp
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/secoc/SecOCAuthenticate.cpp
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/secoc/SecOCHelper.cpp
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte/secoc/SecOCUtils.cpp
  )

  target_include_directories(${EXEC_NAME} 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonMocks/
    ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonStubs/
    ${CMAKE_SOURCE_DIR}/include/
    ${CMAKE_SOURCE_DIR}/source/bosch/vrte
)

target_compile_definitions(${EXEC_NAME} PUBLIC __UT__)

message(STATUS "ut ARACRYPTO_INCLUDE_DIRS=${ARACRYPTO_INCLUDE_DIRS}")

target_link_libraries(${EXEC_NAME} 
    PRIVATE    
    ${FVM_STUB_LIBRARIES} 
    GTest::gtest_main 
    GTest::gmock_main 
    ${LOG_FRAMEWORK_IF_LIBRARIES}
)

install(TARGETS ${EXEC_NAME} DESTINATION share/test/bin)