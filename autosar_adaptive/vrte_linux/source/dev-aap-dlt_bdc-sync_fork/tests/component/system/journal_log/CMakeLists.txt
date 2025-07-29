set(NAME journal_log)

string(TIMESTAMP VALIDATION_STRING "%Y-%m-%d %H:%M:%S_journal_test")

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/dlt-receive.dlt
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:${PROJECT_SOURCE_DIR}/_dep_Linux_native/usr/lib:${PROJECT_SOURCE_DIR}/_dep_Linux_native/usr/lib/x86_64-linux-gnu
$<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
sleep 0.1
$<TARGET_FILE:dlt-system> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt-system.conf &
sleep 0.1
$<TARGET_FILE:dlt-receive> -o ${CMAKE_CURRENT_BINARY_DIR}/dlt-receive.dlt localhost &
sleep 0.1
logger \"${VALIDATION_STRING}\"
sleep 1
killall $<TARGET_FILE:dlt-receive>
killall $<TARGET_FILE:dlt-system>
killall $<TARGET_FILE:dlt-daemon>

echo \"Result from dlt-system\"
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/dlt-receive.dlt
sleep 0.5
")

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "LD_LIBRARY_PATH=${CTEST_LD_PATHS}")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "${VALIDATION_STRING}")
