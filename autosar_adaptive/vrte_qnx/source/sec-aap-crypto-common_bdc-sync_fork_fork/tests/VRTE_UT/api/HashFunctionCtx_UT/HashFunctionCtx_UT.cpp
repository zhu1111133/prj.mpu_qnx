/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "MockDigestService.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "ObjectAllocator.hpp"
#include "ara/core/array.h"
#include "crypto_error_domain.h"
#include "entry_point.h"
#include "mem_region.h"
#include <cstdint>
#include <limits>

using namespace api::utils;

static const uint8_t kMessage[32]{
    0x71, 0x07, 0xf6, 0x95, 0x02, 0x2a, 0x78, 0x2b, 0xf6, 0x9f, 0x0b, 0xaa, 0x55, 0xc2, 0xf2, 0x94,
    0x39, 0xaa, 0x8a, 0x14, 0xef, 0x49, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f,
};

ara::crypto::ReadOnlyMemRegion memRegion{kMessage, sizeof(kMessage)};

ara::crypto::ReadOnlyMemRegion memRegionInvalid{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
namespace
{
const int kCryShaDigestSize = 20;
const int kCryShA224DigestSize = 28;
const int kCryShA256DigestSize = 32;
const int kCryShA384DigestSize = 48;
const int kCryShA512DigestSize = 64;

} // namespace

class HashFunctionCtx_UT : public testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        free(mMem);
    }
};

TEST_F(HashFunctionCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    hashFunction.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(HashFunctionCtx_UT, isInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    bool isInit = hashFunction.IsInitialized();
    ASSERT_TRUE(isInit);
}

TEST_F(HashFunctionCtx_UT, GetDigestService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto digetService = hashFunction.GetDigestService();
    ASSERT_NE(nullptr, digetService);
}

TEST_F(HashFunctionCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = hashFunction.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(HashFunctionCtx_UT, GetConnectionID)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto connectionId = hashFunction.GetConnectionID();
    ASSERT_EQ(0x00, connectionId);
}

TEST_F(HashFunctionCtx_UT, Start_NotEmptyMemRegion)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegion);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_MemRegion_hashNotInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto isStarted = hashFunction.Start(memRegionInvalid);

    EXPECT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_MemRegion_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_NoParameter_hashNotInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto isStarted = hashFunction.Start();

    EXPECT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_No_Parameter_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start();

    ASSERT_TRUE(isStarted.HasValue()) << "Error: " << isStarted.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Start_SecretSeed_NotEmptySeed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));

    auto isStarted = hashFunction.Start(seed);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_SecretSeed_HashNotInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

    ipc.Send_SetOnce(false);

    auto isStarted = hashFunction.Start(seed);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Start_SecretSeed_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

    auto isStarted = hashFunction.Start(seed);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_RestrictedObject_ProcessNotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object{};
    auto isUpdated = hashFunction.Update(object);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_RestrictedObject_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object{};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted);

    ipc.Send_SetOnce(false);

    auto isUpdated = hashFunction.Update(object);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_RestrictedObject_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object{};
    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSecretSeed;
    identifier.mHandleId = 1;

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted);

    EXPECT_CALL(object, GetObjectId).WillOnce(Return(identifier));

    auto isUpdated = hashFunction.Update(object);

    ASSERT_TRUE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_MemRegion_ProcessNotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isUpdated = hashFunction.Update(memRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_MemRegion_hashNotUpdated)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    ipc.Send_SetOnce(false);
    auto isUpdated = hashFunction.Update(memRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_MemRegion_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);

    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_uint8_t_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    std::uint8_t in = 0x00;

    auto isUpdated = hashFunction.Update(in);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_uint8_t_hashNotUpdated)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    ipc.Send_SetOnce(false);

    std::uint8_t in = 0x00;

    auto isUpdated = hashFunction.Update(in);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Update_unit8t_t_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    std::uint8_t in = 0x00;

    auto isUpdated = hashFunction.Update(in);

    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());
}

TEST_F(HashFunctionCtx_UT, Finish_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isFinished = hashFunction.Finish();

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isFinished.HasValue());
}

TEST_F(HashFunctionCtx_UT, Finish_NotUpdated)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isFinished = hashFunction.Finish();

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));
    ASSERT_FALSE(isFinished.HasValue());
}

TEST_F(HashFunctionCtx_UT, Finish_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ipc.Send_SetOnce(false);

    auto isFinished = hashFunction.Finish();

    ASSERT_TRUE(isFinished.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isFinished.HasValue());
}

TEST_F(HashFunctionCtx_UT, Finish_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ipc.mTargetMem->buffType.inOutSz_2 = 20;

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());
}

TEST_F(HashFunctionCtx_UT, Finish_CalledTwice)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ipc.mTargetMem->buffType.inOutSz_2 = 20;

    auto isFinished = hashFunction.Finish();

    isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue()) << "Error : " << isFinished.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Digest_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto digest = hashFunction.GetDigest();

    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
    ASSERT_FALSE(digest.HasValue());
}

TEST_F(HashFunctionCtx_UT, Digest_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    ipc.Send_SetOnce(false);

    auto digest = hashFunction.GetDigest();

    ASSERT_TRUE(digest.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(digest.HasValue());
}

TEST_F(HashFunctionCtx_UT, Digest_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    auto digest = hashFunction.GetDigest();
    ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
    ASSERT_TRUE(digest.HasValue());
}

TEST_F(HashFunctionCtx_UT, Digest_Offset_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    const std::size_t offset = 4096;
    {
        auto digest = hashFunction.GetDigest(offset);
        ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
        ASSERT_TRUE(digest->empty());
    }

    {
        ara::core::Array<uint8_t, 20> out{};
        auto res = hashFunction.GetDigest(out, offset);
        ASSERT_TRUE(res) << "Error : " << res.Error().Message();
        ASSERT_EQ(*res, 0);
    }
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_SHA_1)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, kCryShaDigestSize);
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_SHA_224)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_224, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, kCryShA224DigestSize);
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_SHA_256)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_256, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, kCryShA256DigestSize);
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_SHA_384)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_384, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, kCryShA384DigestSize);
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_SHA_512)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_512, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, kCryShA512DigestSize);
}

TEST_F(HashFunctionCtx_UT, digestSizeFromAlgId_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{KeyAlgId::kRsa3072, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();
    EXPECT_EQ(size, 0);
}

TEST_F(HashFunctionCtx_UT, Start_kMissingArgument)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunction{KeyAlgId::kRsa3072, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto err = hashFunction.Start();
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kMissingArgument));
}

TEST_F(HashFunctionCtx_UT, Start_kUnsupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_512, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    std::uint8_t arr[32];
    auto err = hashFunction.Start({arr});
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kUnsupported));

    NiceMock<MockSecretSeed> seed{};
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));
    err = hashFunction.Start(seed);
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(HashFunctionCtx_UT, Start_kInvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunction{KeyAlgId::kRsa3072, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion memRegionEmpty;

    auto err = hashFunction.Start(memRegionEmpty);
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));

    NiceMock<MockSecretSeed> seed{};
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));
    err = hashFunction.Start(seed);
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));
}

TEST_F(HashFunctionCtx_UT, StartWithIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    const std::array<uint8_t, 8> buf{};
    auto res = h.Start(buf);
    ASSERT_TRUE(res);
}

TEST_F(HashFunctionCtx_UT, StartWithIvMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> buf;
    buf.resize(ipc::MAX_SHM_SIZE + 1);
    auto res = h.Start(buf);
    ASSERT_FALSE(res);
}

TEST_F(HashFunctionCtx_UT, UpdateMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.Update({});
    ASSERT_FALSE(res);
}

TEST_F(HashFunctionCtx_UT, GetDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = ipc::MAX_SHM_SIZE + 1;
    auto res = h.GetDigest(0);
    ASSERT_FALSE(res);
}

TEST_F(HashFunctionCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    auto* ctx = new HashFunctionCtxImpl{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

TEST_F(HashFunctionCtx_UT, FinishWithMemRegion_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = ctx.Start(ReadOnlyMemRegion{});
    ASSERT_TRUE(isStarted) << isStarted.Error().Message();

    auto isUpdated = ctx.Update(kMessage);
    ASSERT_TRUE(isUpdated) << isUpdated.Error().Message();

    constexpr size_t digestSize = 20;

    ipc.mTargetMem->buffType.inOutSz_2 = digestSize;
    memset(ipc.mTargetMem->buffType.inOut_2.data(), 42, digestSize);

    std::array<uint8_t, digestSize> digest{};

    // 1st call
    {
        auto finishResult = ctx.Finish(digest);
        ASSERT_TRUE(finishResult) << finishResult.Error().Message();

        ASSERT_TRUE(ctx.GetDigestService()->IsFinished());

        ASSERT_EQ(*finishResult, digestSize);
        ASSERT_TRUE(bytes::eq(digest, {ipc.mTargetMem->buffType.inOut_2.data(), digestSize}));
    }

    // 2nd call
    {
        auto finishResult = ctx.Finish(digest);
        ASSERT_TRUE(finishResult) << finishResult.Error().Message();

        ASSERT_TRUE(ctx.GetDigestService()->IsFinished());

        ASSERT_EQ(*finishResult, digestSize);
        ASSERT_TRUE(bytes::eq(digest, {ipc.mTargetMem->buffType.inOut_2.data(), digestSize}));
    }
}

TEST_F(HashFunctionCtx_UT, FinishWithMemRegion_Errors)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    constexpr size_t digestSize = 20;
    std::array<uint8_t, digestSize> digest{};

    // start not called
    {
        auto finishResult = ctx.Finish(digest);
        ASSERT_FALSE(finishResult);
    }

    auto isStarted = ctx.Start(ReadOnlyMemRegion{});
    ASSERT_TRUE(isStarted) << isStarted.Error().Message();

    auto isUpdated = ctx.Update(kMessage);
    ASSERT_TRUE(isUpdated) << isUpdated.Error().Message();

    // ipc fails
    {
        ipc.Send_SetOnce(false);
        auto finishResult = ctx.Finish(digest);
        ASSERT_FALSE(finishResult);
    }
}

TEST_F(HashFunctionCtx_UT, GetDigestWithMemRegion_Errors)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = ctx.Start(ReadOnlyMemRegion{});
    ASSERT_TRUE(isStarted) << isStarted.Error().Message();

    auto isUpdated = ctx.Update(kMessage);
    ASSERT_TRUE(isUpdated) << isUpdated.Error().Message();

    constexpr size_t digestSize = 20;
    std::array<uint8_t, digestSize> digest{};

    // finish not called
    {
        auto getDigestResult = ctx.GetDigest(digest);
        ASSERT_FALSE(getDigestResult);
    }

    auto finishResult = ctx.Finish(digest);
    ASSERT_TRUE(finishResult) << finishResult.Error().Message();

    // ipc fails
    {
        ipc.Send_SetOnce(false);
        auto getDigestResult = ctx.GetDigest(digest);
        ASSERT_FALSE(getDigestResult);
    }

    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(true));

    // backend returns digest size too big
    {
        ipc.mTargetMem->buffType.inOutSz_2 = 1000;
        auto getDigestResult = ctx.GetDigest(digest);
        ASSERT_FALSE(getDigestResult);
    }
}

TEST_F(HashFunctionCtx_UT, Hash_NotEmptyIV_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Array<uint8_t, 20> out{};
    auto hashResult = hashFunction.Hash(memRegion, 0, out, memRegionInvalid);
    ASSERT_TRUE(hashResult.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(HashFunctionCtx_UT, Hash_EmptyIV)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Array<uint8_t, 20> out{};
    auto hashResult = hashFunction.Hash(memRegion, 0, out, ReadOnlyMemRegion{});
    ASSERT_FALSE(hashResult);
}

TEST_F(HashFunctionCtx_UT, Hash_WithIvMemCopy)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Array<uint8_t, 20> out{};
    std::vector<uint8_t> buf;
    buf.resize(ipc::MAX_SHM_SIZE + 1);
    auto res = h.Hash(memRegion, 0, out, buf);
    ASSERT_FALSE(res);

    buf.resize(10);
    res = h.Hash(memRegion, 0, out, buf);
}

TEST_F(HashFunctionCtx_UT, Hash_InputDataMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Array<uint8_t, 20> out{};
    std::vector<uint8_t> buf;
    buf.resize(ipc::MAX_SHM_SIZE + 1);
    auto res = h.Hash(buf, 0, out, ara::core::nullopt);
    ASSERT_FALSE(res);
}

TEST_F(HashFunctionCtx_UT, Hash_IpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);
    ara::core::Array<uint8_t, 20> out{};

    auto hashResult = hashFunction.Hash(memRegion, 0, out, ara::core::nullopt);

    EXPECT_TRUE(hashResult.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(hashResult.HasValue());
}

TEST_F(HashFunctionCtx_UT, Hash_OutDataMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Array<uint8_t, 20> out{};
    // backend returns digest size too big
    ipc.mTargetMem->buffType.inOutSz_3 = 30;

    auto res = ctx.Hash(memRegion, 0, out, ara::core::nullopt);
    ASSERT_FALSE(res);
}

TEST_F(HashFunctionCtx_UT, Hash_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl ctx{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_3 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_3.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_3);
    ara::core::Array<uint8_t, 20> out{};

    auto res = ctx.Hash(memRegion, 0, out, ara::core::nullopt);
    ASSERT_TRUE(res) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(*res, 9);
}

TEST_F(HashFunctionCtx_UT, Hash_InsufficientCapacityWithFullBytes)
{
    HashFunctionCtxHandler h{};
    DigestServiceImpl ds{CtxAlgId::SHA_1, h};
    ErrorHandlerHashFunctionCtx eh(CtxAlgId::SHA_1, ds);

    const auto result = eh.ValidateHash(32, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInsufficientCapacity)) << result.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Hash_InsufficientCapacityWithPartialLastByte)
{
    HashFunctionCtxHandler h{};
    DigestServiceImpl ds{CtxAlgId::SHA_1, h};
    ErrorHandlerHashFunctionCtx eh(CtxAlgId::SHA_1, ds);

    const auto result = eh.ValidateHash(24, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInsufficientCapacity)) << result.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Hash_IvNeededButNotProvided)
{
    HashFunctionCtxHandler h{};
    DigestServiceImpl ds{CtxAlgId::GMAC_AES_128, h};
    ErrorHandlerHashFunctionCtx eh(CtxAlgId::SHA_1, ds);

    core::Array<uint8_t, 128> dataOut{};
    const auto result = eh.ValidateHash(32, dataOut, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kMissingArgument)) << result.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Hash_InvalidIvSize)
{
    HashFunctionCtxHandler h{};
    DigestServiceImpl ds{CtxAlgId::GMAC_AES_128, h};
    ErrorHandlerHashFunctionCtx eh(CtxAlgId::SHA_1, ds);

    core::Array<uint8_t, 128> dataOut{};
    const auto result = eh.ValidateHash(32, dataOut, ReadOnlyMemRegion{});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(HashFunctionCtx_UT, Hash_ValidIvSize)
{
    HashFunctionCtxHandler h{};
    DigestServiceImpl ds{CtxAlgId::GMAC_AES_128, h};
    ErrorHandlerHashFunctionCtx eh(CtxAlgId::SHA_1, ds);

    core::Array<uint8_t, 128> dataOut{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = eh.ValidateHash(32, dataOut, iv);
    ASSERT_TRUE(result);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
