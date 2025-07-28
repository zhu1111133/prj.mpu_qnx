set(APP_NAME GTestMain)

message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

add_library(${APP_NAME} OBJECT main.cpp)
add_dependencies(qt ${APP_NAME})

target_include_directories(
  ${APP_NAME}
  PUBLIC
  ${CMAKE_SOURCE_DIR}/source/crypto_api/inc/util/
)

target_link_libraries(${APP_NAME} PUBLIC GTest::gtest)
