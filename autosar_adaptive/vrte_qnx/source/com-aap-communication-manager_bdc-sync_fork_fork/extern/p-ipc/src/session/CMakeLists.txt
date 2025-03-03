
add_library(pipc_session INTERFACE)

target_include_directories(pipc_session
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_session
  INTERFACE
    pipc_protocol
    pipc_network # TODO: Session should not depend on network layer
    pipc_transport # TODO: Protocol should not depend on transport layer
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
