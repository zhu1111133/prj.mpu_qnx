#include "gtest/gtest.h"

#include "vdaprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(VdaProviderTest, ConstructStartStopAndBasicRequest)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    auto event = std::make_shared<swupdate::com::Event>();
    ::ara::com::InstanceIdentifier instance("1");

    VdaProvider provider(paraRef, event, instance, ::ara::com::MethodCallProcessingMode::kEvent);
    provider.start();

    auto f = provider.AllowCampaign();
    f.wait();

    provider.stop();
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
