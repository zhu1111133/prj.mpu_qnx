add_library(prd_flatbuffers INTERFACE)

message(STATUS "TARGET_ARCH:${TARGET_ARCH}")

if (TARGET_ARCH STREQUAL "arm")
    find_package(flatbuffers-lib REQUIRED)
    if (flatbuffers-lib_FOUND)
        message(STATUS "FIND flatbuffers:${FLATBUFFERS-LIB_INCLUDE_DIR}")
    else()
        message(WARNING  "pls install flatbuffers context")
    endif()

    # test code in IDC context
    # set(HOST_FLATBUFFERS_DIR "$ENV{HOME}/project/debug_tool/prd_cfg/")
    # set(FLATBUFFERS-LIB_INCLUDE_DIR ${HOST_FLATBUFFERS_DIR})
    # print_variable(FLATBUFFERS-LIB_INCLUDE_DIR)

else()
    if (HOST_FLATBUFFERS_DIR STREQUAL "")
        message(FATAL_ERROR "HOST_FLATBUFFERS_DIR is NOT configured but used, check why")
    endif()
    print_variable(HOST_FLATBUFFERS_DIR)

    set(FLATBUFFERS-LIB_INCLUDE_DIR ${HOST_FLATBUFFERS_DIR})

endif()

target_include_directories(prd_flatbuffers INTERFACE ${FLATBUFFERS-LIB_INCLUDE_DIR})


add_library(PRD::FLATBUFFERS ALIAS prd_flatbuffers)

# used to generate ${FILE_NAME_WLE} target name, if other modules need to
# generate the header file, add following call:
# suppose ${FILE_NAME_WLE} == prd_flatcfg
#
# add_dependencies(xx prd_flatcfg)
#
function(generate_flatbuffers_header_target)
    cmake_parse_arguments(FBS
        ""
        "TOOL_DIR;OUTPUT_DIR;SRC"
        ""
        ${ARGN}
    )

    print_variable(FBS_TOOL_DIR)
    print_variable(FBS_OUTPUT_DIR)
    print_variable(FBS_SRC)

    get_filename_component(FILE_NAME_WLE ${FBS_SRC} NAME_WLE)
    set(OUTPUT_FILE ${FBS_OUTPUT_DIR}/${FILE_NAME_WLE}_generated.h)

    print_variable(FILE_NAME_WLE)
    print_variable(OUTPUT_FILE)

    add_custom_command(
        OUTPUT
            ${OUTPUT_FILE}
        COMMAND
            ${FBS_TOOL_DIR}/flatc -o ${FBS_OUTPUT_DIR} --cpp ${FBS_SRC}
        DEPENDS
            ${FBS_SRC}
        WORKING_DIRECTORY
            ${FBS_OUTPUT_DIR}
        COMMENT
            "${FILE_NAME_WLE}_generated.h is generated")
    
    add_custom_target(${FILE_NAME_WLE} DEPENDS ${OUTPUT_FILE})
endfunction()
