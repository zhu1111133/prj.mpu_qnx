#include <gtest/gtest.h>

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{

TEST(CryptoLog, UnusedLogs)
{
    LOG_VERBOSE << "verbose";
    LOG_DEBUG << "debug";
    LOG_INFO << "info";
    LOG_WARN << "warning";
    LOG_ERROR << "error";
    LOG_FATAL << "fatal";
}

} // namespace ut
} // namespace crypto
} // namespace ara
