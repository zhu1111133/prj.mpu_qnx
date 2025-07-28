#include "gtest/gtest.h"

#include "IpcHelper.hpp"
#include "entrypoint/CryptoProviderRegistry.hpp"
#include "entrypoint/CryptoProviderRegistryFactory.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{

TEST(EntrypointCryptoProviderRegistry, GetProviderId)
{
    const std::string invalidEncoding{"ispec1:1,ispec2:2,"};

    ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOutSz_1 = invalidEncoding.size();
    memcpy(ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOut_1.data(),
           invalidEncoding.data(),
           invalidEncoding.size());

    CryptoProviderRegistry r;

    auto id = r.GetProviderId(core::InstanceSpecifier{"bla/bla/foo_bar"});
    ASSERT_FALSE(id);

    id = r.GetProviderId(core::InstanceSpecifier{"ispec1"});
    ASSERT_TRUE(id) << id.Error().Message();
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(1));
}

TEST(EntrypointCryptoProviderRegistry, Init_IpcConnectionCreationFails)
{
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    CryptoProviderRegistry r;
}

TEST(EntrypointCryptoProviderRegistry, Init_GetProvidersFails)
{
    ipc::ut::IpcConnectionFactoryTargetMemErrorCode obj{CryptoErrc::kRuntimeFault};
    CryptoProviderRegistry r;
}

TEST(EntrypointCryptoProviderRegistry, Init_DecodeFails)
{
    const std::string invalidEncoding{"aaaa,"};

    ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOutSz_1 = invalidEncoding.size();
    memcpy(ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOut_1.data(),
           invalidEncoding.data(),
           invalidEncoding.size());

    CryptoProviderRegistry r;
}

TEST(EntrypointCryptoProviderRegistry, Factory)
{
    CryptoProviderRegistryFactory::GetInstance();
}

} // namespace ut
} // namespace crypto
} // namespace ara
