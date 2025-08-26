
add_library(com_sd OBJECT
    Client.cpp
    FindServiceDispatcher.cpp
    GatewayClient.cpp
    Runtime.cpp
    Server.cpp
    ServiceHandleFilter.cpp
)

target_include_directories(com_sd
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_sd
    PUBLIC
        ara_com
        com_config
        com_utils
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
