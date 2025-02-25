add_library (node_parser
    ./src/node.cpp
    ./src/PrdCfgUtils.cpp
    ./src/GetOptHelper.cpp)

set_target_properties(node_parser PROPERTIES POSITION_INDEPENDENT_CODE True)

add_library (PRD::NODE_PARSER ALIAS node_parser)

target_link_libraries(node_parser
    PRD::UTILS
    PRD::LOG
    PRD::PRD_NODE_PARSER
    PRD::NODE_ADJUSTER)

target_include_directories(node_parser PUBLIC 
    ./inc/
    ${COMMON_DIR})

add_subdirectory(src/prd_node_parser)
