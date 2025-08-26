
add_library(com_config OBJECT
    InstanceSpecCfg.cpp
)

target_include_directories(com_config
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_config
    PUBLIC
        ara_com
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
