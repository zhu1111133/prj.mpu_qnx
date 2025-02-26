set(NAME flatcfg_print)

add_executable(${NAME} ${NAME}.cpp)

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
$<TARGET_FILE:${NAME}> $<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf\
| grep CFG \
| diff -u - ${CMAKE_CURRENT_SOURCE_DIR}/output.txt
")

set(LOADINGFLATCFG_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
    )
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LOADINGFLATCFG_ENV}")

set_tests_properties(${NAME} PROPERTIES TIMEOUT 3)

set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION "---")

deliver_cfgs_to_build_folder(${NAME} ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})