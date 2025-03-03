
add_library(pipc_e2e INTERFACE)

target_include_directories(pipc_e2e
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
