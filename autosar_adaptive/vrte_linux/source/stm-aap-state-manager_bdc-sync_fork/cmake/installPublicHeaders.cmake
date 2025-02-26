#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# This function installs public headers of a target and preserves folder structure.
function(install_public_headers)
    cmake_parse_arguments(
        ARG             # Prefix
        ""              # Options
        "DESTINATION"   # Single value parameters
        "TARGETS"       # Multi value parameters
        ${ARGN})

    foreach(TARGET ${ARG_TARGETS})
        get_target_property(HEADERS ${TARGET} PUBLIC_HEADER)
        get_target_property(LIB_DIR ${TARGET} SOURCE_DIR)

        foreach(HEADER ${HEADERS})
            # Extract directory as DIR
            get_filename_component(DIR ${HEADER} DIRECTORY)

            #message(STATUS "${LIB_DIR}/${HEADER} -> ${ARG_DESTINATION}/${DIR}")
            install(FILES "${LIB_DIR}/${HEADER}" DESTINATION "${ARG_DESTINATION}/${DIR}")
        endforeach()
    endforeach()
endfunction()
