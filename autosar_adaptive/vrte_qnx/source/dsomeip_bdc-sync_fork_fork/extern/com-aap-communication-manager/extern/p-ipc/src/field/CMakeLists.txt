
add_library(pipc_field INTERFACE)

target_include_directories(pipc_field
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_field
  INTERFACE
    pipc_pub_sub
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
