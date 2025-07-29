
add_library(pipc_rpc INTERFACE)

target_include_directories(pipc_rpc
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_rpc
  INTERFACE
    pipc_rte
    pipc_loan
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
