cmake_minimum_required(VERSION 3.10)

project (W3_BSW_Arch_Design_Document)

# Find sphinx executable
find_program(SPHINX_EXECUTABLE NAMES sphinx-build DOC "Path to sphinx-build executable")

if("${SPHINX_EXECUTABLE}" STREQUAL "SPHINX_EXECUTABLE-NOTFOUND")
    message ("SPHINX_EXECUTABLE executable is not installed. Can't generate documentation")
else ()
    # Generate documentation with sphinx
    set(SPHINX_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}")
    set(SPHINX_BUILD ${CMAKE_BINARY_DIR}/html)

    add_custom_target(sphinx_specification ALL COMMAND
        ${CMAKE_COMMAND} -E env BINARY_DIR=${CMAKE_BINARY_DIR}
        ${SPHINX_EXECUTABLE} -W --keep-going -b html
        ${SPHINX_SOURCE} ${SPHINX_BUILD}
        WORKING_DIRECTORY ${SPHINX_SOURCE}
        COMMENT "Generating documentation with Sphinx")

    # add_dependencies(sphinx_specification  Doxygen_middleware_integration_test)
endif()

install(DIRECTORY ${SPHINX_BUILD} DESTINATION doc)