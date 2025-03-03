include(CMakeParseArguments)

###############################################################
# PETE integration code
###############################################################

# TODO: Think about writing a PETE cmake module/package with: 
# Default template json, export of pete main python, pete_add_test wrapper functions
set(PETE_MAIN_FILE python3 "${PROJECT_SOURCE_DIR}/tools/pete/pete/main.py")
set(TEST_TEMPLATE_JSON_FILE "${CMAKE_CURRENT_LIST_DIR}/../cfg/test_template.json.in")
# We support only qemu qnx standalone for now, no need for VVC
set(MACHINES_JSON_FILE "${CMAKE_CURRENT_LIST_DIR}/../cfg/machines_qemu_qnx_standalone.json")
get_filename_component(MACHINES_JSON_FILE ${MACHINES_JSON_FILE} ABSOLUTE)
set(PETE_RUN_CMD ${PETE_MAIN_FILE} -m ${MACHINES_JSON_FILE})


# Add a test json to be executed by pete.
#
# This function add a json configuration for the test and a callout
# to ctest with add_test(...).
# Paths to the app & daemon executables are set relative to the generated json file.
# TODO:
# If we want to use sth. like $<TARGET_FILE:my_app_1>, we have to generate the json in the
# build step with add_custom_command
function(pipc_add_pete_test_json)
    set(_OPTIONS_ARGS START_PIPC_DAEMON)
    set(_ONE_VALUE_ARGS NAME)
    set(_MULTI_VALUE_ARGS APPS APPS_ATTRIBUTES DAEMONS DAEMONS_ATTRIBUTES FILES)
    cmake_parse_arguments(_ARGS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${ARGN})
    # Transform the apps' attributes into the required json strings
    set(apps_attributes ${_ARGS_APPS_ATTRIBUTES})
    list(TRANSFORM apps_attributes PREPEND "\"")
    list(TRANSFORM apps_attributes APPEND "\"")
    list(JOIN apps_attributes ", " apps_attributes)
    # Transform the list of apps into the required json strings
    set(apps_strings "")
    foreach(app ${_ARGS_APPS})
        # If we want to include absolute paths to the app executables..
        # get_target_property(app_exe ${app} BINARY_DIR)
        # set(app_exe ${CMAKE_CURRENT_BINARY_DIR}/${app})
        # HINT: /opt/lib included unconditionally, we need it if we use CTC
        list(APPEND apps_strings "{ \"name\": \"${app}\", \"srcPath\": \"${app}\", \"attributes\": [${apps_attributes}], \"env\": {\"LD_LIBRARY_PATH\": \"/opt/lib\"} }")
    endforeach()
    # Add the daemon if required
    set(daemons_strings "")
    if(_ARGS_START_PIPC_DAEMON)
        get_target_property(pipcd_exe pipc_daemon BINARY_DIR)
        set(pipcd_exe ${pipcd_exe}/pipcd)
        list(APPEND daemons_strings "{ \"name\": \"pipcd\", \"srcPath\": \"${pipcd_exe}\", \"tgtPath\": \"/opt/daemons\", \"env\": {\"LD_LIBRARY_PATH\": \"/opt/lib\"} }")
    endif()
    # Transform the list of files into the required json strings
    set(files_strings "")
    list(LENGTH _ARGS_FILES n_items)
    math(EXPR last_index "(${n_items}-1) / 2")
    if(${n_items} GREATER 0)
        foreach(i RANGE ${last_index})
            math(EXPR i0 "(${i}*2)")
            math(EXPR i1 "(${i}*2+1)")
            list(GET _ARGS_FILES ${i0} src_path)
            list(GET _ARGS_FILES ${i1} tgt_path)
            list(APPEND files_strings "{ \"srcPath\": \"${src_path}\", \"tgtPath\": \"${tgt_path}\" }")
        endforeach()
    endif()
    # Set all variables required for the template
    set(CURRENT_TEST_NAME ${_ARGS_NAME})
    list(JOIN apps_strings ",\n                " CURRENT_TEST_APPS)
    list(JOIN daemons_strings ",\n                " CURRENT_TEST_DAEMONS)
    list(JOIN files_strings ",\n                " CURRENT_TEST_FILES)
    configure_file(${TEST_TEMPLATE_JSON_FILE} test.json)
    # Add the ctest callout
    add_test(${CURRENT_TEST_NAME} ${PETE_RUN_CMD})
endfunction()
