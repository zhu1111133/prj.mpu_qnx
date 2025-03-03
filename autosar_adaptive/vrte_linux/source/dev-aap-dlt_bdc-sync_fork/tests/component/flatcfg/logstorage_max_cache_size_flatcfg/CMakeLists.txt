set(NAME logstorage_max_cache_size_flatcfg)

add_executable(${NAME} ${NAME}.cpp)
target_link_libraries(${NAME} PRIVATE dlt)
target_include_directories(${NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include/)

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "
cp ${CMAKE_CURRENT_SOURCE_DIR}/dlt_logstorage.conf ${CMAKE_CURRENT_BINARY_DIR}/
$<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
sleep 0.5
$<TARGET_FILE:${NAME}>
sleep 0.5
killall $<TARGET_FILE:dlt-daemon>")

set(PASSEXPRESSION "Max size of Logstorage Cache already used")

set(LOADINGFLATCFG_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
    )
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LOADINGFLATCFG_ENV}")

# set_tests_properties(${NAME} PROPERTIES TIMEOUT 3)

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION ${PASSEXPRESSION})

deliver_cfgs_to_build_folder(${NAME} ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
