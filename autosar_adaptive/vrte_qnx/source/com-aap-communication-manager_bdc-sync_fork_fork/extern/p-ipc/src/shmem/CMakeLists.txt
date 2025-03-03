
add_library(pipc_shmem INTERFACE)

target_include_directories(pipc_shmem
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_shmem
  INTERFACE
    pipc_utils
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
