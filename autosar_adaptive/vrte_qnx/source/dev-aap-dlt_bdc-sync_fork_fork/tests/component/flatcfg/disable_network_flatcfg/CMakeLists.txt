set(NAME disable_network_flatcfg)

add_executable(${NAME} ${NAME}.cpp)
target_link_libraries(${NAME} PRIVATE dlt)
target_include_directories(${NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include/)

set(APPID "MODE")

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/*.dlt
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/file05 && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/file05
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/file06 && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/file06
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/file07 && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/file07
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/file08 && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/file08
$<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
sleep 0.1
$<TARGET_FILE:dlt-receive> -o ${CMAKE_CURRENT_BINARY_DIR}/dlt-receive.dlt localhost &
sleep 0.1
$<TARGET_FILE:${NAME}> &
sleep 1
killall $<TARGET_FILE:dlt-receive>
killall $<TARGET_FILE:dlt-daemon>
sleep 0.5
echo 'Result from network'
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/dlt-receive.dlt
echo 'Result from file'
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/file05/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/file06/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/file07/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/file08/${APPID}.dlt
")

set(LOADINGFLATCFG_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
    )
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "\
LD_LIBRARY_PATH=${CTEST_LD_PATHS};\
${LOADINGFLATCFG_ENV}\
PROCESSIDENTIFIER=rb_dltd")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "\
Result from network.*\
ECU1 MODE NULL log warn V 1 \\[write to LogChannel without mode\\].*\
ECU1 MODE __CM log warn V 1 \\[write to LogChannel to Console only\\].*\
ECU1 MODE _N_M log warn V 1 \\[write to LogChannel to Network only\\].*\
ECU1 MODE N_CM log warn V 1 \\[write to LogChannel with n|c mode\\].*\
ECU1 MODE FN_M log warn V 1 \\[write to LogChannel with n|f mode\\].*\
ECU1 MODE ALLM log warn V 1 \\[write to LogChannel with n|f|c mode\\].*\
Result from file.*\
ECU1 MODE F__M log warn V 1 \\[write to LogChannel to File only\\].*\
ECU1 MODE _FCM log warn V 1 \\[write to LogChannel with f|c mode\\].*\
ECU1 MODE FN_M log warn V 1 \\[write to LogChannel with n|f mode\\].*\
ECU1 MODE ALLM log warn V 1 \\[write to LogChannel with n|f|c mode\\].*\
")

deliver_cfgs_to_build_folder(${NAME} ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
