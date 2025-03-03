add_library (launcher
        src/Launcher.cpp)

add_library (PRD::LAUNCHER ALIAS launcher)

target_link_libraries(launcher
    PRD::APL
    PRD::NODE_PARSER
    PRD::SHUTDOWN_HANDLER)

target_include_directories(launcher PUBLIC ./inc/)
target_include_directories(launcher PRIVATE .)
