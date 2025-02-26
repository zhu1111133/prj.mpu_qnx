
add_library(pipc_pimp INTERFACE)

target_include_directories(pipc_pimp
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_pimp
  INTERFACE
    pipc_e2e
    pipc_shmem
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
