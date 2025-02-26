/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "ObjectAllocator.hpp"
#include "VolatileTrustedContainerImpl.hpp"
#include "entry_point.h"
#include <memory>

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

using namespace api::utils;

class VolatileTrustedContainer_UT : public testing::Test
{
};

TEST_F(VolatileTrustedContainer_UT, GetIOInterface)
{
    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    auto ioif = std::make_unique<IOInterfaceImpl>(ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2);
    ASSERT_NE(ioif, nullptr);

    const auto expectedUsage = kAllowSignature;
    ioif->setAllowedUsage(expectedUsage);

    auto volatileContainer = std::make_unique<VolatileTrustedContainerImpl>(std::move(ioif));

    auto& ioiFromContainer = volatileContainer->GetIOInterface();
    ASSERT_EQ(ioiFromContainer.GetAllowedUsage(), expectedUsage);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
