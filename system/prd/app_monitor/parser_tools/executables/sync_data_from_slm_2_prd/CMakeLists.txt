set(EXECUTABLE sync_data_from_slm_2_prd)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")


add_executable(${EXECUTABLE}
    sync_data_from_slm_2_prd.cpp)

target_link_libraries(${EXECUTABLE} PUBLIC
    PRD_TOOL::GetOptHelper
    PRD_TOOL::PRD_XML_PARSER
    PRD_TOOL::PRD_XML_PRINTER    
    PRD_TOOL::SLM_XML_PRINTER
    PRD_TOOL::SLM_XML_PARSER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
