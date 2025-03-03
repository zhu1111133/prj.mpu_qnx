set(EXECUTABLE xml2json)

add_executable(${EXECUTABLE} xml2json.cpp)

target_link_libraries(${EXECUTABLE}
    PRD::LOG
    PRD::XML_PARSER
    PRD_TOOL::PRD_JSON_PRINTER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
