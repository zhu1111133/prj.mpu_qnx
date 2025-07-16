# TODO: why no parameter is printed
set(NAME logsink_lookup)

add_executable(${NAME} ${NAME}.cpp)
target_link_libraries(${NAME} PRIVATE dlt)
target_include_directories(${NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include/)

add_executable(loader loader.cpp)

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
($<TARGET_FILE:loader> $<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf \
    | grep CFG \
    | diff -u - ${CMAKE_CURRENT_SOURCE_DIR}/output.txt ) &
sleep 0.2s && $<TARGET_FILE:${NAME}>
sleep 0.2s && killall -v $<TARGET_FILE_NAME:dlt-daemon>
")

set(LOADINGFLATCFG_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
    )
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LOADINGFLATCFG_ENV}")

set_tests_properties(${NAME} PROPERTIES TIMEOUT 3)

set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION "---")

deliver_cfgs_to_build_folder(${NAME} ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
