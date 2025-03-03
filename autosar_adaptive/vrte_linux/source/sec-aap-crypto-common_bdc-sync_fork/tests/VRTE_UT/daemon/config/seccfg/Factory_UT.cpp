#include <gtest/gtest.h>

#include "config/seccfg/Factory.hpp"
#include <string.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
TEST(DaemonConfigSeccfgFactory, All)
{
    ara::crypto::daemon::config::seccfg::GetInstance("");
}
} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
