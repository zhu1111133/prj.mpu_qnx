# API functionalities for easier usage of FlatBuffers in a CMake project

# Function to add the generation of a FlatBuffer API header.
#
# This call will add a custom target for generating the cpp header file and a library, which you can link against.
# 
# Inputs:
# - target_name: The name of the library target
# - schema_path: Path to the flatbuffer fbs file
# - output dir: Path where the generated header will be stored
# 
# Outputs:
# - interface library with the name <target_name>, which includes the generated flatbuffer headers
#
function(add_fb_library target_name schema_path output_dir)
    get_filename_component(schema_name ${schema_path} NAME_WLE)
    set(header_path ${output_dir}/${schema_name}_generated.h)
    add_custom_command(
        OUTPUT ${header_path}
        COMMAND ${FLATBUFFERS_FLATC_EXECUTABLE} -c -o ${output_dir} ${schema_path}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        #COMMENT "Generating config header for ${config}"
        DEPENDS ${FLATBUFFERS_FLATC_EXECUTABLE} ${schema_path}
    )
    add_custom_target(
        ${target_name}_gen_fb_header
        DEPENDS ${header_path}
    )
    add_library(${target_name} INTERFACE)
    target_include_directories(${target_name}
        INTERFACE
            ${FLATBUFFERS_INCLUDE_DIR}
            ${output_dir}
    )
    add_dependencies(${target_name} ${target_name}_gen_fb_header)
endfunction()


# Function to add the generation of binary file.
#
# This call will add a custom target for the generation of a binary file.
# 
# Inputs:
# - target_name: The name of the custom target
# - schema_path: Path to the flatbuffer fbs file
# - json_path: Path to the JSON file
# - output dir: Path where the generated header will be stored
# 
# Outputs:
# - custom target with the name <target_name>, which represents the generation of the binary file
#
function(add_fb_binary target_name schema_path json_path output_dir)
    get_filename_component(json_name ${json_path} NAME_WLE)
    set(bin_path ${output_dir}/${json_name}.bin)
    add_custom_command(
        OUTPUT ${bin_path}
        COMMAND ${FLATBUFFERS_FLATC_EXECUTABLE} -b -o ${output_dir} ${schema_path} ${json_path}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        DEPENDS ${FLATBUFFERS_FLATC_EXECUTABLE} ${schema_path}
    )
    add_custom_target(
        ${target_name}
        #COMMENT "Generating binary data"
        DEPENDS ${bin_path}
    )
endfunction()