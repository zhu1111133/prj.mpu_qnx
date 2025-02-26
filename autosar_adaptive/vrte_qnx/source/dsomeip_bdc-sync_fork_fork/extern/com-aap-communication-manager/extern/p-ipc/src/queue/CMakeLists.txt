
add_library(pipc_queue INTERFACE)

target_include_directories(pipc_queue
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_queue
  INTERFACE
    pipc_utils
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
