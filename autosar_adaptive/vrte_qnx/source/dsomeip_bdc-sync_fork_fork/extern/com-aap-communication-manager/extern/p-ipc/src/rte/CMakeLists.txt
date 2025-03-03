
add_library(pipc_rte OBJECT EXCLUDE_FROM_ALL
  StandaloneRuntime.cpp  
)

target_include_directories(pipc_rte
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/pipc/rte>
)

target_link_libraries(pipc_rte
  pipc_network
  pipc_transport
  pipc_session
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
