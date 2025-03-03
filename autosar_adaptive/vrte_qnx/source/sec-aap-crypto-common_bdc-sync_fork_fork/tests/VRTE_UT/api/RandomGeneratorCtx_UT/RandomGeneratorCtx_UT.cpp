/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "AlgIdMapping.hpp"
#include "IpcHelper.hpp"
#include "MockSecretSeed.hpp"
#include "MockSymmetricKey.hpp"
#include "RandomGeneratorCtxImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

class RandomGeneratorCtx_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(RandomGeneratorCtx_UT, Generate)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::size_t expectedSize = 100;

    ipc.mTargetMem->buffType.inOutSz_2 = expectedSize;

    auto res = ctx.Generate(expectedSize).Value();

    EXPECT_EQ(res.size(), expectedSize);
}

TEST_F(RandomGeneratorCtx_UT, Generate_Local_kUnitializedCtx)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::size_t expectedSize = 0;

    auto res = ctx.Generate(expectedSize);

    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST_F(RandomGeneratorCtx_UT, Generate_Global_kBusyResource)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_GLOBAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    std::uint32_t count = 100;

    auto resu = ctx.Generate(count);

    ASSERT_TRUE(resu.CheckError(CryptoErrorDomain::Errc::kBusyResource));
}

TEST_F(RandomGeneratorCtx_UT, GenerateIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = ctx.Generate(23);
    ASSERT_FALSE(res);

    // this will come from ctx dtor
    EXPECT_CALL(*ipc.mMock, Send);
}

TEST_F(RandomGeneratorCtx_UT, CtorAndDtorFail)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};

    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};
}

TEST_F(RandomGeneratorCtx_UT, CtorAndDtorFail_WrongAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};

    RandomGeneratorCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(RandomGeneratorCtx_UT, IsInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ctx.MyProvider();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(RandomGeneratorCtx_UT, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_TRUE(ctx.GetExtensionService());
}

TEST_F(RandomGeneratorCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    const auto algId = CtxAlgId::RNG_LOCAL;
    RandomGeneratorCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto id = ctx.GetCryptoPrimitiveId();

    EXPECT_TRUE(id);
    EXPECT_EQ(id->GetPrimitiveId(), algId);
    EXPECT_EQ(id->GetPrimitiveName(), AlgNameFromId(algId));
}

TEST_F(RandomGeneratorCtx_UT, Seed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> seed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    auto res = ctx.Seed(seed);
    EXPECT_TRUE(res);
}

TEST_F(RandomGeneratorCtx_UT, SeedError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> seed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Test error in IPC
    ipc.Send_SetOnce(false);
    auto res = ctx.Seed(seed);
    EXPECT_FALSE(res);
    ipc.Send_SetOnce(true);
}

TEST_F(RandomGeneratorCtx_UT, SecretSeed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};
    EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(ara::crypto::kAlgIdAny));

    auto res = ctx.Seed(seed);
    EXPECT_FALSE(res);

    EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(ara::crypto::kAllowRngInit));

    res = ctx.Seed(seed);
    EXPECT_TRUE(res);
}

TEST_F(RandomGeneratorCtx_UT, SetKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(ara::crypto::kAlgIdAny));

    auto res = ctx.SetKey(key);
    EXPECT_FALSE(res);

    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(ara::crypto::kAllowRngInit));

    res = ctx.SetKey(key);
    EXPECT_TRUE(res);
}

TEST_F(RandomGeneratorCtx_UT, AddEntropy)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> entropy{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto res = ctx.AddEntropy(entropy);
    EXPECT_TRUE(res);
}

TEST_F(RandomGeneratorCtx_UT, GlobalRNG)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_GLOBAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> buffer{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    auto res = ctx.Seed(buffer);
    EXPECT_FALSE(res);

    MockSecretSeed seed;
    res = ctx.Seed(seed);
    EXPECT_FALSE(res);

    MockSymmetricKey key;
    res = ctx.SetKey(key);
    EXPECT_FALSE(res);

    res = ctx.AddEntropy(buffer);
    EXPECT_FALSE(res);
}

TEST_F(RandomGeneratorCtx_UT, AddEntropyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.sendReadOnlyMemRegion(ipc::ReqID::RngAddEntropy, {});
    ASSERT_FALSE(res);
}

TEST_F(RandomGeneratorCtx_UT, GenerateMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.rngGenerate(12, KeyAlgId::kAes128);
    ASSERT_FALSE(res);
}

TEST_F(RandomGeneratorCtx_UT, isGlobalRngInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);
    auto res = h.isGlobalRngInit();
    ASSERT_FALSE(res);
}

TEST_F(RandomGeneratorCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    auto ctx =
        new RandomGeneratorCtxImpl{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
