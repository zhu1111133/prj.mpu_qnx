add_library(pipc_linux OBJECT EXCLUDE_FROM_ALL
    SocketBase.cpp
    UdsConnection.cpp
    UdsListener.cpp
)

target_include_directories(pipc_linux
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(pipc_linux
    pipc_utils
    pipc_logger
)

# Linux uses GNU extensions, we can't be pedantic
target_compile_options(pipc_linux PRIVATE "-Wno-pedantic")

install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
