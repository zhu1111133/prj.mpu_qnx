set(XML_PARSER_TOOL xml_parser_tool)

add_library(${XML_PARSER_TOOL}
    XmlToolParser.cpp
    Xml2ProxyNs.cpp)

print_variable(LIBS_DIR)
target_include_directories(${XML_PARSER_TOOL} PUBLIC
    ./
    ${LIBS_DIR}/include)

target_link_libraries(${XML_PARSER_TOOL} PUBLIC
    PRD::XML_PARSER)

add_library(PRD_TOOL::XML_PARSER_TOOL ALIAS ${XML_PARSER_TOOL})