include(${CONTEXT_DIR}/xml2.cmake)

add_library(xml_parser STATIC 
    src/XmlParser.cpp
    src/PrdEntityXmlParser.cpp
    src/PrdNodeHandlerHelper.cpp
    src/PrdEntityXmlParserHelper.cpp
    src/xml2_proxy/Xml2ProxyImpl.cpp
    src/xml2_proxy/Xml2ProxyFactory.cpp)

target_link_libraries(xml_parser PUBLIC PRD::LOG)

target_link_libraries(xml_parser PUBLIC PRD::XML2)

target_include_directories(xml_parser PUBLIC 
    ./include
    ${COMMON_DIR})

add_library(PRD::XML_PARSER ALIAS xml_parser)