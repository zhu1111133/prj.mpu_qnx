#include "gtest/gtest.h"

#include "vsmprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(VsmProviderTest, ConstructStartStopAndVehicleCheck)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    auto event = std::make_shared<swupdate::com::Event>();
    ::ara::com::InstanceIdentifier instance("1");

    VsmProvider provider(paraRef, event, instance, ::ara::com::MethodCallProcessingMode::kEvent);
    provider.start();

    auto f = provider.VehicleCheck(true);
    f.wait();

    provider.stop();
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
