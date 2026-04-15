#include "gtest/gtest.h"

#include "proxymanager.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(ProxyManagerTest, ConstructAndStartStop)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    ProxyManager proxyManager(paraRef);
    proxyManager.startFindService(1U);
    proxyManager.stopFindService();

    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
