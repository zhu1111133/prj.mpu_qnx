# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

macro(create_process_X)
    set(options OPTIONAL)
    set(oneValueArgs PROCESS_NAME)
    set(multiValueArgs PROCESS_ARGS)
    cmake_parse_arguments(CREATE_PROCESS_X "${options}" "${oneValueArgs}"
                            "${multiValueArgs}" ${ARGN} )


    add_executable(${CREATE_PROCESS_X_PROCESS_NAME}
        process_X.cpp)

    target_link_libraries(${CREATE_PROCESS_X_PROCESS_NAME}
        common
    )

    install(
        TARGETS ${CREATE_PROCESS_X_PROCESS_NAME}
        DESTINATION share/stm-test-apps/bin/
        COMPONENT ${CREATE_PROCESS_X_PROCESS_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

endmacro()

# Create Processes for FunctionGroup DefaultFG
create_process_X(
    PROCESS_NAME process_Def1
)

create_process_X(
    PROCESS_NAME process_Def2
)


# Create Processes for FunctionGroup UpdateFG
create_process_X(
    PROCESS_NAME process_Upd1
)

create_process_X(
    PROCESS_NAME process_Upd2
)


# Create Processes for FunctionGroup PlatformFG
create_process_X(
    PROCESS_NAME process_Plt1
)

create_process_X(
    PROCESS_NAME process_Plt2
)
