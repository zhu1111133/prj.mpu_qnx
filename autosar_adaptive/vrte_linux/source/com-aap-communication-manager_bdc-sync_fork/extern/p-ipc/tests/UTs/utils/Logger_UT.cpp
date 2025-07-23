
#include "pipc/Logger.hpp"

#include <gtest/gtest.h>
#include <iomanip>

namespace test
{
namespace utils_ut
{
TEST(Logger_UT, LogMessageTest)
{
    PIPC_LOG_VERBOSE() << "Verbose logging." << std::endl;
    PIPC_LOG_DEBUG() << "Debug logging." << std::endl;
    PIPC_LOG_INFO() << "Info logging." << std::endl;
    PIPC_LOG_WARN() << "Warning logging." << std::endl;
    PIPC_LOG_ERROR() << "Error logging." << std::endl;
    PIPC_LOG_FATAL() << "Fatal logging." << std::endl;
}
} // namespace utils_ut
} // namespace test
