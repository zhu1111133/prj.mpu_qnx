#include "AlgId.hpp"
#include "Connection.hpp"
#include "CryptoProviderImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcHelper.hpp"
#include "MockSecretSeed.hpp"
#include "MockSymmetricKey.hpp"
#include "SymmetricBlockCipherCtxImpl.hpp"
#include "base_id_types.h"
#include "cryobj/crypto_primitive_id.h"
#include "crypto_error_domain.h"
#include "mem_region.h"
#include "gmock/gmock-actions.h"
#include "gmock/gmock-spec-builders.h"
#include "gtest/gtest.h"
#include <array>
#include <cstdint>
#include <memory>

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
void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform);
void TestProcessBlocksOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform);
void TestProcessBlockOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform);

} // namespace

TEST(SymmetricBlockCipherCtx, IsInitialized)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    // ECB/AES-128/PKCS7 => ECB_AES_128
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    auto notInit = ctx.IsInitialized();
    ASSERT_FALSE(notInit);

    ipc.Recv_SetOnce(true, ipc::IPCReturnCode::NO_ERROR);

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    auto result = ctx.SetKey(key, transform);
    ASSERT_TRUE(result);

    auto isInit = ctx.IsInitialized();

    ASSERT_TRUE(isInit);
}

TEST(SymmetricBlockCipherCtx, GetCryptoService)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    // ECB/AES-128/PKCS7 => ECB_AES_128
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ASSERT_TRUE(((ctx.GetCryptoService().get()) != nullptr));
}

TEST(SymmetricBlockCipherCtx, GetCryptoPrimitive)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    // ECB/AES-128/PKCS7 => ECB_AES_128
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ASSERT_TRUE(((ctx.GetCryptoPrimitiveId().get()) != nullptr));
}

TEST(SymmetricBlockCipherCtx, MyProvider)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    // ECB/AES-128/PKCS7 => ECB_AES_128
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ctx.MyProvider();

    ASSERT_TRUE(true);
}

TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Encrypt_ECB_AES_128)
{
    TestSetKeyOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kEncrypt);
}
TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Encrypt_ECB_AES_192)
{
    TestSetKeyOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kEncrypt);
}
TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Encrypt_ECB_AES_256)
{
    TestSetKeyOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Decrypt_ECB_AES_128)
{
    TestSetKeyOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kDecrypt);
}
TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Decrypt_ECB_AES_192)
{
    TestSetKeyOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kDecrypt);
}
TEST(SymmetricBlockCipherCtx, TestSetKeyOk_Decrypt_ECB_AES_256)
{
    TestSetKeyOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, SetKey_InvalidAlgo)
{
    constexpr auto algId = CtxAlgId::CBC_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.SetKey(key, transform));
}

TEST(SymmetricBlockCipherCtx, SetKey_InvalidTransform)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kSigGenerate;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_FALSE(result);
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST(SymmetricBlockCipherCtx, SetKey_UsageViolation)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDerivedSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation));

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST(SymmetricBlockCipherCtx, SetKey_Failed)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ipc.Send_SetOnce(false);

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST(SymmetricBlockCipherCtx, GetTransformation)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    ASSERT_EQ(ctx.GetTransformation().Value(), CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, GetTransformation_UninitializedContext)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    ASSERT_FALSE(ctx.IsInitialized());

    ASSERT_TRUE(ctx.GetTransformation().CheckError(CryptoErrc::kUninitializedContext));
}

TEST(SymmetricBlockCipherCtx, Reset)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    // ECB/AES-128/PKCS7 => ECB_AES_128
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ctx.Reset();
    ASSERT_TRUE(true);
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_UninitializedContext)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    ASSERT_TRUE(ctx.ProcessBlocks(in).CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_EmptyInput)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ipc.Recv_SetOnce(true, ipc::IPCReturnCode::NO_ERROR);

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    auto result = ctx.SetKey(key, transform);
    ASSERT_TRUE(result);

    ReadOnlyMemRegion in{};
    auto res = ctx.ProcessBlocks(in);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_InvalidInputSize)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    const uint8_t msg[2]{0x00, 0x01};

    ReadOnlyMemRegion invalidMemRegion{msg, sizeof(msg)};

    ASSERT_TRUE(ctx.ProcessBlocks(invalidMemRegion).CheckError(CryptoErrc::kInvalidInputSize));

    ASSERT_FALSE(ctx.ProcessBlocks(invalidMemRegion).HasValue());
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_InvalidTransform)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kSigGenerate;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_FALSE(result);

    ASSERT_FALSE(ctx.IsInitialized());

    ASSERT_FALSE(ctx.ProcessBlocks(in));
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_SendFail)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    ipc.Recv_SetOnce(true, ipc::IPCReturnCode::NO_ERROR);

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    ipc.Send_SetOnce(false);

    ASSERT_FALSE(ctx.ProcessBlocks(in));
}

TEST(SymmetricBlockCipherCtx, ProcessBlocks_UnknownAlgId)
{
    constexpr auto algId = CtxAlgId::CBC_AES_192_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject));

    ASSERT_FALSE(ctx.IsInitialized());

    ASSERT_TRUE(ctx.ProcessBlocks(in).Error().Value());
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Encrypt_ECB_AES_128)
{
    TestProcessBlocksOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Encrypt_ECB_AES_192)
{
    TestProcessBlocksOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Encrypt_ECB_AES_256)
{
    TestProcessBlocksOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Decrypt_ECB_AES_128)
{
    TestProcessBlocksOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Decrypt_ECB_AES_192)
{
    TestProcessBlocksOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlocksOk_Decrypt_ECB_AES_256)
{
    TestProcessBlocksOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_EmptyInput)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    ReadOnlyMemRegion in{};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    auto result = ctx.SetKey(key, transform);
    ASSERT_TRUE(result);

    ASSERT_FALSE(ctx.ProcessBlock(in));
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_InSizeLT16)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[3] = {1, 2, 3};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    auto result = ctx.SetKey(key, transform);
    ASSERT_TRUE(result);

    ipc.mTargetMem->buffType.inOutSz_2 = 16;
    ASSERT_TRUE(ctx.ProcessBlock(in));
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_InSizeNE16_and_supressPadding)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[3] = {1, 2, 3};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    auto result = ctx.SetKey(key, transform);
    ASSERT_TRUE(result);

    auto res = ctx.ProcessBlock(in, true);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_InvalidTransform)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kSigGenerate;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_FALSE(result);

    ASSERT_FALSE(ctx.IsInitialized());

    ASSERT_FALSE(ctx.ProcessBlocks(in));
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_InSizeGT16)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[17] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    ASSERT_TRUE(ctx.ProcessBlock(in).Error().Value());
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_InSizeLT16_kDecrypt)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    const std::vector<std::uint8_t> plain{0x6b,
                                          0xc1,
                                          0xbe,
                                          0xe2,
                                          0x2e,
                                          0x40,
                                          0x9f,
                                          0x96,
                                          0xe9,
                                          0x3d,
                                          0x7e,
                                          0x11,
                                          0x73,
                                          0x93,
                                          0x17};
    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kDecrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    ASSERT_TRUE(ctx.ProcessBlock(plain).Error().Value());
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_UnknownAlgId)
{
    constexpr auto algId = CtxAlgId::CBC_AES_192_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    constexpr auto transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject));

    ASSERT_FALSE(ctx.IsInitialized());

    ASSERT_TRUE(ctx.ProcessBlock(in).Error().Value());
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Encrypt_ECB_AES_128)
{
    TestProcessBlockOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Encrypt_ECB_AES_192)
{
    TestProcessBlockOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Encrypt_ECB_AES_256)
{
    TestProcessBlockOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kEncrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Decrypt_ECB_AES_128)
{
    TestProcessBlockOk(KeyAlgId::kAes128, CtxAlgId::ECB_AES_128_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Decrypt_ECB_AES_192)
{
    TestProcessBlockOk(KeyAlgId::kAes192, CtxAlgId::ECB_AES_192_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, TestProcessBlockOk_Decrypt_ECB_AES_256)
{
    TestProcessBlockOk(KeyAlgId::kAes256, CtxAlgId::ECB_AES_256_PKCS7, CryptoTransform::kDecrypt);
}

TEST(SymmetricBlockCipherCtx, ProcessBlock_Uninitialized_Context)
{
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    const std::vector<std::uint8_t> plain{0x6b,
                                          0xc1,
                                          0xbe,
                                          0xe2,
                                          0x2e,
                                          0x40,
                                          0x9f,
                                          0x96,
                                          0xe9,
                                          0x3d,
                                          0x7e,
                                          0x11,
                                          0x73,
                                          0x93,
                                          0x17};

    auto resError = ctx.ProcessBlock(plain);

    EXPECT_FALSE(resError);
    ASSERT_TRUE(resError.CheckError(CryptoErrc::kUninitializedContext));
}

TEST(SymmetrickBlockCipherCtx, TestProcessBlock_Decrypt_Padded_Res)
{
    constexpr auto keyAlgId = KeyAlgId::kAes128;
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;
    constexpr auto transform = CryptoTransform::kDecrypt;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage)
        .WillRepeatedly(Return(transform == CryptoTransform::kEncrypt ? kAllowDataEncryption :
                                                                        kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
    }));

    ipc.Send_SetOnce(true);
    auto setKeyRes = ctx.SetKey(key, transform);
    ASSERT_TRUE(setKeyRes);
    ASSERT_TRUE(ctx.IsInitialized());

    std::uint8_t plain[16] = {0xf0,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff,
                              0xff};

    ipc.Send_SetOnce(true);

    ipc.mTargetMem->buffType.inOutSz_2 = 16;
    memset(ipc.mTargetMem->buffType.inOut_2.data(), 5, ipc.mTargetMem->buffType.inOutSz_2);

    auto resError = ctx.ProcessBlock(plain);
    ASSERT_TRUE(resError);
}

TEST(SymmetrickBlockCipherCtx, TestProcessBlock_Decrypt_IPC_Fail)
{
    constexpr auto keyAlgId = KeyAlgId::kAes128;
    constexpr auto algId = CtxAlgId::ECB_AES_128_PKCS7;
    constexpr auto transform = CryptoTransform::kDecrypt;

    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{algId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage)
        .WillRepeatedly(Return(transform == CryptoTransform::kEncrypt ? kAllowDataEncryption :
                                                                        kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
    }));

    ipc.Send_SetOnce(true);
    auto setKeyRes = ctx.SetKey(key, transform);
    ASSERT_TRUE(setKeyRes);
    ASSERT_TRUE(ctx.IsInitialized());

    std::uint8_t plain[16] = {0xff};

    ipc.Send_SetOnce(false);
    auto resError = ctx.ProcessBlock(plain);
    ASSERT_FALSE(resError);
}

namespace
{
void TestProcessBlocksOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{ctxAlgId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    std::uint8_t message[16] = {
        0x5c,
        0x33,
        0x7d,
        0xe5,
        0xca,
        0xf3,
        0x5d,
        0x18,
        0xed,
        0x90,
        0xb5,
        0xcd,
        0xdf,
        0xce,
        0x00,
        0x1c,
    };

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage)
        .WillRepeatedly(Return(transform == CryptoTransform::kEncrypt ? kAllowDataEncryption :
                                                                        kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    ASSERT_FALSE(ctx.ProcessBlocks(in));
}

void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{ctxAlgId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage)
        .WillRepeatedly(Return(transform == CryptoTransform::kEncrypt ? kAllowDataEncryption :
                                                                        kAllowDataDecryption));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());
}

void TestProcessBlockOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, CryptoTransform transform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};

    SymmetricBlockCipherCtxImpl ctx{ctxAlgId, nullptr, ipc::Connection::Uptr(ipc.mMock)};

    const std::vector<std::uint8_t> plain{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage)
        .WillRepeatedly(Return(transform == CryptoTransform::kEncrypt ? kAllowDataEncryption :
                                                                        kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result);

    ASSERT_TRUE(ctx.IsInitialized());

    // set output of ProcessBlock
    ipc.mTargetMem->buffType.inOutSz_2 = 16;
    memset(ipc.mTargetMem->buffType.inOut_2.data(), 5, ipc.mTargetMem->buffType.inOutSz_2);

    auto res = ctx.ProcessBlock(plain).Value();
    ASSERT_FALSE(res.empty());
}

} // namespace

TEST(SymmetrickBlockCipherCtx, ProcessBlockMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::BlockCipherCtx};
    SymmetricBlockCipherCtxHandler h{ipc::Connection::Uptr(ipc.mMock)};

    auto res = h.encryptDecrypt(ipc::ReqID::Encrypt, {});
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    res = h.encryptDecrypt(ipc::ReqID::Encrypt, std::array<uint8_t, 16>{});
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
