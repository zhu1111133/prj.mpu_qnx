cmake_minimum_required(VERSION 2.8.11)

#set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake" ${CMAKE_MODULE_PATH})
#include(gcc)

project(utility)

set(CMAKE_CXX_STANDARD 11)

#find_package(GTest REQUIRED)
#include_directories("./include")


set(GTEST googletest_baremetal/)
#include_directories("./include" "../${GTEST}/gtest/googletest/include/" "${GTEST}/ext/include/")
include_directories(include)
#link_directories("../build/_build_/googletest_baremetal/")

#set(GTEST googletest)
#include_directories("./include" "${GTEST}/googletest/include/")
#link_directories("build/gtest/googlemock/gtest/")


add_library(${CMAKE_PROJECT_NAME}_lib src/utility.cpp)

add_executable(unit_test test/unit_test.cpp)
target_link_libraries(unit_test  ${CMAKE_PROJECT_NAME}_lib gtest gtest_main pthread)# regex)
#target_link_libraries(unit_test ${CMAKE_PROJECT_NAME}_lib gtest gtest_main pthread)
#target_link_libraries(unit_test ${CMAKE_PROJECT_NAME}_lib GTest::GTest GTest::gtest_main pthread)

add_executable(error_unit_test test/error_unit_test.cpp)
target_link_libraries(error_unit_test ${CMAKE_PROJECT_NAME}_lib gtest gtest_main pthread)# regex)
#target_link_libraries(error_unit_test ${CMAKE_PROJECT_NAME}_lib gtest gtest_main pthread)
#target_link_libraries(error_unit_test ${CMAKE_PROJECT_NAME}_lib GTest::GTest GTest::gtest_main pthread)a

install(TARGETS unit_test
	RUNTIME DESTINATION ${UT_DIR}/coco_demo/)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
	DESTINATION ${UT_DIR}/coco_demo/
        FILES_MATCHING
        PATTERN "*.csmes"
       )

install(TARGETS error_unit_test
	RUNTIME DESTINATION ${UT_DIR}/coco_demo/)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/
	DESTINATION ${UT_DIR}/coco_demo/
        FILES_MATCHING
        PATTERN "*.csmes"
       )

