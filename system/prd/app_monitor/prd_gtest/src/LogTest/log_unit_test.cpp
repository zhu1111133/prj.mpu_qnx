#include "TestMacros.hpp"
#include "gtest/gtest.h"

// under test
#include "log/Log.hpp"

#include "ExpectationsWrapper.hpp"

namespace prd
{
namespace testing
{

TEST(T_LOG, FormatNull)
{
    PRD_Log(Severity::INFO, nullptr);
    PRD_AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, nullptr);
}

TEST(T_LOG, LoggerOk)
{
    PRD_Log(Severity::INFO, "text");
    PRD_AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");
}

TEST(T_LOG, LoggerNoLogBelowSeverity)
{
    log::Logger logger;

    // EXPECT_CALL(IGetProcessName, get_process_name(::testing::_, ::testing::_))
    //     .Times(0);
    logger.set_loglevel(Severity::WARN);

    PRD_Log(Severity::INFO, "text");
    PRD_AppLog(Severity::INFO, AppInstId::FIRST_VALID_ID, "text");

    logger.set_loglevel(Severity::INFO);
}

TEST(T_LOG, FormatLog_INFO)
{
    ExpectationsWrapper expectationWaiter;
    log::Logger logger;
    logger.set_loglevel(Severity::DEBUG);
}

}
}
