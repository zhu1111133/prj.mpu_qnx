#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME Public_Interface_BT)
add_executable(${NAME} ${NAME}.cpp)

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})
target_link_libraries(${NAME}
    PRIVATE
       ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
       ${ECUCFG_LIB_LIBRARIES}
       rb-aralog-if
)

log_bt(${NAME})

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME} COMMAND ${NAME})
endif()

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "\
ECU1 XXXA MAIN log info V 1 \\[Hello World!\\].*\
ECU1 XXXA MAIN log info V 1 \\[String\\].*\
ECU1 XXXA MAIN log info V 1 \\[StringView\\].*\
ECU1 XXXA MAIN log info V 1 \\[Test_InstanceSpecifier\\].*\
ECU1 XXXA MAIN log info V 2 \\[Public_Interface_BT.cpp:10 payload\\].*\
ECU1 XXXA MAIN log info V 2 \\[1 ns\\].*\
ECU1 XXXA MAIN log info V 2 \\[2 us\\].*\
ECU1 XXXA MAIN log info V 2 \\[3 ms\\].*\
ECU1 XXXA MAIN log info V 2 \\[4 cs\\].*\
ECU1 XXXA MAIN log info V 2 \\[4 ds\\].*\
ECU1 XXXA MAIN log info V 2 \\[4 s\\].*\
ECU1 XXXA MAIN log info V 2 \\[4 min\\].*\
ECU1 XXXA MAIN log info V 2 \\[5 h\\].*\
ECU1 XXXA MAIN log info V 2 \\[6.2 d\\].*\
ECU1 XXXA MAIN log info V 2 \\[7.8 weeks\\].*\
ECU1 XXXA MAIN log info V 2 \\[-3.14 mo\\].*\
ECU1 XXXA MAIN log info V 2 \\[138100000000 a\\].*\
ECU1 XXXA MAIN log info V 1 \\[2a'2b'2c'2d\\].*\
ECU1 XXXA MAIN log info V 1 \\[\\].*\
ECU1 XXXA MAIN log info V 1 \\[2a\\].*\
"
)

set_tests_properties(${NAME} PROPERTIES TIMEOUT 30)

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)
