/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "IpcHelper.hpp"
#include "MockSecretSeed.hpp"
#include "MockSymmetricKey.hpp"
#include "StreamCipherCtxImpl.hpp"
#include "UT_Utils.hpp"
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

namespace
{
const std::vector<std::uint8_t> kIv{
    0x76,
    0x49,
    0xAB,
    0xAC,
    0x81,
    0x19,
    0xB2,
    0x46,
    0xCE,
    0xE9,
    0x8E,
    0x9B,
    0x12,
    0xE9,
    0x19,
    0x7D,
};
const std::vector<std::uint8_t> kIvEmpty{};
std::vector<std::uint8_t> kEmpty(16);

const std::vector<std::uint8_t> kMessage{
    0xae,
    0x2d,
    0x8a,
    0x57,
    0x1e,
    0x03,
    0xac,
    0x9c,
    0x9e,
    0xb7,
    0x6f,
    0xac,
    0x45,
    0xaf,
    0x8e,
    0x51,
};

constexpr size_t kCapacityPool{128UL};
constexpr size_t kIvSize{16};

ara::crypto::ReadOnlyMemRegion memRegion{kMessage.data(), kMessage.size()};

void TestSeekOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
void TestSetKeyOk(CryptoAlgId keyAlgId,
                  CryptoAlgId ctxAlgId,
                  ara::crypto::CryptoTransform transform,
                  ara::crypto::AllowedUsageFlags allowed);
void TestStartOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
void TestStartSeedOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
void TestProcessOk(CryptoAlgId keyAlgId,
                   CryptoAlgId ctxAlgId,
                   ara::crypto::CryptoTransform transform,
                   ara::crypto::AllowedUsageFlags allowed);

void TestStartOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    auto isStarted = streamCtx.Start(kIv);
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
}

void TestStartSeedOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));
    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto isStarted = streamCtx.Start(seed);
    ASSERT_TRUE(isStarted.HasValue());
    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
}

void TestSeekOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const std::int64_t offset = 0x20;

    streamCtx.Start(kIv);

    auto seek = streamCtx.Seek(offset, true);
    ASSERT_TRUE(seek.HasValue());
    ASSERT_TRUE(seek) << "Error : " << seek.Error().Message();
}

void TestProcessOk(CryptoAlgId keyAlgId,
                   CryptoAlgId ctxAlgId,
                   CryptoTransform transform,
                   AllowedUsageFlags allowed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(allowed));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto processBlock = streamCtx.ProcessBlocks(memRegion);
    ASSERT_TRUE(processBlock.HasValue()) << "Error : " << processBlock.Error().Message();
}

void TestSetKeyOk(CryptoAlgId keyAlgId,
                  CryptoAlgId ctxAlgId,
                  CryptoTransform transform,
                  AllowedUsageFlags allowed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(allowed));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
}

} // namespace

class StreamCipherCtx_UT : public testing::Test
{
protected:
    void SetUp() override
    {
        GlobalMemoryPool::get().initialize(kCapacityPool);
    }

    void TearDown() override
    {
        GlobalMemoryPool::get().deinitialize();
    }
};

TEST_F(StreamCipherCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    streamCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(StreamCipherCtx_UT, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = streamCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(StreamCipherCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = streamCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(StreamCipherCtx_UT, GetBlockService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto blockService = streamCtx.GetBlockService();
    ASSERT_NE(nullptr, blockService);
}

TEST_F(StreamCipherCtx_UT, IsBytewiseMode_CTR_AES_128)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(streamCtx.IsBytewiseMode());
}

TEST_F(StreamCipherCtx_UT, IsBytewiseMode_CBC_AES_128_PKCS7)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_FALSE(streamCtx.IsBytewiseMode());
}

TEST_F(StreamCipherCtx_UT, IsSeekableMode_CTR_AES_128)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto seekableMode = streamCtx.IsSeekableMode();
    ASSERT_TRUE(seekableMode);
}

TEST_F(StreamCipherCtx_UT, IsSeekableMode_CBC_AES_128_PKCS7)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto seekableMode = streamCtx.IsSeekableMode();
    ASSERT_FALSE(seekableMode);
}

TEST_F(StreamCipherCtx_UT, CountBytesInCache)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_EQ(streamCtx.CountBytesInCache(), 0);
}

TEST_F(StreamCipherCtx_UT, Seek_NotSupportedId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    const std::int64_t offset = 0x00;

    auto seek = streamCtx.Seek(offset, true);

    ASSERT_TRUE(seek.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(StreamCipherCtx_UT, Seek_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const std::int64_t offset = 0x00;

    auto seek = streamCtx.Seek(offset, true);

    ASSERT_TRUE(seek.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
}

TEST_F(StreamCipherCtx_UT, Seek_IncorrectOffset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const std::int64_t offset = -0x1;

    streamCtx.Start(kIv);

    auto seek = streamCtx.Seek(offset, true);
    ASSERT_FALSE(seek);
    ASSERT_TRUE(seek.CheckError(CryptoErrorDomain::Errc::kBelowBoundary));
}

TEST_F(StreamCipherCtx_UT, Seek_IncorrectOffset_AboveBoundary)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const std::int64_t offset = 9223372036854775792; // The largest multiple of 16 of type int64_t

    streamCtx.Start(kIv);

    auto seek = streamCtx.Seek(offset, true);
    seek = streamCtx.Seek(offset, false);
    ASSERT_TRUE(seek.CheckError(CryptoErrorDomain::Errc::kAboveBoundary))
        << "ERROR:" << seek.Error().Message();
}

TEST_F(StreamCipherCtx_UT, Seek_OffsetNotAMultiple)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const std::int64_t offset = 0x1;

    streamCtx.Start(kIv);

    auto seek = streamCtx.Seek(offset, true);
    ASSERT_FALSE(seek);
    ASSERT_TRUE(seek.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));
}

TEST_F(StreamCipherCtx_UT, Seek_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const std::int64_t offset = 0x20;

    streamCtx.Start(kIv);

    ipc.Send_SetOnce(false);

    auto seek = streamCtx.Seek(offset, true);

    ASSERT_TRUE(seek.CheckError(CryptoErrc::kRuntimeFault));

    ASSERT_FALSE(seek.HasValue());
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto processBlock = streamCtx.ProcessBlocks(memRegion);

    ASSERT_TRUE(processBlock.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    ASSERT_FALSE(processBlock.HasValue());
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_InvalidInputBuffer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(streamCtx.IsInitialized());

    auto isSet = streamCtx.SetKey(key, transform);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(streamCtx.IsInitialized());

    streamCtx.Start(kIv);

    const uint8_t message2[1]{0x00};

    ReadOnlyMemRegion invalidMemRegion{message2, sizeof(message2)};

    auto processBlock = streamCtx.ProcessBlocks(invalidMemRegion);
    ASSERT_FALSE(processBlock.HasValue());
    ASSERT_TRUE(processBlock.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.Send_SetOnce(false);

    auto processBlock = streamCtx.ProcessBlocks(memRegion);
    ASSERT_FALSE(processBlock.HasValue());
    ASSERT_TRUE(processBlock.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto processBlock = streamCtx.ProcessBlocks(memRegion);
    ASSERT_TRUE(processBlock) << "Error : " << processBlock.Error().Message();
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_ReadWriteMemRegion)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ReadWriteMemRegion writeMemRegion;

    auto processBlock = streamCtx.ProcessBlocks(writeMemRegion);
    ASSERT_FALSE(processBlock.HasValue());
    ASSERT_TRUE(processBlock.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_ReadWriteMemRegion_CTR_AlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ReadWriteMemRegion writeMemRegion;

    auto processBlock = streamCtx.ProcessBlocks(writeMemRegion);
    ASSERT_FALSE(processBlock.HasValue());
    ASSERT_TRUE(processBlock.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(StreamCipherCtx_UT, ProcessBlocks_InvalidUsageOrder)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto processBytes = streamCtx.ProcessBytes(memRegion);

    ASSERT_TRUE(processBytes.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    ASSERT_FALSE(processBytes.HasValue());
}

TEST_F(StreamCipherCtx_UT, ProcessBytes_InvalidBuffer)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    streamCtx.ProcessBytes(memRegion);

    auto processBlock = streamCtx.ProcessBlocks(memRegion);
    ASSERT_FALSE(processBlock.HasValue());
    ASSERT_TRUE(processBlock.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));
}

TEST_F(StreamCipherCtx_UT, ProcessBytes_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto processBytes = streamCtx.ProcessBytes(memRegion);

    ASSERT_TRUE(processBytes.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    ASSERT_FALSE(processBytes.HasValue());
}

TEST_F(StreamCipherCtx_UT, ProcessBytes_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.Send_SetOnce(false);

    auto processBytes = streamCtx.ProcessBytes(memRegion);
    ASSERT_FALSE(processBytes.HasValue());
    ASSERT_TRUE(processBytes.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, ProcessBytes_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto processBytes = streamCtx.ProcessBytes(memRegion);
    ASSERT_TRUE(processBytes.HasValue());
    ASSERT_TRUE(processBytes) << "Error : " << processBytes.Error().Message();
}

TEST_F(StreamCipherCtx_UT, FinishBytes_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto finishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_FALSE(finishBytes.HasValue());
    ASSERT_TRUE(finishBytes.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
}

TEST_F(StreamCipherCtx_UT, FinishBytes_FinishAlreadyCalled)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto finishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_TRUE(finishBytes.HasValue());
    ASSERT_TRUE(finishBytes) << "Error : " << finishBytes.Error().Message();

    auto secondFinishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_FALSE(secondFinishBytes.HasValue());
    ASSERT_TRUE(secondFinishBytes.CheckError(CryptoErrc::kProcessingNotStarted))
        << "Error : " << secondFinishBytes.Error().Message();
}

TEST_F(StreamCipherCtx_UT, FinishBytes_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.Send_SetOnce(false);

    auto finishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_FALSE(finishBytes.HasValue());
    ASSERT_TRUE(finishBytes.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, FinishBytes_WithoutPadding_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.Send_SetOnce(false);

    auto finishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_FALSE(finishBytes.HasValue());
    ASSERT_TRUE(finishBytes.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, FinishBytes_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    streamCtx.Start(kIv);

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto finishBytes = streamCtx.FinishBytes(memRegion);
    ASSERT_TRUE(finishBytes.HasValue());
    ASSERT_TRUE(finishBytes) << "Error : " << finishBytes.Error().Message();
}

TEST_F(StreamCipherCtx_UT, SetKey_WrongPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet.HasValue());
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST_F(StreamCipherCtx_UT, SetKey_UnsupportedTransformation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kSigGenerate;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet.HasValue());
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));
}

TEST_F(StreamCipherCtx_UT, SetKey_UsageNotAllowed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDerivedKeyDiversify));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet.HasValue());
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST_F(StreamCipherCtx_UT, SetKey_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet.HasValue());
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST_F(StreamCipherCtx_UT, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ipc.Send_SetOnce(false);

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet.HasValue());
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, GetTransformation_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    auto transformation = streamCtx.GetTransformation();
    ASSERT_TRUE(transformation) << "Error : " << transformation.Error().Message();
}

TEST_F(StreamCipherCtx_UT, GetTransformation_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto transformation = streamCtx.GetTransformation();
    ASSERT_FALSE(transformation);
    ASSERT_TRUE(transformation.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST_F(StreamCipherCtx_UT, Start_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    auto isStarted = streamCtx.Start(kIv);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST_F(StreamCipherCtx_UT, Start_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const uint8_t message2[1]{0x00};

    ReadOnlyMemRegion invalidMemRegion{message2, sizeof(message2)};

    auto isStarted = streamCtx.Start(invalidMemRegion);
    ASSERT_FALSE(isStarted);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, Start_MemRegion_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::GMAC_AES_128,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const uint8_t message2[1]{0x00};

    ReadOnlyMemRegion invalidMemRegion{message2, sizeof(message2)};

    auto isStarted = streamCtx.Start(invalidMemRegion);
    ASSERT_FALSE(isStarted);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, Start_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    ipc.Send_SetOnce(false);

    auto isStarted = streamCtx.Start(kIv);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto reset = streamCtx.Reset();
    ASSERT_TRUE(reset) << "Error : " << reset.Error().Message();
}

TEST_F(StreamCipherCtx_UT, Start_Seed_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    auto isStarted = streamCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST_F(StreamCipherCtx_UT, Start_Seed_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));

    auto isStarted = streamCtx.Start(seed);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, Start_Seed_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::GMAC_AES_128,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(1));

    auto isStarted = streamCtx.Start(seed);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, Start_Seed_NotAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));
    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(kAllowDerivedKeyExporting));

    auto isStarted = streamCtx.Start(seed);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST_F(StreamCipherCtx_UT, Start_Seed_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_256, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes256)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    NiceMock<MockSecretSeed> seed{};

    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));
    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    ipc.Send_SetOnce(false);

    auto isStarted = streamCtx.Start(seed);
    ASSERT_FALSE(isStarted.HasValue());
    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, TestAllAlgIDs)
{
    struct Input
    {
        CryptoAlgId keyAlgId;
        CryptoAlgId ctxAlgId;
    };
    const auto inputs = std::vector<Input>{
        {KeyAlgId::kAes128, CtxAlgId::CTR_AES_128},
        {KeyAlgId::kAes192, CtxAlgId::CTR_AES_192},
        {KeyAlgId::kAes256, CtxAlgId::CTR_AES_256},
        {KeyAlgId::kAes128, CtxAlgId::CBC_AES_128_PKCS7},
        {KeyAlgId::kAes192, CtxAlgId::CBC_AES_192_PKCS7},
        {KeyAlgId::kAes256, CtxAlgId::CBC_AES_256_PKCS7},
    };
    for (const auto input: inputs)
    {
        TestSetKeyOk(input.keyAlgId,
                     input.ctxAlgId,
                     CryptoTransform::kEncrypt,
                     kAllowDataEncryption);
        TestSetKeyOk(input.keyAlgId,
                     input.ctxAlgId,
                     CryptoTransform::kDecrypt,
                     kAllowDataDecryption);

        TestProcessOk(input.keyAlgId,
                      input.ctxAlgId,
                      CryptoTransform::kEncrypt,
                      kAllowDataEncryption);
        TestProcessOk(input.keyAlgId,
                      input.ctxAlgId,
                      CryptoTransform::kDecrypt,
                      kAllowDataDecryption);

        TestStartSeedOk(input.keyAlgId, input.ctxAlgId);

        TestStartOk(input.keyAlgId, input.ctxAlgId);
    }
}

TEST_F(StreamCipherCtx_UT, TestAlgIDsForSeek)
{
    struct Input
    {
        CryptoAlgId keyAlgId;
        CryptoAlgId ctxAlgId;
    };
    const auto inputs = std::vector<Input>{
        {KeyAlgId::kAes128, CtxAlgId::CTR_AES_128},
        {KeyAlgId::kAes192, CtxAlgId::CTR_AES_192},
        {KeyAlgId::kAes256, CtxAlgId::CTR_AES_256},
    };
    for (const auto input: inputs)
    {
        TestSeekOk(input.keyAlgId, input.ctxAlgId);
    }
}

TEST_F(StreamCipherCtx_UT, EstimateMaxInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_EQ(streamCtx.EstimateMaxInputSize(0), 0);
    ASSERT_EQ(streamCtx.EstimateMaxInputSize(256), 256);
}

TEST_F(StreamCipherCtx_UT, EstimateRequiredCapacity)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto size = streamCtx.EstimateRequiredCapacity(0);
    ASSERT_EQ(size, 0);
}

TEST_F(StreamCipherCtx_UT, EstimateRequiredCapacity_IsFinalTrue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    auto size = streamCtx.EstimateRequiredCapacity(0, true);
    ASSERT_EQ(size, 0);
}

// TODO: tests for CtrFinishBytes
TEST_F(StreamCipherCtx_UT, ProcessBytes)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl ctx{CtxAlgId::CBC_AES_128_PKCS7, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto init = [&ctx]() {
        NiceMock<MockSymmetricKey> key;
        EXPECT_CALL(key, GetAllowedUsage)
            .WillRepeatedly(Return(kAllowDataEncryption | kAllowDataDecryption));
        EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        }));

        {
            auto res = ctx.SetKey(key);
            ASSERT_TRUE(res) << res.Error().Message();
        }
        {
            const std::array<uint8_t, 16> iv{};
            auto res = ctx.Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();
        }
    };

    // empty input and empty cache => nothing happens
    {
        init();

        auto res = ctx.ProcessBytes({});
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);
        ASSERT_EQ(ctx.CountBytesInCache(), 0);

        ctx.Reset();
    }

    {
        init();

        const std::vector<uint8_t> input1{1, 2, 3};
        auto res = ctx.ProcessBytes(input1);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);
        ASSERT_EQ(ctx.CountBytesInCache(), input1.size());

        const std::vector<uint8_t> input2{4, 5, 6, 7, 8, 9};
        res = ctx.ProcessBytes(input2);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);
        ASSERT_EQ(ctx.CountBytesInCache(), input1.size() + input2.size());

        const size_t input3ExtraBytes = 4;
        std::vector<uint8_t> input3{10, 11, 12, 13, 14, 15, 16};
        input3.insert(input3.end(), input3ExtraBytes, 0);

        ipc.mTargetMem->buffType.inOutSz_2 = 16;
        res = ctx.ProcessBytes(input3);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 16);
        ASSERT_EQ(ctx.CountBytesInCache(), input3ExtraBytes);

        std::vector<uint8_t> expected = input1;
        expected.insert(expected.end(), input2.begin(), input2.end());
        expected.insert(expected.end(), input3.begin(), input3.end() - input3ExtraBytes);

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }
}

TEST_F(StreamCipherCtx_UT, CbcFinishBytesEncrypt)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl ctx{CtxAlgId::CBC_AES_128_PKCS7, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto init = [&ctx]() {
        NiceMock<MockSymmetricKey> key;
        EXPECT_CALL(key, GetAllowedUsage)
            .WillRepeatedly(Return(kAllowDataEncryption | kAllowDataDecryption));
        EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        }));

        {
            auto res = ctx.SetKey(key);
            ASSERT_TRUE(res) << res.Error().Message();
        }
        {
            const std::array<uint8_t, 16> iv{};
            auto res = ctx.Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();
        }
    };

    // empty input and empty cache => 1 block: only padding
    {
        init();

        ipc.mTargetMem->buffType.inOutSz_2 = 16;
        auto res = ctx.FinishBytes({});
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 16);

        // one full block of padding
        const std::vector<uint8_t>
            expected{16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16};

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }

    // partial input and empty cache => 1 block: partial input + padding
    {
        init();

        const std::vector<uint8_t> input{1, 2, 3, 4};

        ipc.mTargetMem->buffType.inOutSz_2 = 16;
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 16);

        std::vector<uint8_t> expected = input;

        const auto padding = 16 - input.size() % 16;
        expected.insert(expected.end(), padding, static_cast<uint8_t>(padding));

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }

    // full input and empty cache => 2 blocks: full input + one block of padding
    {
        init();

        const std::vector<uint8_t> input{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
        ipc.mTargetMem->buffType.inOutSz_2 = 32;
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 32);

        std::vector<uint8_t> expected = input;

        const auto padding = 16 - input.size() % 16;
        expected.insert(expected.end(), padding, static_cast<uint8_t>(padding));

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }

    // full input and partial cache => 1 blocks: partial cache + full input + padding
    {
        init();

        const std::vector<uint8_t> input1{1, 2, 3};
        auto res = ctx.ProcessBytes(input1);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);
        ASSERT_EQ(ctx.CountBytesInCache(), input1.size());

        const std::vector<uint8_t> input2{1, 2, 3, 4, 5};
        ipc.mTargetMem->buffType.inOutSz_2 = 16;
        res = ctx.FinishBytes(input2);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 16);

        std::vector<uint8_t> expected = input1;
        expected.insert(expected.end(), input2.begin(), input2.end());

        const auto padding = 16 - (input1.size() + input2.size()) % 16;
        expected.insert(expected.end(), padding, static_cast<uint8_t>(padding));

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }

    // partial input and partial cache => 2 blocks: partial cache + partial input + padding
    {
        init();

        const std::vector<uint8_t> input1{1, 2, 3};
        auto res = ctx.ProcessBytes(input1);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);
        ASSERT_EQ(ctx.CountBytesInCache(), input1.size());

        const std::vector<uint8_t> input2{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
        ipc.mTargetMem->buffType.inOutSz_2 = 32;
        res = ctx.FinishBytes(input2);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 32);

        std::vector<uint8_t> expected = input1;
        expected.insert(expected.end(), input2.begin(), input2.end());

        const auto padding = 16 - (input1.size() + input2.size()) % 16;
        expected.insert(expected.end(), padding, static_cast<uint8_t>(padding));

        const ReadOnlyMemRegion output{ipc.mTargetMem->buffType.inOut_1.data(),
                                       ipc.mTargetMem->buffType.inOutSz_1};

        ASSERT_TRUE(bytes::eq(output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "have     = " << bytes::toHex(output);

        ctx.Reset();
    }
}

TEST_F(StreamCipherCtx_UT, CbcFinishBytesDecrypt)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl ctx{CtxAlgId::CBC_AES_128_PKCS7, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto init = [&ctx]() {
        NiceMock<MockSymmetricKey> key;
        EXPECT_CALL(key, GetAllowedUsage)
            .WillRepeatedly(Return(kAllowDataEncryption | kAllowDataDecryption));
        EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        }));

        {
            auto res = ctx.SetKey(key, CryptoTransform::kDecrypt);
            ASSERT_TRUE(res) << res.Error().Message();
        }
        {
            const std::array<uint8_t, 16> iv{};
            auto res = ctx.Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();
        }
    };

    // test decrypt behaviour without caching since that is tested with other tests

    // empty input => nothing
    {
        init();

        auto res = ctx.FinishBytes({});
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);

        ctx.Reset();
    }

    // partial input => error
    {
        init();

        const std::vector<uint8_t> input{1, 2, 3};
        auto res = ctx.FinishBytes(input);
        ASSERT_FALSE(res);

        ctx.Reset();
    }

    // input block w/o padding => error
    {
        init();

        const std::vector<uint8_t> input{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
        auto res = ctx.FinishBytes(input);
        ASSERT_FALSE(res);

        ctx.Reset();
    }

    // input block w/ padding => input block w/o padding
    {
        init();

        const size_t padding = 2;

        const std::vector<uint8_t> expectedPlaintext{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};

        std::vector<uint8_t> plaintext = expectedPlaintext;
        plaintext.insert(plaintext.end(), padding, static_cast<uint8_t>(padding));

        ipc.mTargetMem->buffType.inOutSz_2 = plaintext.size();
        memcpy(ipc.mTargetMem->buffType.inOut_2.data(), plaintext.data(), plaintext.size());

        const std::array<uint8_t, 16> input{};
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), expectedPlaintext.size());

        ASSERT_TRUE(bytes::eq(*res, expectedPlaintext))
            << "expected = " << bytes::toHex(expectedPlaintext) << "\n"
            << "have     = " << bytes::toHex(*res);

        ctx.Reset();
    }

    // input block only padding => nothing
    {
        init();

        std::vector<uint8_t> plaintext;
        plaintext.insert(plaintext.end(), 16, static_cast<uint8_t>(16));

        ipc.mTargetMem->buffType.inOutSz_2 = plaintext.size();
        memcpy(ipc.mTargetMem->buffType.inOut_2.data(), plaintext.data(), plaintext.size());

        const std::array<uint8_t, 16> input{};
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);

        ctx.Reset();
    }

    // 2 blocks => 1st full block + 2nd block w/o padding
    {
        init();

        const size_t padding = 14;

        const std::vector<uint8_t>
            expectedPlaintext{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 1, 2};

        std::vector<uint8_t> plaintext = expectedPlaintext;
        plaintext.insert(plaintext.end(), padding, static_cast<uint8_t>(padding));

        ipc.mTargetMem->buffType.inOutSz_2 = plaintext.size();
        memcpy(ipc.mTargetMem->buffType.inOut_2.data(), plaintext.data(), plaintext.size());

        const std::array<uint8_t, 32> input{};
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), expectedPlaintext.size());

        ASSERT_TRUE(bytes::eq(*res, expectedPlaintext))
            << "expected = " << bytes::toHex(expectedPlaintext) << "\n"
            << "have     = " << bytes::toHex(*res);

        ctx.Reset();
    }
}

TEST_F(StreamCipherCtx_UT, CtrFinishBytes)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl ctx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    auto init = [&ctx]() {
        NiceMock<MockSymmetricKey> key;
        EXPECT_CALL(key, GetAllowedUsage)
            .WillRepeatedly(Return(kAllowDataEncryption | kAllowDataDecryption));
        EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        }));

        {
            auto res = ctx.SetKey(key, CryptoTransform::kDecrypt);
            ASSERT_TRUE(res) << res.Error().Message();
        }
        {
            const std::array<uint8_t, 16> iv{};
            auto res = ctx.Start(iv);
            ASSERT_TRUE(res) << res.Error().Message();
        }
    };

    // empty input => nothing
    {
        init();

        auto res = ctx.FinishBytes({});
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), 0);

        ctx.Reset();
    }

    // partial input => error
    {
        init();

        const std::array<uint8_t, 3> input{};
        ipc.mTargetMem->buffType.inOutSz_2 = input.size();
        auto res = ctx.FinishBytes(input);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(res->size(), input.size());

        ctx.Reset();
    }
}

TEST_F(StreamCipherCtx_UT, StartMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};
    StreamCipherCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.Start(ReadOnlyMemRegion{});
    ASSERT_FALSE(res);
}

TEST_F(StreamCipherCtx_UT, ProcessBlocksMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};
    StreamCipherCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.ProcessBlocks({});
    ASSERT_FALSE(res);

    res = h.ProcessBlocks(std::array<uint8_t, 32>{});
    ASSERT_FALSE(res);
}

TEST_F(StreamCipherCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};
    auto ctx =
        new StreamCipherCtxImpl{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_ivNoValue_kMissingArgument)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, ara::core::nullopt);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kMissingArgument));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_iv_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const uint8_t iv[1]{0x00};

    ReadOnlyMemRegion invalidMemRegion{iv, sizeof(iv)};
    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, invalidMemRegion);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_ivNotNeeded)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res);
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_kInsufficientCapacity)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    std::vector<std::uint8_t> out(4);
    auto res = streamCtx.ProcessSingleShot(kMessage, out, kIv);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInsufficientCapacity));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_errorsSetKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet);
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_FALSE(isSet);
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CBC_AES_128_PKCS7,
                                  nullptr,
                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    const uint8_t message[1]{0x00};
    ReadOnlyMemRegion invalidMemRegion{message, sizeof(message)};

    auto res = streamCtx.ProcessSingleShot(message, kEmpty, kIv);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_singleShotSucceeds)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    ipc.mTargetMem->buffType.inOutSz_2 = kMessage.size();
    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_sendReqFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};

    StreamCipherCtxImpl streamCtx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    CryptoObject::COIdentifier identifier;

    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = streamCtx.SetKey(key, transform);
    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();

    ipc.Send_SetOnce(false);

    ipc.mTargetMem->buffType.inOutSz_2 = kMessage.size();
    auto res = streamCtx.ProcessSingleShot(kMessage, kEmpty, kIv);
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(StreamCipherCtx_UT, ProcessSingleShot_MemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::StreamCipherCtx};
    StreamCipherCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::array<uint8_t, 16> ciphertext{};

    // failed to copy input to shm
    auto res = h.ProcessSingleShot({}, ciphertext, core::nullopt);
    ASSERT_FALSE(res);

    std::array<uint8_t, 16> plaintext{};

    // no iv
    res = h.ProcessSingleShot(plaintext, ciphertext, core::nullopt);
    ASSERT_TRUE(res);

    // empty iv => failed to copy iv to shm
    const ReadOnlyMemRegion emptyIV{};
    res = h.ProcessSingleShot(plaintext, ciphertext, emptyIV);
    ASSERT_FALSE(res);

    std::array<uint8_t, 16> iv{};

    ipc.mTargetMem->buffType.inOutSz_1 = 16;

    // empty output => insufficient output capacity
    res = h.ProcessSingleShot(plaintext, {}, iv);
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_1 = 16;

    // invalid output => failed to copy output to shm
    res = h.ProcessSingleShot(plaintext, {nullptr, 16}, iv);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
