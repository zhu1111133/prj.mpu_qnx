#include "AlgId.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "MockDigestService.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "crypto_error_domain.h"
#include "entry_point.h"
#include "mem_region.h"
#include <cstdint>
#include <limits>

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
const int CRY_SHA_DIGEST_SIZE = 20;
const int CRY_SHA224_DIGEST_SIZE = 28;
const int CRY_SHA256_DIGEST_SIZE = 32;
const int CRY_SHA384_DIGEST_SIZE = 48;
const int CRY_SHA512_DIGEST_SIZE = 64;

TEST(HashFunctionCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    hashFunction.MyProvider();
    ASSERT_TRUE(true);
}

TEST(HashFunctionCtx, isInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    bool isInit = hashFunction.IsInitialized();
    ASSERT_TRUE(isInit);
}

TEST(HashFunctionCtx, GetDigestService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto digetService = hashFunction.GetDigestService();
    ASSERT_NE(nullptr, digetService);
}

TEST(HashFunctionCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = hashFunction.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(HashFunctionCtx, GetConnectionID)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto connectionId = hashFunction.GetConnectionID();
    ASSERT_EQ(0x00, connectionId);
}

TEST(HashFunctionCtx, Start_NotEmptyMemRegion)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegion);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST(HashFunctionCtx, Start_MemRegion_hashNotInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto isStarted = hashFunction.Start(memRegionInvalid);

    EXPECT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST(HashFunctionCtx, Start_MemRegion_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());
}

//-------------AMBIGUOUS METHOD-------------------------

TEST(HashFunctionCtx, Start_NoParameter_hashNotInit)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    auto isStarted = hashFunction.Start();

    EXPECT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST(HashFunctionCtx, Start_SecretSeed_NotEmptySeed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));

    auto isStarted = hashFunction.Start(seed);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(isStarted.HasValue());
}

TEST(HashFunctionCtx, Start_SecretSeed_HashNotInit)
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

TEST(HashFunctionCtx, Start_SecretSeed_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

    auto isStarted = hashFunction.Start(seed);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());
}

TEST(HashFunctionCtx, Update_RestrictedObject_ProcessNotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object{};
    auto isUpdated = hashFunction.Update(object);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST(HashFunctionCtx, Update_RestrictedObject_Failed)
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

TEST(HashFunctionCtx, Update_RestrictedObject_Ok)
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

TEST(HashFunctionCtx, Update_MemRegion_ProcessNotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isUpdated = hashFunction.Update(memRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST(HashFunctionCtx, Update_MemRegion_hashNotUpdated)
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

TEST(HashFunctionCtx, Update_MemRegion_Ok)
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

TEST(HashFunctionCtx, Update_uint8_t_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    std::uint8_t in = 0x00;

    auto isUpdated = hashFunction.Update(in);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST(HashFunctionCtx, Update_uint8_t_hashNotUpdated)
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

TEST(HashFunctionCtx, Update_unit8t_t_Ok)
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

TEST(HashFunctionCtx, Finish_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isFinished = hashFunction.Finish();

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isFinished.HasValue());
}

TEST(HashFunctionCtx, Finish_NotUpdated)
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

TEST(HashFunctionCtx, Finish_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ipc.Send_SetOnce(false);

    auto isFinished = hashFunction.Finish();

    ASSERT_TRUE(isFinished.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(isFinished.HasValue());
}

TEST(HashFunctionCtx, Finish_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());
}

TEST(HashFunctionCtx, Digest_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto digest = hashFunction.GetDigest();

    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
    ASSERT_FALSE(digest.HasValue());
}

TEST(HashFunctionCtx, Digest_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(), &kMessage[0], ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    ipc.Send_SetOnce(false);

    auto digest = hashFunction.GetDigest();

    ASSERT_TRUE(digest.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(digest.HasValue());
}

TEST(HashFunctionCtx, Digest_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(), &kMessage[0], ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    auto digest = hashFunction.GetDigest();
    ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
    ASSERT_TRUE(digest.HasValue());
}

TEST(HashFunctionCtx, Digest_Offset_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = hashFunction.Start(memRegionInvalid);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.HasValue());

    auto isUpdated = hashFunction.Update(memRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    const uint8_t kMessage[9]{0x00};
    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(), &kMessage[0], ipc.mTargetMem->buffType.inOutSz_2);

    auto isFinished = hashFunction.Finish();
    ASSERT_TRUE(isFinished.HasValue());

    std::size_t offset = 4096;
    auto digest = hashFunction.GetDigest(offset);
    ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
    ASSERT_TRUE(digest.Value().empty());
}

TEST(HashFunctionCtx, digestSizeFromAlgId_SHA_1)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, CRY_SHA_DIGEST_SIZE);
}

TEST(HashFunctionCtx, digestSizeFromAlgId_SHA_224)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_224, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, CRY_SHA224_DIGEST_SIZE);
}

TEST(HashFunctionCtx, digestSizeFromAlgId_SHA_256)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_256, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, CRY_SHA256_DIGEST_SIZE);
}

TEST(HashFunctionCtx, digestSizeFromAlgId_SHA_384)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_384, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, CRY_SHA384_DIGEST_SIZE);
}

TEST(HashFunctionCtx, digestSizeFromAlgId_SHA_512)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{CtxAlgId::SHA_512, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();

    EXPECT_EQ(size, CRY_SHA512_DIGEST_SIZE);
}

TEST(HashFunctionCtx, digestSizeFromAlgId_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

    HashFunctionCtxImpl hashFunction{KeyAlgId::kRsa3072, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto svc = hashFunction.GetDigestService();

    auto size = svc->GetDigestSize();
    EXPECT_EQ(size, 0);
}

TEST(HashFunctionCtx, Start_kMissingArgument)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunction{KeyAlgId::kRsa3072, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto err = hashFunction.Start();
    ASSERT_TRUE(err.CheckError(ara::crypto::CryptoErrc::kMissingArgument));
}

TEST(HashFunctionCtx, Start_kUnsupported)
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

TEST(HashFunctionCtx, Start_kInvalidInputSize)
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

TEST(HashFunctionCtx, StartWithIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    const std::array<uint8_t, 8> buf{};
    auto res = h.hashInit(buf, CtxAlgId::SHA_1);
    ASSERT_TRUE(res);
}

TEST(HashFunctionCtx, StartWithIvMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> buf;
    buf.resize(ipc::MAX_SHM_SIZE + 1);
    auto res = h.hashInit(buf, CtxAlgId::SHA_1);
    ASSERT_FALSE(res);
}

TEST(HashFunctionCtx, UpdateMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.hashUpdate({});
    ASSERT_FALSE(res);
}

TEST(HashFunctionCtx, GetDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = ipc::MAX_SHM_SIZE + 1;
    auto res = h.hashDigest(0);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
