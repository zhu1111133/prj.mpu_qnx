set(PRD_JSON_PRINTER prd_json_printer)

add_library(${PRD_JSON_PRINTER}
    JsonPrinter.cpp
    JsonPrdPrinter.cpp)

target_include_directories(${PRD_JSON_PRINTER} PUBLIC
    ./)

target_link_libraries(${PRD_JSON_PRINTER} PRD_TOOL::BASE_PRINTER)

add_library(PRD_TOOL::PRD_JSON_PRINTER ALIAS ${PRD_JSON_PRINTER})