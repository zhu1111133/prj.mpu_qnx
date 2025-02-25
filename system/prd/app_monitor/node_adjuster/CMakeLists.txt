add_library(node_adjuster STATIC 
    src/NodeDepAdjuster.cpp
    src/NodeChecker.cpp)

target_link_libraries(node_adjuster PRIVATE PRD::LOG)

target_include_directories(node_adjuster PUBLIC
    ./include
    ${COMMON_DIR})

add_library(PRD::NODE_ADJUSTER ALIAS node_adjuster)