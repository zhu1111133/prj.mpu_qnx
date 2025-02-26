# Script for localizing object symbols
# ------------------------------------
# For each passed object, we prefix all weak symbols with a token specific to the object file.
# This way same object names with actually different implementations are preserved in a executable,
# so that our mockins don't encounter linker issues.
#
# REMARK:
# If this method proves to have drawbacks in the future, an alternative approach could be to
# prefix all pipc namespaces with inline for unit tests (via macro)
foreach(filename ${OBJECTS})
    get_filename_component(basename ${filename} NAME_WE)

    # We need two files (localizing and redefining) for the objcopy command later
    set(localize_syms_file ${basename}_localize.lst)
    set(localize_syms "")
    set(redefine_syms_file ${basename}_redefine.lst)
    set(redefine_syms "")

    # nm will give us a list of symbols we can analyze for the localization
    execute_process(
       COMMAND ${NM} ${filename}
       RESULT_VARIABLE res
       OUTPUT_VARIABLE out
    )
    string(REPLACE "\n" ";" lines ${out})
    foreach(line ${lines})
        # Include:
        #  - All symbols starting with _Z (= C++ name mangling)
        # HINT:
        # This list might still be incomplete and requires further checking of the object files, 
        # if other tests fail due to linker issues!
        string(REGEX MATCH "[vVwWtTn][ ](_Z.+)" tmp ${line})
        set(symbol ${CMAKE_MATCH_1})
        if(NOT ${tmp} STREQUAL "")
            # Exclude:
            #  - the gtest namespace (otherwise we crash for some reason)
            #  - any symbols already containing the suffix (as the name would keep growing for incremental builds)
            if(NOT ${CMAKE_MATCH_1} MATCHES "\\.|^_Z[A-Z]+[0-9]+testing|__${basename}$")
                list(APPEND localize_syms "${symbol}\n")
                list(APPEND redefine_syms "${symbol} ${symbol}__${basename}\n")
            endif()
       endif()
    endforeach() # lines of nm
    file(WRITE ${localize_syms_file} ${localize_syms})
    file(WRITE ${redefine_syms_file} ${redefine_syms})
    # Only invoke objcopy if something is to be done, otherwise we don't get a return code of 0
    if (localize_syms OR redefine_syms)
        execute_process(
            COMMAND ${OBJCOPY} ${filename} --localize-symbols=${localize_syms_file} --redefine-syms=${redefine_syms_file}
            RESULT_VARIABLE res
            OUTPUT_VARIABLE out
            ERROR_VARIABLE out
        )
    endif()
    if(NOT ${res} EQUAL 0)
        message(FATAL_ERROR "Error calling ${OBJCOPY} on ${filename}: ${out}")
    endif()
endforeach() # object files
