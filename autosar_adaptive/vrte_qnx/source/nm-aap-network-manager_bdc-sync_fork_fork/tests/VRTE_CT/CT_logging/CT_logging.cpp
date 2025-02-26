#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <typeinfo>

#include <LogManager.h>
#include "ara/log/sync.h"
#include "ara/log/logger.h"
#include <thread>

using ::testing::_;
using ::testing::Return;
using ::testing::DefaultValue;

/// @defgroup CT_logging_Tests logging tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_logging
///     :id: TS_CT_logging
///     :status: accepted
///     :tests: SC_NM_LOGGING
///     :tags: test_interface
///
///         **Test Design**
///             Testing that logging component is working correctly.
///
///         .. doxygengroup:: CT_logging_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
// target
extern CLogManager s_logManager;
uint32_t Called_AraLog_CreateLogger{0}; // Number of times called
}
namespace ara{
namespace log{
ara::log::Logger s_araLogger{"dummy","dummy", ara::log::LogLevel::kVerbose};
Logger& CreateLogger(ara::core::StringView, ara::core::StringView) noexcept
{
    ++nm::Called_AraLog_CreateLogger;
    return s_araLogger;
}
void Sync()
{
}
} // namespace log
} // namespace ara

using namespace nm;

class CT_logging : public testing::Test
{
public:
    CT_logging()
    {
    }

    virtual void SetUp()
    {
        Called_AraLog_CreateLogger = 0;
    }
    virtual void TearDown()
    {
    }
};

/// @addtogroup CT_logging_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The logging component initialized.**
///
/// **Test Steps**
///     1. Call CLogManager::init()
///     2. Call CLogManager::getLogger()
///
/// **Expected Result:**
///     | Step1: Called ara::log::CreateLogger() once
///     | Step2: Returned the instance created by Step1
///
/// @endverbatim
TEST(CT_logging, Init)
{
    /////////////////////////////////////////////////
    // Step1: Call CLogManager::init()
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(s_logManager.init());
    EXPECT_EQ(1, Called_AraLog_CreateLogger);

    /////////////////////////////////////////////////
    // Step2: Call CLogManager::getLogger()
    /////////////////////////////////////////////////
    EXPECT_EQ(&ara::log::s_araLogger, s_logManager.getLogger());
}

/// @addtogroup CT_logging_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The logging component works correctly for ara::log::LogLevel::kVerbose.**
///
/// **Test Steps**
///     1. Output ara::log::LogLevel::kVerbose log, like other component uses
///
/// **Expected Result:**
///     | Step1: Called ara::log::logger::LogVerbose() once
///     | Step2: Called ara::log::LogStream& operator<<(const char*) with argument expected string
///
/// @endverbatim
TEST(CT_logging, Verbose)
{
    ara::log::LogStream retLogStream;
    DefaultValue<ara::log::LogStream&>::Set(retLogStream);
    EXPECT_CALL(ara::log::s_araLogger, LogVerbose()).Times(1);

    /////////////////////////////////////////////////
    // Step1: Logoutput ara::log::LogLevel::kVerbose
    /////////////////////////////////////////////////
    s_logManager.getLogger()->LogVerbose()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "CT_logging_Test for Vervose";
    auto rcvStrList = retLogStream.getRcvStrList();
    EXPECT_TRUE(strstr(rcvStrList.at(0).c_str(), "[ pid:"));
    EXPECT_STREQ("CT_logging_Test for Vervose", rcvStrList.at(1).c_str());
}

/// @addtogroup CT_logging_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The logging component terminated.**
///
/// **Test Steps**
///     1. Call CLogManager::~CLogManager()
///
/// **Expected Result:**
///     | Step1: Called the logging component destructor without error(does not affect other components)
///
/// @endverbatim
TEST(CT_logging, Terminate)
{
    /////////////////////////////////////////////////
    // Step1: Call CLogManager::~CLogManager()
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(s_logManager.~CLogManager());
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    // Wait 150ms for finish
    std::this_thread::sleep_for(std::chrono::milliseconds(150));

    return ret;
}
