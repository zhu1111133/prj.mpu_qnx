
add_library(com_utils OBJECT
    Logger.cpp
    ThreadPool.cpp
)

target_include_directories(com_utils
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_utils
    PUBLIC
        log-framework-if
        pipc_logger
)

# Make the pipc sources available (e.g. Semaphore), but suppress building pipc
target_link_include_directories(com_utils pipc)

# Header file installation. TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com/ COMPONENT lib.dev)
