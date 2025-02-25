set(EXECUTABLE print_prd_node)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")


add_executable(${EXECUTABLE}
    print_prd_node.cpp)

target_link_libraries(${EXECUTABLE} PUBLIC
    PRD_TOOL::GetOptHelper
    PRD_TOOL::PRD_XML_PARSER
    PRD_TOOL::PRD_XML_PRINTER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
