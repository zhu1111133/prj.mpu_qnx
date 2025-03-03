
add_library(pipc_psx INTERFACE)

target_include_directories(pipc_psx
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
