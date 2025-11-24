# **************************************************************
# *                                                            *
# *    Bosch Global Software Technologies Company Limited      *
# *                                                            *
# *            Nguyen Huu Nghia (MS/EDS12-XC)                  *
# *                                                            *
# **************************************************************

cmake_minimum_required(VERSION 3.16)
project(ota_app_tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(BEFORE
    # ${CMAKE_CURRENT_SOURCE_DIR}/mocks
    # ${CMAKE_CURRENT_SOURCE_DIR}/../src/utils/type
)

find_package(GTest REQUIRED)

# add_subdirectory(common)
add_subdirectory(otaclient)
# add_subdirectory(Ucm)
# add_subdirectory(Ucmm)

enable_testing()
