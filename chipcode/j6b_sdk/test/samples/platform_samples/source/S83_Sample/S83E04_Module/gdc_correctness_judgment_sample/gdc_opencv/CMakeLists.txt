cmake_minimum_required(VERSION 3.16)
project(gdc_opencv)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

# lib
link_directories(
    ${CMAKE_SOURCE_DIR}/lib/
    ${CMAKE_SOURCE_DIR}/lib/opencv/
)

# include
include_directories(
    ${CMAKE_SOURCE_DIR}/lib/opencv/include
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

set(OpenCV_LIBS opencv_world)

SET(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
SET(CMAKE_INSTALL_RPATH "$ORIGIN/lib")

file(GLOB_RECURSE SOURCES "./*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS} pthread)