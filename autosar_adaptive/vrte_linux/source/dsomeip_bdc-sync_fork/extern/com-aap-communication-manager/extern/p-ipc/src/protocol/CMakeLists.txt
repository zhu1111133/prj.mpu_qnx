
add_library(pipc_protocol INTERFACE)

target_include_directories(pipc_protocol
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_protocol
  INTERFACE
    pipc_utils
    pipc_session # TODO: Protocol should not depend on session layer
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
