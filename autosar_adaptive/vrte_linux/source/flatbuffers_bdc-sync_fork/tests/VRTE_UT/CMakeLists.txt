# @copyright 2022 Robert Bosch GmbH. All rights reserved.

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -fprofile-dir=.")

include_directories(mocks)

add_subdirectory(UtTest)
