set(EXECUTABLE fix_prd_xml)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")


add_executable(${EXECUTABLE}
    fix_prd_xml.cpp)

target_link_libraries(${EXECUTABLE} PUBLIC
    PRD_TOOL::GetOptHelper
    PRD_TOOL::PRD_XML_PARSER
    PRD_TOOL::PRD_XML_PRINTER    
    PRD_TOOL::SLM_XML_PRINTER
    PRD_TOOL::SLM_XML_PARSER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
