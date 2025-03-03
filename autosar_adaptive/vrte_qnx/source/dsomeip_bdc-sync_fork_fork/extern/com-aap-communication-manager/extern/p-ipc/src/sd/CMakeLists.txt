
add_library(pipc_sd OBJECT EXCLUDE_FROM_ALL
  Runtime.cpp  
)

target_include_directories(pipc_sd
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/pipc/sd>
)

target_link_libraries(pipc_sd
  pipc_proc_reg
  pipc_rte
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
