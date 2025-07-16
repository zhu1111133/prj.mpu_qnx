###################### Logging wrapper ######################

add_library(someip_log OBJECT
    someip_log.cpp
)

target_link_libraries(someip_log
    PUBLIC
        log-framework-if
)

target_include_directories(someip_log 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Header file installation. TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com/ COMPONENT lib.dev)
