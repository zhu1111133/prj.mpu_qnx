add_library(binding_pipc INTERFACE)

target_include_directories(binding_pipc
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(binding_pipc INTERFACE
    binding
    com_e2e
    serializer
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
