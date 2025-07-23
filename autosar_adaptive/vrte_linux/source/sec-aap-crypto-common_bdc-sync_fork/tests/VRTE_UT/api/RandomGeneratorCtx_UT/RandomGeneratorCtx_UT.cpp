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

TEST(RandomGeneratorCtx, Generate)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::size_t expectedSize = 100;

    ipc.mTargetMem->buffType.inOutSz_2 = expectedSize;

    auto res = ctx.Generate(expectedSize).Value();

    EXPECT_EQ(res.size(), expectedSize);
}

TEST(RandomGeneratorCtx, GenerateIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto res = ctx.Generate(23);
    ASSERT_FALSE(res);

    // this will come from ctx dtor
    EXPECT_CALL(*ipc.mMock, Send);
}

TEST(RandomGeneratorCtx, CtorAndDtorFail)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};

    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};
}

TEST(RandomGeneratorCtx, IsInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST(RandomGeneratorCtx, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_TRUE(ctx.GetExtensionService());
}

TEST(RandomGeneratorCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    const auto algId = CtxAlgId::RNG_LOCAL;
    RandomGeneratorCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto id = ctx.GetCryptoPrimitiveId();

    EXPECT_TRUE(id);
    EXPECT_EQ(id->GetPrimitiveId(), algId);
    EXPECT_EQ(id->GetPrimitiveName(), AlgNameFromId(algId));
}

TEST(RandomGeneratorCtx, Seed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> seed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    auto res = ctx.Seed(seed);
    EXPECT_TRUE(res);
}

TEST(RandomGeneratorCtx, SeedError)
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

TEST(RandomGeneratorCtx, SecretSeed)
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

TEST(RandomGeneratorCtx, SetKey)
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

TEST(RandomGeneratorCtx, AddEntropy)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxImpl ctx{CtxAlgId::RNG_LOCAL, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::vector<std::uint8_t> entropy{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto res = ctx.AddEntropy(entropy);
    EXPECT_TRUE(res);
}

TEST(RandomGeneratorCtx, GlobalRNG)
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

TEST(RandomGeneratorCtx, AddEntropyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.sendReadOnlyMemRegion(ipc::ReqID::RngAddEntropy, {});
    ASSERT_FALSE(res);
}

TEST(RandomGeneratorCtx, GenerateMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.rngGenerate(12, KeyAlgId::kAes128);
    ASSERT_FALSE(res);
}

TEST(RandomGeneratorCtx, isGlobalRngInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::RngCtx};
    RandomGeneratorCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);
    auto res = h.isGlobalRngInit();
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
