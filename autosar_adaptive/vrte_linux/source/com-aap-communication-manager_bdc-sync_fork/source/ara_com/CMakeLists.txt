
add_library(ara_com OBJECT
    InstanceIdentifier.cpp
    runtime.cpp
)

target_include_directories(ara_com
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ara_com PUBLIC
    pipc
    core-types
)

# Workaround to not link against the log libraries in ara_com
# TODO: Have logger in a separate component
target_link_include_directories(ara_com com_utils)

# Install main ara_com headers, for lib.dev
# TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/ COMPONENT lib.dev)
