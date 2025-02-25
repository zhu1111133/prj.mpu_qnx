# utils.cmake

# function to redefine macro __FILE__
function(redefine_file_macro targetname)
    # Get all source files of the current target
    get_target_property(source_files "${targetname}" SOURCES)
    # Traverse source files
    foreach(sourcefile ${source_files})
        # Get compilation parameters of current file
        get_property(defs SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS)
        # Get absolute path
        get_filename_component(filepath "${sourcefile}" ABSOLUTE)
        # Repalce project path to NULL(path will like src/xx.cpp)
        string(REPLACE ${CMAKE_CURRENT_LIST_DIR}/ "" relpath ${filepath})
        # Repalce project specific path to NULL(path will be xx.cpp)
        string(REGEX REPLACE "[0-9a-zA-Z_/]+/([0-9a-zA-Z]+).cpp" "\\1.cpp" src_name "${relpath}")
        # Change __FILE__ macro with new value
        list(APPEND defs "__FILE__=\"${src_name}\"")
        # Adjust compilation parameters
        set_property(
            SOURCE "${sourcefile}"
            PROPERTY COMPILE_DEFINITIONS ${defs}
            )
    endforeach()
endfunction()