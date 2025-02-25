set(XML_PRINTER xml_printer)

add_library(${XML_PRINTER}
    XmlPrinter.cpp)

target_include_directories(${XML_PRINTER} PUBLIC
    ./)

target_link_libraries(${XML_PRINTER} PRD_TOOL::BASE_PRINTER)

add_library(PRD_TOOL::XML_PRINTER ALIAS ${XML_PRINTER})