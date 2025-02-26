add_library(pipc_linux OBJECT EXCLUDE_FROM_ALL
    NetlinkSocket.cpp
    Socket.cpp
    UdsConnection.cpp
    UdsListener.cpp
)

target_include_directories(pipc_linux
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(pipc_linux
    pipc_psx
)

# Linux uses GNU extensions, we can't be pedantic
target_compile_options(pipc_linux PRIVATE "-Wno-pedantic")

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
