
# TODO:
# Header installation still unclear, may work with CMake PUBLIC_HEADER property of targets
# But this means mentioning each header individually.

add_library(serializer INTERFACE)

target_include_directories(serializer INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Header file installation. TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
