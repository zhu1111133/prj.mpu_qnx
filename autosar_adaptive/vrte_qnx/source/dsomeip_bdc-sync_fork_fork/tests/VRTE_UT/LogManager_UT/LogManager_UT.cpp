#include "gtest/gtest.h"

#define private public
#include "log_manager.h"
#undef private

#include <sstream>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
log_manager m_log_mgr;
namespace testing
{

class LogManagerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
        m_log_mgr.m_pLogger = nullptr;
        m_log_mgr.m_stopped = false;
    }
};

///
/// @brief Tests the behavior of get_logger() when not yet initialized
///
/// Expected:
/// - return value of get_logger() is not equal to nullptr
///
TEST_F(LogManagerTest, GetLoggerNotYetInitialized)
{
    // Check that get_logger() returns a valid ara::log::Logger*
    ara::log::Logger* logger_ptr = m_log_mgr.get_logger();
    EXPECT_NE(nullptr, logger_ptr);
}

///
/// @brief Tests the behavior of get_logger() when logger has been previously initialized
///
/// Expected:
/// - return value of get_logger() is not equal to nullptr
/// - return values of 1st and 2nd get_logger() is equal
///
TEST_F(LogManagerTest, GetLoggerAlreadyInitialized)
{
    // Check that get_logger() returns a valid ara::log::Logger*
    ara::log::Logger* logger_ptr = m_log_mgr.get_logger();
    EXPECT_NE(nullptr, logger_ptr);

    // Check that get_logger() will return the same pointer from first initialization
    ara::log::Logger* new_logger_ptr = m_log_mgr.get_logger();
    EXPECT_EQ(logger_ptr, new_logger_ptr);
}

///
/// @brief Tests the behavior of get_logger() when log_manager has been stopped
///
/// Expected:
/// - return value of get_logger() is not equal to nullptr before stop()
/// - No exception is thrown when stop() is called
/// - m_log_mgr.m_stopped is equal to TRUE
/// - return value of get_logger() is equal to nullptr after stop()
///
TEST_F(LogManagerTest, GetLoggerAlreadyStopped)
{
    // Check that get_logger() returns a valid ara::log::Logger*
    ara::log::Logger* logger_ptr = m_log_mgr.get_logger();
    EXPECT_NE(nullptr, logger_ptr);

    // After calling stop, check that the return value of get_logger()
    // is equal to nullptr and confirm that stop flag was set to true
    EXPECT_NO_THROW(m_log_mgr.stop());
    logger_ptr = m_log_mgr.get_logger();
    EXPECT_TRUE(m_log_mgr.m_stopped);
    EXPECT_EQ(nullptr, logger_ptr);
}

///
/// @brief Tests the behavior of init() when logger has been previously initialized
///
/// Expected:
/// - No exception is thrown when init() is called
/// - value of m_log_mgr.m_pLogger is not equal to nullptr after 1st call of init()
/// - No exception is thrown when init() is called for a second time
/// - value of m_log_mgr.m_pLogger did not change after 2nd init()
///
TEST_F(LogManagerTest, InitAlreadyInitialized)
{
    // Check that init() succesfully initialized m_pLogger
    EXPECT_NO_THROW(m_log_mgr.init());
    ara::log::Logger* logger_ptr = m_log_mgr.m_pLogger;
    EXPECT_NE(nullptr, logger_ptr);

    // Get pointer of logger after init() has been called twice
    EXPECT_NO_THROW(m_log_mgr.init());
    ara::log::Logger* new_logger_ptr = m_log_mgr.m_pLogger;

    // Expect that a new logger was not created if it has already been initialized previously
    EXPECT_EQ(logger_ptr, new_logger_ptr);
}

///
/// @brief Tests the behavior of init() when log_manager has been stopped
///
/// Expected:
/// - m_log_mgr.m_pLogger is not equal to nullptr before stop()
/// - No exception is thrown when stop() is called
/// - m_log_mgr.m_stopped is equal to TRUE
/// - m_log_mgr.m_pLogger is equal to nullptr after stop()
///
TEST_F(LogManagerTest, InitAlreadyStopped)
{
    // Check that init() succesfully initialized m_pLogger
    EXPECT_NO_THROW(m_log_mgr.init());
    ara::log::Logger* logger_ptr = m_log_mgr.m_pLogger;
    EXPECT_NE(nullptr, logger_ptr);

    // Call stop() and expect that logger cannot be initialized after
    EXPECT_NO_THROW(m_log_mgr.stop());
    EXPECT_NO_THROW(m_log_mgr.init());

    EXPECT_TRUE(m_log_mgr.m_stopped);
    EXPECT_EQ(nullptr, m_log_mgr.m_pLogger);
}

///
/// @brief Tests the behavior of getBaseFilename()
///
/// Expected:
/// - return value of getBaseFilename() is only the file name
///
TEST_F(LogManagerTest, GetBaseFileName)
{
    ara::core::String fileName = "LogManager_UT.cpp";
    ara::core::String fullPath = "tests/VRTE_UT/LogManager_UT/LogManager_UT.cpp";
    ara::core::String result   = m_log_mgr.getBaseFilename(fileName);
    ara::core::String result2  = m_log_mgr.getBaseFilename(fullPath);

    EXPECT_STREQ(fileName.c_str(), result.c_str());
    EXPECT_STREQ(fileName.c_str(), result2.c_str());
}

class LogStreamOperatorTestLogPrefix : public ::testing::TestWithParam<std::tuple<uint8_t, const char*, const char*, const char*, uint32_t>>
{
protected:
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
        m_log_mgr.m_pLogger = nullptr;
        m_log_mgr.m_stopped = false;
        ara::log::log_message = "";
    }
};

///
/// @brief Tests the behavior of LogStream operator<<
///
/// Expected:
/// - logged message is correct based on the specified parameters
/// - no exception is thrown
///
TEST_P(LogStreamOperatorTestLogPrefix, LogStreamOperator)
{
    const char *tag, *fn_name, *file_name;
    uint32_t line_no;
    uint8_t test_idx;

    std::tie(test_idx, tag, fn_name, file_name, line_no) = GetParam();

    // The expected log level to be logged based on the value of tag in log_prefix
    std::ostringstream expected_tag;
    expected_tag << "[ " << tag << " ]";
    // The expected function details to be logged if function name is defined in log_prefix
    std::ostringstream expected_function_details;
    expected_function_details << "log_manager_test_function():LogManager_UT.cpp:" << line_no;

    ara::log::Logger* logger = m_log_mgr.get_logger();
    EXPECT_NE(nullptr, logger);
    log_prefix prefix_parameter{tag, fn_name, file_name, line_no};

    ara::log::LogStream log_stream(ara::log::LogLevel::kVerbose, *logger);

    // Execute overloaded operator directly
    // Message will be stored in ara::log::log_message based on stubs
    EXPECT_NO_THROW(log_stream << prefix_parameter);

    ASSERT_FALSE(ara::log::log_message.empty());

    // Check that the log level passed in log_prefix is used in the log message
    auto tag_log_idx = ara::log::log_message.find(expected_tag.str());
    EXPECT_NE(std::string::npos, tag_log_idx);

    auto function_log_idx = ara::log::log_message.find(expected_function_details.str());
    // Expect that function name, file name and line number were not logged
    // in the case that the function name was not specified
    if ((fn_name == nullptr) || (fn_name[0] == '\0'))
    {
        EXPECT_EQ(std::string::npos, function_log_idx);
    }
    else
    {
        EXPECT_NE(std::string::npos, function_log_idx);
    }
}

///
/// @brief Tests the return value of overloaded operator<< of LogStream when:
///
/// 1. function name was defined in log_prefix
/// 2. function name is nullptr in log_prefix
/// 3. function name is an empty string in log_prefix
///
INSTANTIATE_TEST_SUITE_P(
    LogStreamOperator,
    LogStreamOperatorTestLogPrefix,
    ::testing::Values(std::make_tuple(0, "DEBUG", "log_manager_test_function", "LogManager_UT.cpp", static_cast<uint32_t>(180)),
                      std::make_tuple(1, "DEBUG", nullptr, nullptr, static_cast<uint32_t>(180)),
                      std::make_tuple(2, "DEBUG", "", nullptr, static_cast<uint32_t>(180))),
    [](const ::testing::TestParamInfo<LogStreamOperatorTestLogPrefix::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("HasFunctionName");
        testcase_str.push_back("NoFunctionName");
        testcase_str.push_back("BlankFunctionName");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
