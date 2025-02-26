add_library(binding OBJECT
    MethodQueue.cpp
    SomeipHeaderGen.cpp
)

target_include_directories(binding 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(binding PUBLIC
    ara_com
    com_config
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
