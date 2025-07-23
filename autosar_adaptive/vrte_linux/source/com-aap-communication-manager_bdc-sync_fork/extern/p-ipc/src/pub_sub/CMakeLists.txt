
add_library(pipc_pub_sub INTERFACE)

target_include_directories(pipc_pub_sub
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
