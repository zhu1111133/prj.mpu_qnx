set(EXECUTABLE slm2prd)

if (NOT OUTPUT_SLM2PRD_DIR STREQUAL "")
    add_definitions("-DOUTPUT_SLM2PRD_DIR=\"${OUTPUT_SLM2PRD_DIR}\"")
else ()
    message(FATAL_ERROR "output slm2prd dir NOT set")
endif()

if (NOT INPUT_SLM_XML_DIR STREQUAL "")
    add_definitions("-DINPUT_SLM_XML_DIR=\"${INPUT_SLM_XML_DIR}\"")
else ()
    message(FATAL_ERROR "input slm dir NOT set")    
endif()

add_executable(${EXECUTABLE}
    slm2prd.cpp
    ${LIBS_PATH}/parser/slm_xml_parser/SLMXmlPatcher.cpp)

target_link_libraries(${EXECUTABLE} PUBLIC
    PRD_TOOL::PRD_XML_PARSER
    PRD_TOOL::PRD_XML_PRINTER    
    PRD_TOOL::SLM_XML_PRINTER
    PRD_TOOL::SLM_XML_PARSER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
