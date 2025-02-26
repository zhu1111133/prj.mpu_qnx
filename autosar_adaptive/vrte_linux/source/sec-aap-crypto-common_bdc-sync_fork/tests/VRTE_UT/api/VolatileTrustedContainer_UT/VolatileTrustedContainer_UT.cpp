#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "VolatileTrustedContainerImpl.hpp"
#include "entry_point.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

using namespace api::utils;

TEST(VolatileTrustedContainerImpl, GetIOInterface)
{
    ipc::ut::IpcHelper ioiIpc{ipc::CtxID::IoInterface};
    IOInterfaceImpl* ioif = new IOInterfaceImpl{ipc::Connection::Uptr{ioiIpc.mMock}, 1, 2};
    ASSERT_NE(ioif, nullptr);

    const auto expectedUsage = kAllowSignature;
    ioif->setAllowedUsage(expectedUsage);

    VolatileTrustedContainerImpl volatileContainer{static_cast<IOInterface::Uptr>(ioif)};

    auto& ioiFromContainer = volatileContainer.GetIOInterface();
    ASSERT_EQ(ioiFromContainer.GetAllowedUsage(), expectedUsage);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara