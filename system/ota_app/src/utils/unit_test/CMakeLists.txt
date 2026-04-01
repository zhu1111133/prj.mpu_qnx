cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UTILS_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(UTILS_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

if (ENABLE_AUTOSAR)
    build_utility()
endif (ENABLE_AUTOSAR)

add_library(utils_utl_ut_test STATIC
    ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
    ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
    ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
    ${UTILS_SRC_ROOT}/utl/oncetoken.cpp
    ${UTILS_SRC_ROOT}/utl/threadhelper.cpp
    ${UTILS_SRC_ROOT}/utl/uuid.cpp
    ${UTILS_SRC_ROOT}/utl/uuidv4.cpp
    ${UTILS_SRC_ROOT}/utl/hashHelper.cpp
    ${UTILS_SRC_ROOT}/utl/timehelper.cpp
    ${UTILS_SRC_ROOT}/utl/lifecyclecounter.cpp
    ${UTILS_SRC_ROOT}/utl/serialzers.cpp
    ${UTILS_SRC_ROOT}/zip/zipUtility.cpp
    ${UTILS_SRC_ROOT}/app/executable.cpp
    ${UTILS_SRC_ROOT}/app/eventservice.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/app/stub/event_stub.cpp
    ${UTILS_SRC_ROOT}/arc/archive.cpp
    ${UTILS_SRC_ROOT}/arc/tar.cpp
    ${UTILS_SRC_ROOT}/arc/tarwrapper.cpp
    ${UTILS_SRC_ROOT}/arc/archivefactoryimpl.cpp
    ${UTILS_SRC_ROOT}/autosar/aralogchannel.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub/log_stubs.cpp
    ${UTILS_SRC_ROOT}/cmdline/cmdline.cpp
    ${UTILS_SRC_ROOT}/debug/monkey.cpp
    ${UTILS_SRC_ROOT}/com/eventmanager.cpp
    ${UTILS_SRC_ROOT}/fsm/finitestatemachine.cpp
    ${UTILS_SRC_ROOT}/hexparser/hexfileparse.cpp
    ${UTILS_SRC_ROOT}/hexparser/hexfileparseintel.cpp
    ${UTILS_SRC_ROOT}/json/json_parser.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_base.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_factory.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_whitespace.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_string.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_number.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_keywords.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_value.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_array.cpp
    ${UTILS_SRC_ROOT}/json/json_parser_object.cpp
    ${UTILS_SRC_ROOT}/net/tcpclient.cpp
    ${UTILS_SRC_ROOT}/per/persistence.cpp
    ${UTILS_SRC_ROOT}/per/jsonpersistence.cpp
)
target_compile_definitions(utils_utl_ut_test PUBLIC LINUX_X86_64)
target_include_directories(utils_utl_ut_test
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/utl
        ${CMAKE_CURRENT_SOURCE_DIR}/utl/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/zip/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/app/stub
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/debug
        ${UTILS_SRC_ROOT}/zip
        ${UTILS_SRC_ROOT}/app
        ${UTILS_SRC_ROOT}/com
        ${UTILS_SRC_ROOT}/arc
        ${CMAKE_CURRENT_SOURCE_DIR}/arc/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub
        ${UTILS_SRC_ROOT}/log
        ${UTILS_SRC_ROOT}/autosar
        ${UTILS_SRC_ROOT}/cmdline
        ${UTILS_SRC_ROOT}/fsm
        ${UTILS_SRC_ROOT}/hexparser
        ${UTILS_SRC_ROOT}/json
        ${UTILS_SRC_ROOT}/net
        ${UTILS_SRC_ROOT}/per
)

# --- ota_app_Utils_Utl_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Utl_Tests"
    TEST_SOURCES
        #${UTILS_UT_ROOT}/utl/stringhelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/sourcelocation_unittest.cpp
        #${UTILS_UT_ROOT}/utl/fileUtility_unittest.cpp
        #${UTILS_UT_ROOT}/utl/oncetoken_unittest.cpp
        #${UTILS_UT_ROOT}/utl/threadhelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/uuid_unittest.cpp
        ${UTILS_UT_ROOT}/utl/uuidv4_unittest.cpp
        ${UTILS_UT_ROOT}/utl/hashHelper_unittest.cpp
        #${UTILS_UT_ROOT}/utl/timehelper_unittest.cpp
        #${UTILS_UT_ROOT}/utl/lifecyclecounter_unittest.cpp
        #${UTILS_UT_ROOT}/utl/serialzers_unittest.cpp
    SOURCES_UNDER_TEST
        #${UTILS_SRC_ROOT}/utl/stringhelper.cpp
        ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
        #${UTILS_SRC_ROOT}/utl/fileUtility.cpp
        #${UTILS_SRC_ROOT}/utl/oncetoken.cpp
        #${UTILS_SRC_ROOT}/utl/threadhelper.cpp
        ${UTILS_SRC_ROOT}/utl/uuid.cpp
        ${UTILS_SRC_ROOT}/utl/uuidv4.cpp
        ${UTILS_SRC_ROOT}/utl/hashHelper.cpp
        #${UTILS_SRC_ROOT}/utl/timehelper.cpp
        #${UTILS_SRC_ROOT}/utl/lifecyclecounter.cpp
        #${UTILS_SRC_ROOT}/utl/serialzers.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Zip_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Zip_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/zip/zipUtility_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/zip/zipUtility.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_App_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_App_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/app/executable_unittest.cpp
#        ${UTILS_UT_ROOT}/app/eventservice_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/app/executable.cpp
#        ${UTILS_SRC_ROOT}/app/eventservice.cpp
#        ${CMAKE_CURRENT_SOURCE_DIR}/app/stub/event_stub.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Arc_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Arc_Tests"
    TEST_SOURCES
        #${UTILS_UT_ROOT}/arc/archive_unittest.cpp
        ${UTILS_UT_ROOT}/arc/tarwrapper_unittest.cpp
        #${UTILS_UT_ROOT}/arc/archivefactoryimpl_unittest.cpp
    SOURCES_UNDER_TEST
        #${UTILS_SRC_ROOT}/arc/archive.cpp
        #${UTILS_SRC_ROOT}/arc/tar.cpp
        ${UTILS_SRC_ROOT}/arc/tarwrapper.cpp
        #${UTILS_SRC_ROOT}/arc/archivefactoryimpl.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Autosar_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Autosar_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/autosar/aralogchannel_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/autosar/aralogchannel.cpp
#        ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub/log_stubs.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Cmdline_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Cmdline_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/cmdline/cmdline_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/cmdline/cmdline.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Com_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Com_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/com/eventmanager_unittest.cpp
#        ${UTILS_UT_ROOT}/com/message_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/com/eventmanager.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# Separate library for event unit tests (uses real event.cpp instead of event_stub)
add_library(utils_com_event_ut_lib STATIC
    ${UTILS_SRC_ROOT}/com/event.cpp
    ${UTILS_SRC_ROOT}/com/eventmanager.cpp
)
target_compile_definitions(utils_com_event_ut_lib PUBLIC LINUX_X86_64)
target_include_directories(utils_com_event_ut_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/utl/stub
        ${UTILS_SRC_ROOT}/com
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/debug
        ${UTILS_SRC_ROOT}/log
)

# --- ota_app_Utils_Com_Event_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Com_Event_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/com/event_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/com/event.cpp
#    LIBRARIES
#        utils_com_event_ut_lib
#        int::unittest_settings
#)

# --- ota_app_Utils_Debug_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Debug_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/debug/monkey_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/debug/monkey.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Fsm_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Fsm_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/fsm/finitestatemachine_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/fsm/finitestatemachine.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Hexparser_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Hexparser_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/hexparser/hexfileparse_unittest.cpp
#        ${UTILS_UT_ROOT}/hexparser/hexfileparseintel_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/hexparser/hexfileparse.cpp
#        ${UTILS_SRC_ROOT}/hexparser/hexfileparseintel.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# --- ota_app_Utils_Json_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Json_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/json/json_parser_unittest.cpp
#        ${UTILS_UT_ROOT}/json/json_parse_types_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/json/json_parser.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_base.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_factory.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_whitespace.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_string.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_number.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_keywords.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_value.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_array.cpp
#        ${UTILS_SRC_ROOT}/json/json_parser_object.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# Interface library for net stub includes (Poco::Net stubs, separate to avoid conflicts with zip stubs)
add_library(utils_net_ut_includes INTERFACE)
target_include_directories(utils_net_ut_includes INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/net/stub)

# --- ota_app_Utils_Net_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Net_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/net/tcpclient_unittest.cpp
#        ${UTILS_UT_ROOT}/net/tcprequest_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/net/tcpclient.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        utils_net_ut_includes
#        int::unittest_settings
#)

# --- ota_app_Utils_Per_Tests ---
#add_gtest_rabbit(
#    NAME "ota_app_Utils_Per_Tests"
#    TEST_SOURCES
#        ${UTILS_UT_ROOT}/per/jsonpersistence_unittest.cpp
#    SOURCES_UNDER_TEST
#        ${UTILS_SRC_ROOT}/per/persistence.cpp
#        ${UTILS_SRC_ROOT}/per/jsonpersistence.cpp
#    LIBRARIES
#        utils_utl_ut_test
#        int::unittest_settings
#)

# Separate library for log module (real log sources conflict with log_stubs in utils_utl_ut_test)
add_library(utils_log_ut_lib STATIC
    ${UTILS_SRC_ROOT}/log/logger.cpp
    ${UTILS_SRC_ROOT}/log/logcontext.cpp
    ${UTILS_SRC_ROOT}/log/logchannel.cpp
    ${UTILS_SRC_ROOT}/log/logcontextcapturer.cpp
    ${UTILS_SRC_ROOT}/log/consolechannel.cpp
    ${UTILS_SRC_ROOT}/log/filechannel.cpp
    ${UTILS_SRC_ROOT}/log/mpfilechannel.cpp
    ${UTILS_SRC_ROOT}/log/asynclogwriter.cpp
    ${UTILS_SRC_ROOT}/log/logwriter.cpp
    ${UTILS_SRC_ROOT}/log/logwrapper.cpp
    ${UTILS_SRC_ROOT}/log/stream.cpp
    ${UTILS_SRC_ROOT}/utl/threadhelper.cpp
    ${UTILS_SRC_ROOT}/utl/timehelper.cpp
    ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
    ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
    ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
    ${UTILS_SRC_ROOT}/utl/oncetoken.cpp
)
target_compile_definitions(utils_log_ut_lib PUBLIC LINUX_X86_64)
target_include_directories(utils_log_ut_lib
    PUBLIC
        ${UTILS_SRC_ROOT}/log
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/debug
)

# --- ota_app_Utils_Log_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Log_Tests"
    TEST_SOURCES
        #${UTILS_UT_ROOT}/log/logger_unittest.cpp
        #${UTILS_UT_ROOT}/log/logcontext_unittest.cpp
        ${UTILS_UT_ROOT}/log/consolechannel_unittest.cpp
        #${UTILS_UT_ROOT}/log/logcontextcapturer_unittest.cpp
        #${UTILS_UT_ROOT}/log/filechannel_unittest.cpp
        ${UTILS_UT_ROOT}/log/logchannel_unittest.cpp
        #${UTILS_UT_ROOT}/log/logwrapper_unittest.cpp
        #${UTILS_UT_ROOT}/log/mpfilechannel_unittest.cpp
        #${UTILS_UT_ROOT}/log/asynclogwriter_unittest.cpp
    SOURCES_UNDER_TEST
        #${UTILS_SRC_ROOT}/log/logger.cpp
        #${UTILS_SRC_ROOT}/log/logcontext.cpp
        ${UTILS_SRC_ROOT}/log/logchannel.cpp
        #${UTILS_SRC_ROOT}/log/logcontextcapturer.cpp
        ${UTILS_SRC_ROOT}/log/consolechannel.cpp
        #${UTILS_SRC_ROOT}/log/filechannel.cpp
        #${UTILS_SRC_ROOT}/log/logwrapper.cpp
        #${UTILS_SRC_ROOT}/log/mpfilechannel.cpp
        #${UTILS_SRC_ROOT}/log/asynclogwriter.cpp
        #${UTILS_SRC_ROOT}/log/logwriter.cpp
        #${UTILS_SRC_ROOT}/log/stream.cpp
    LIBRARIES
        utils_log_ut_lib
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests
    ota_app_Utils_Utl_Tests
    #ota_app_Utils_Zip_Tests
    #ota_app_Utils_App_Tests
    ota_app_Utils_Arc_Tests
    #ota_app_Utils_Autosar_Tests
    #ota_app_Utils_Cmdline_Tests
    #ota_app_Utils_Debug_Tests
    #ota_app_Utils_Com_Tests
    #ota_app_Utils_Com_Event_Tests
    #ota_app_Utils_Fsm_Tests
    #ota_app_Utils_Hexparser_Tests
    #ota_app_Utils_Json_Tests
    #ota_app_Utils_Net_Tests
    #ota_app_Utils_Per_Tests
    ota_app_Utils_Log_Tests
)
