message(STATUS "########################################################################")
message(STATUS "#          This project for keyinjection                                 # ")
message(STATUS "########################################################################")

cmake_minimum_required(VERSION 3.13)
project(keyinjectionapp LANGUAGES CXX)
set(COMPONENT_NAME keyinjectionapp)

add_subdirectory(lib)
add_subdirectory(app)

# Unit tests – only included when the project-level unit-test switch is on
if(ENABLE_UNIT_TEST OR BUILD_TESTING)
    add_subdirectory(lib/test)
endif()


















