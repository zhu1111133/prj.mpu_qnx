set(BASE_PRINTER base_printer)

add_library(${BASE_PRINTER}
    printer.cpp
    PrdPrinter.cpp)

target_include_directories(${BASE_PRINTER} PUBLIC
    ./
    ${LIBS_DIR}/include)

target_link_libraries(${BASE_PRINTER} PRD::XML_PARSER)

add_library(PRD_TOOL::BASE_PRINTER ALIAS ${BASE_PRINTER})