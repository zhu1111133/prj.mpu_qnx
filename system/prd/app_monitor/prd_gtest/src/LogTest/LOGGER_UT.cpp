#include "TestMacros.hpp"
#include "gtest/gtest.h"
// under test
#include "log/Log.hpp"
namespace prd
{
namespace testing
{

TEST(T_LOG_LOGGER, log)
{
    log::Logger logger;
    std::string msg;

    logger.Log(Severity::DEBUG, msg);
    logger.Log(Severity::INFO, msg);
    logger.Log(Severity::WARN, msg);
    logger.Log(Severity::ERROR, msg);

    
}

}
}
