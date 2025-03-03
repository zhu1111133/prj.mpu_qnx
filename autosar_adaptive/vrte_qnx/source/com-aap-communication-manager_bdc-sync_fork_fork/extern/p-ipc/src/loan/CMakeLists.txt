
add_library(pipc_loan INTERFACE)

target_include_directories(pipc_loan
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_loan
  INTERFACE
    pipc_queue
    pipc_shmem
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
