add_library (apl
        src/Operation.cpp
        src/ApplicationInstance.cpp
        src/ApplicationLauncher.cpp
        src/Timeout.cpp
        src/factory/ApplicationInstanceFactory.cpp)

add_library (PRD::APL ALIAS apl)

target_link_libraries(apl 
    PRD::NODE_PARSER
    PRD::FDBUS)

target_include_directories(apl PUBLIC ./inc/)
target_include_directories(apl PRIVATE .)
