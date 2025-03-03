if (USE_PARSER_FORMAT STREQUAL "FLATBUFFERS")
    set(PARSER_SRC flatbuffers_parser/Parser.cpp)
    set(PARSER_LIB PRD::FLATBUFFERS_PARSER)
elseif (USE_PARSER_FORMAT STREQUAL "XML")
    set(PARSER_SRC xml_parser/Parser.cpp)
    set(PARSER_LIB PRD::XML_PARSER)
else ()
    message(FATAL_ERROR "Invalid format used, USE_PARSER_FORMAT: ${USE_PARSER_FORMAT}")
endif()

add_library (prd_node_parser
    ${PARSER_SRC})

target_link_libraries(prd_node_parser
    ${PARSER_LIB})

target_include_directories(prd_node_parser PUBLIC 
    ./include)

add_library (PRD::PRD_NODE_PARSER ALIAS prd_node_parser)