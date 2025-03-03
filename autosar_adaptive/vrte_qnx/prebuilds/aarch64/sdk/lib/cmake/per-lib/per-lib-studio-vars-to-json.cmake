# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# must be defined by the user via the command line
if(NOT JSON_OUTPUT_PATH)
    message(FATAL_ERROR "JSON_OUTPUT_PATH not defined (define it using -DJSON_OUTPUT_PATH=<path>)")
endif()

# get DSL/FTL variables
set(per-lib_SKIP_DEPENDENCIES TRUE)
include("${CMAKE_CURRENT_LIST_DIR}/per-lib-config.cmake")


# create json string to fill with our variables
set(content "{}")

# save as list of strings (empty list if not defined)
string(JSON content SET "${content}" "dsls" "[]")
foreach(dsl IN LISTS per-lib_DSLS)
    string(JSON content SET "${content}" "dsls" "999999999" "\"${dsl}\"")
endforeach()

# save as list of strings (empty list if not defined)
string(JSON content SET "${content}" "ftls" "[]")
foreach(ftl IN LISTS per-lib_FTLS)
    string(JSON content SET "${content}" "ftls" "999999999" "\"${ftl}\"")
endforeach()


# create file with json contents
file(
    WRITE
    "${JSON_OUTPUT_PATH}"
    "${content}"
)
