add_library(service_deployment INTERFACE)

target_include_directories(service_deployment INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(serializer
    INTERFACE
        ara_com
        com_config
        com_e2e
        com_s2s
)

# Header file installation. TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
