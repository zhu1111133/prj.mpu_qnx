
add_library(com_s2s OBJECT
    s2s_e2e_factory.cpp
    s2s_log.cpp
    s2s_translation.cpp
    s2s_utils.cpp
    s2s_validation.cpp
)

target_include_directories(com_s2s
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_s2s
    PUBLIC
        com_e2e
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
