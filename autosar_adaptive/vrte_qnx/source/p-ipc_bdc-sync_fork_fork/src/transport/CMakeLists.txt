
add_library(pipc_transport OBJECT EXCLUDE_FROM_ALL
  Runtime.cpp
)

target_include_directories(pipc_transport
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/pipc/transport>
)

target_link_libraries(pipc_transport
  PUBLIC
    pipc_network # TODO: Transport should not depend on network layer
    pipc_protocol
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
