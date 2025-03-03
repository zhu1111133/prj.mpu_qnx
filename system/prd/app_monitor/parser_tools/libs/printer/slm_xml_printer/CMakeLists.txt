set(SLM_XML_PRINTER slm_xml_printer)

add_library(${SLM_XML_PRINTER}
    SLMXmlPrinter.cpp)

target_include_directories(${SLM_XML_PRINTER} PUBLIC
    ./)

target_link_libraries(${SLM_XML_PRINTER} PUBLIC
    PRD_TOOL::XML_PRINTER)

add_library(PRD_TOOL::SLM_XML_PRINTER ALIAS ${SLM_XML_PRINTER})