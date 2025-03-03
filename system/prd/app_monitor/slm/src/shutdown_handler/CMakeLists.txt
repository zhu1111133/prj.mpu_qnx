add_library(shutdown_handler
    src/ShutdownHandler.cpp)

target_link_libraries(shutdown_handler
    PRD::UTILS
    PRD::LOG)

target_include_directories(shutdown_handler PUBLIC  
    ./inc)

target_include_directories(shutdown_handler PRIVATE 
    ./src)

add_library (PRD::SHUTDOWN_HANDLER ALIAS shutdown_handler)