cmake_minimum_required(VERSION 3.13)
project(keyinjectionapp LANGUAGES CXX)
set(COMPONENT_NAME keyinjectionapp)

add_subdirectory(lib)
add_subdirectory(app)

set_target_properties(${COMPONENT_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${COMPONENT_NAME}.map")


















