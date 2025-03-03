set(PRD_XML_PRINTER prd_xml_printer)

add_library(${PRD_XML_PRINTER}
    InnerXmlPrinter.cpp)

target_include_directories(${PRD_XML_PRINTER} PUBLIC
    ./)

target_link_libraries(${PRD_XML_PRINTER}
    PRD_TOOL::XML_PRINTER
    PRD_TOOL::PRD_XML_PARSER)

add_library(PRD_TOOL::PRD_XML_PRINTER ALIAS ${PRD_XML_PRINTER})