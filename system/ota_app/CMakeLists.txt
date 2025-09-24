cmake_minimum_required(VERSION 3.13)
project(ota_app)

find_package(exm-executionclient-lib REQUIRED)

add_subdirectory(src/app/otaclient/Executable/)
add_subdirectory(src/app/Ucm/Executable/)
add_subdirectory(src/app/Ucmm/Executable/)
