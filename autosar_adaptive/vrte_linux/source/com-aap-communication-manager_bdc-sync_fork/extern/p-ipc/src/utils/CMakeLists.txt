
add_library(pipc_utils INTERFACE)

target_include_directories(pipc_utils
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_utils
  INTERFACE
    pipc_psx
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
