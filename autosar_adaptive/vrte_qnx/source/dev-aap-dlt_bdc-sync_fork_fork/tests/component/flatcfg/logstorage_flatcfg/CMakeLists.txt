set(NAME logstorage_flatcfg)

add_executable(${NAME} ${NAME}.cpp)
target_link_libraries(${NAME} PRIVATE dlt)
target_include_directories(${NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include/)

set(APPID "ECUC")
add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/msg && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/msg
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/exit && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/exit
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/flsz && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/flsz
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/spsz && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/spsz
rm -rf ${CMAKE_CURRENT_BINARY_DIR}/dmnd && mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/dmnd
$<TARGET_FILE:dlt-daemon> -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
sleep 0.2
$<TARGET_FILE:${NAME}> &
sleep 0.1
$<TARGET_FILE:dlt-logstorage-ctrl> -s -C ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf
sleep 1
killall $<TARGET_FILE_NAME:dlt-daemon>
sleep 0.5
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/msg/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/exit/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/flsz/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/spsz/${APPID}.dlt
$<TARGET_FILE:dlt-convert> -a ${CMAKE_CURRENT_BINARY_DIR}/dmnd/${APPID}.dlt
")

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "\
LD_LIBRARY_PATH=${CTEST_LD_PATHS};\
ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/;\
PROCESSIDENTIFIER=rb_dltd")

# List of values which shall appear in log messages of each filters
# The order corresponds to flatcfg order
# If the filter shall be disabled, -1 is set
set(CTXIDS "MSG-" "EXIT" "FLSZ" "SPSZ")
set(PASSVALUES 0 200 0 0)
set(PASSEXPRESSION "")
set(FAILVALUES 200 0 200 200)
set(FAILEXPRESSION "file is not set to log mode, skip apid")
set(CTX 0)

while(CTX LESS 4)
    list(GET CTXIDS ${CTX} CTXID)
    list(GET PASSVALUES ${CTX} PVAL)
    list(GET FAILVALUES ${CTX} FVAL)
    MATH(EXPR CTX "${CTX} + 1")
    string(APPEND PASSEXPRESSION ".*ECU1 ${APPID} ${CTXID} log info V 4 \\[Log message ${CTX} # ${PVAL}\\]")
    string(APPEND FAILEXPRESSION ".*ECU1 ${APPID} ${CTXID} log info V 4 \\[Log message ${CTX} # ${FVAL}\\]")
endwhile()

string(APPEND FAILEXPRESSION ".*ECU1 ${APPID} DMND log info V 4 \\[Log message 5 # 0\\]")
string(APPEND FAILEXPRESSION ".*ECU1 ${APPID} DMND log info V 4 \\[Log message 5 # 200\\]")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION ${PASSEXPRESSION})
set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION ${FAILEXPRESSION})

deliver_cfgs_to_build_folder(${NAME} ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
