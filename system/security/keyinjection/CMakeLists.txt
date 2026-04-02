message(STATUS "########################################################################")
message(STATUS "#          This project for keyinjection                                 # ")
message(STATUS "########################################################################")

cmake_minimum_required(VERSION 3.13)
project(keyinjectionapp LANGUAGES CXX)
set(COMPONENT_NAME keyinjectionapp)

add_subdirectory(lib)
add_subdirectory(app)


















