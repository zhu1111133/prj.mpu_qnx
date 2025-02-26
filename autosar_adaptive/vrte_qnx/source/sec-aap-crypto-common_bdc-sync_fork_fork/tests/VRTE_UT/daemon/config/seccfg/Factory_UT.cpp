#include <gtest/gtest.h>

#include "config/seccfg/Factory.hpp"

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
    config::seccfg::GetKeyManagerConfigInstance("");
    config::seccfg::GetPersistantKeyManagerInstance();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
