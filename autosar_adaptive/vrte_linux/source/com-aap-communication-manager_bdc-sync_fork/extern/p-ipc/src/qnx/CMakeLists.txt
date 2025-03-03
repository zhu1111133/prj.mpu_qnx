
add_library(pipc_qnx OBJECT EXCLUDE_FROM_ALL
  Channel.cpp
  Connection.cpp
)

target_include_directories(pipc_qnx
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

# Workaround for clangd parser issues with QNX,
# as long as we can't make clangd recognize qcc's options directly
target_include_directories(pipc_qnx
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../linux/include>
)

target_link_libraries(pipc_qnx
    pipc_psx
)

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
