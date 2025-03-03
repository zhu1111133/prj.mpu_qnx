set(SLM_XML_PARSER slm_xml_parser)

add_library(${SLM_XML_PARSER}
    SLMXmlPatcher.cpp
    SLMXmlParser.cpp)

target_include_directories(${SLM_XML_PARSER} PUBLIC
    ./)

target_link_libraries(${SLM_XML_PARSER} PUBLIC
    PRD_TOOL::XML_PARSER_TOOL)

add_library(PRD_TOOL::SLM_XML_PARSER ALIAS ${SLM_XML_PARSER})
