/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

#include "CryptoLog.hpp"
#include "IpcHelper.hpp"
#include "MockICryptoProviderRegistry.hpp"
#include "entrypoint/CryptoProviderRegistry.hpp"
#include "entrypoint/CryptoProviderRegistryFactory.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{
class EntrypointCryptoProviderRegistry : public testing::Test
{
protected:
    void SetUp() override
    {
        GlobalMemoryPool::get().initialize(128UL);
    }

    void TearDown() override
    {
        GlobalMemoryPool::get().deinitialize();
    }
};

TEST_F(EntrypointCryptoProviderRegistry, InitFails_GetProviderIdReturnsError)
{
    ipc::ut::IpcConnectionFactoryTargetMemErrorCode obj{CryptoErrc::kRuntimeFault};
    CryptoProviderRegistry r;
    r.Init();

    auto id = r.GetProviderId("ispec1");
    ASSERT_FALSE(id.HasValue());
    EXPECT_EQ(id.Error(), CryptoErrc::kRuntimeFault);
}

TEST_F(EntrypointCryptoProviderRegistry, InitFails_ConnectionFails)
{
    CryptoProviderRegistry r;

    ipc::ut::IpcConnectionFactoryWillReturnNull o;

    auto result = r.Init();
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << result.Error().Message();
}

TEST_F(EntrypointCryptoProviderRegistry, Init_DecodeFails)
{
    const std::string invalidEncoding{"aaaa,"};

    ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOutSz_1 = invalidEncoding.size();
    memcpy(ipc::ut::ipcConnectionFactoryTargetMem.buffType.inOut_1.data(),
           invalidEncoding.data(),
           invalidEncoding.size());

    CryptoProviderRegistry r;
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId)
{
    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 1;
    ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;

    CryptoProviderRegistry r;
    r.Init();

    auto id = r.GetProviderId("ispec1");
    ASSERT_TRUE(id);
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(1));

    r.Deinit();
    r.Init();

    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 2;

    id = r.GetProviderId("ispec2");
    ASSERT_TRUE(id);
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(2));
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_ObjUnitialized)
{
    CryptoProviderRegistry r;
    ipc::ut::IpcConnectionFactoryGetTargetMemWillFail getTargetMemFail;

    r.Init();
    auto result = r.GetProviderId("ispec1");
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << result.Error().Message();
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_GetTargetMem_Fail)
{
    CryptoProviderRegistry r;
    ipc::ut::IpcConnectionFactoryGetTargetMemWillFail getTargetMemFail;

    auto id = r.GetProviderId("ispec1");
    ASSERT_FALSE(id) << id.Error().Message();
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_Safemem_Copy_Fails)
{
    CryptoProviderRegistry r;

    ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 1;

    // String of length > Max size of IPC data
    std::vector<char> ispecStr;
    ispecStr.resize(ipc::MAX_SHM_SIZE + 2);
    memset(ispecStr.data(), 'x', ispecStr.size());
    ispecStr.back() = 0;

    auto id = r.GetProviderId(ispecStr.data());
    ASSERT_FALSE(id);
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_Copy_Fails)
{
    CryptoProviderRegistry r;

    ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 1;

    r.Init();

    // String of length > Max size of IPC data
    std::vector<char> ispecStr;
    ispecStr.resize(ipc::MAX_SHM_SIZE + 2);
    memset(ispecStr.data(), 'x', ispecStr.size());
    ispecStr.back() = 0;

    auto id = r.GetProviderId(ispecStr.data());
    ASSERT_FALSE(id);
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_Cached)
{
    CryptoProviderRegistry r;
    r.Init();

    ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 1;

    auto id = r.GetProviderId("ispec1");
    ASSERT_TRUE(id) << id.Error().Message();
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(1));

    id = r.GetProviderId("ispec1");
    ASSERT_TRUE(id) << id.Error().Message();
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(1));

    r.Deinit();
    r.Init();

    ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 2;

    id = r.GetProviderId("ispec2");
    ASSERT_TRUE(id) << id.Error().Message();
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(2));

    id = r.GetProviderId("ispec2");
    ASSERT_TRUE(id) << id.Error().Message();
    ASSERT_EQ(*id, static_cast<ipc::crypto_providers::CryptoProviderId>(2));
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_UninitializedContext)
{
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    CryptoProviderRegistry r;

    auto id = r.GetProviderId("bla/bla/foo_bar");
    ASSERT_FALSE(id);
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_RequestFail)
{
    CryptoProviderRegistry r;

    ipc::ut::IpcConnectionFactorySendWillFail obj;

    auto id = r.GetProviderId("ispec1");
    ASSERT_FALSE(id);
}

TEST_F(EntrypointCryptoProviderRegistry, GetProviderId_CacheFull)
{
    std::array<core::String, CryptoProviderRegistry::kMaxCacheLen + 1> ispecs{};
    for (size_t i = 0; i < ispecs.size(); ++i)
    {
        ispecs[i] = core::to_string(i);
    }

    CryptoProviderRegistry r;

    auto initResult = r.Init();
    ASSERT_TRUE(initResult) << initResult.Error().Message();

    for (size_t i = 0; i < ispecs.size(); ++i)
    {
        ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
        ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = (uint16_t)(i + 42); // add a random value

        // get unknown ispec
        auto id1 = r.GetProviderId(ispecs[i].c_str());
        ASSERT_TRUE(id1);

        ipc::ut::ipcConnectionFactoryTargetMem.ErrorCode = CryptoErrc::kNoError;
        ipc::ut::ipcConnectionFactoryTargetMem.u16_1 = 0;

        // get cached ispec
        auto id2 = r.GetProviderId(ispecs[i].c_str());
        ASSERT_TRUE(id2);

        // check that both calls return same ID
        ASSERT_EQ(*id1, *id2);
    }
}

TEST_F(EntrypointCryptoProviderRegistry, Factory)
{
    CryptoProviderRegistryFactory::GetInstance();
}

} // namespace ut
} // namespace crypto
} // namespace ara
