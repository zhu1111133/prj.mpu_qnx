
add_library(pipc_session INTERFACE)

target_include_directories(pipc_session
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
