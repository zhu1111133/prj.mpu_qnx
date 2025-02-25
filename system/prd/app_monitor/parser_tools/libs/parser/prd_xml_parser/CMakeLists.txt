set(PRD_XML_PARSER prd_xml_parser)

add_library(${PRD_XML_PARSER}
    InnerXmlPatcher.cpp
    Slm2InnerXmlParser.cpp
    ${OEM_CONFIGURATION_PRD_DIR}/monitored_services.cpp)

target_include_directories(${PRD_XML_PARSER} PUBLIC
    ./)

target_link_libraries(${PRD_XML_PARSER} PUBLIC
    PRD_TOOL::XML_PARSER_TOOL
    PRD::LOG)

add_library(PRD_TOOL::PRD_XML_PARSER ALIAS ${PRD_XML_PARSER})