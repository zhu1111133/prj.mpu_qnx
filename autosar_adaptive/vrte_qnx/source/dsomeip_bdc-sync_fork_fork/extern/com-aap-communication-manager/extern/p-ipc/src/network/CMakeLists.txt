
add_library(pipc_network INTERFACE)

target_include_directories(pipc_network
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_network
  INTERFACE
    pipc_pimp
    pipc_logger
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
