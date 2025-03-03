set(EXECUTABLE check_sanity_for_flat)

add_definitions(-DPRD_FLATCFG_PATH="${CMAKE_BINARY_DIR}/prd_flatcfg/")

add_executable(${EXECUTABLE} flatbuffers_xml_comparison.cpp)

target_link_libraries(${EXECUTABLE}
    PRD::FLATBUFFERS_PARSER
    PRD::XML_PARSER)

install(TARGETS ${EXECUTABLE} DESTINATION ${CMAKE_BINARY_DIR}/bin/)
