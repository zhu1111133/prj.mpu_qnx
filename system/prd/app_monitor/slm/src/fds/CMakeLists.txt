add_library(fds
    src/ProcessFd.cpp)

add_library (PRD::FDS ALIAS fds)

target_link_libraries(fds PRD::NODE_PARSER)

target_include_directories(fds PUBLIC
    ./inc/)
    
target_include_directories(fds PRIVATE .)
