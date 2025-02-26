/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "IpcHelper.hpp"
#include "MockPrivateKey.hpp"
#include "SigEncodePrivateCtxImpl.hpp"
#include "entry_point.h"

static const uint8_t kMessage[256]{0x00};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(SigEncodePrivateCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    sigEncode.MyProvider();
    ASSERT_FALSE(false);
}

TEST(SigEncodePrivateCtx, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = sigEncode.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST(SigEncodePrivateCtx, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto extensionService = sigEncode.GetExtensionService();
    ASSERT_NE(nullptr, extensionService);
}

TEST(SigEncodePrivateCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = sigEncode.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(SigEncodePrivateCtx, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_FALSE(isInit);
    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST(SigEncodePrivateCtx, SetKey_IncompatibleObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_FALSE(isInit);
    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(SigEncodePrivateCtx, SetKey_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
}

TEST(SigEncodePrivateCtx, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    ipc.Send_SetOnce(false);

    auto isInit = sigEncode.SetKey(key);
    ASSERT_FALSE(isInit.HasValue());
}

TEST(SigEncodePrivateCtx, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    auto reset = sigEncode.Reset();
    ASSERT_TRUE(reset.HasValue());
    ASSERT_FALSE(sigEncode.IsInitialized());
}

TEST(SigEncodePrivateCtx, GetMaxInputSize_SIG_RSA_2048)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto size = sigEncode.GetMaxInputSize();
    ASSERT_EQ(api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16, size);
}

TEST(SigEncodePrivateCtx, GetMaxInputSize_SIG_RSA_3072)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_3072,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto size = sigEncode.GetMaxInputSize();
    ASSERT_EQ(api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16, size);
}

TEST(SigEncodePrivateCtx, GetMaxInputSize_SIG_RSA_4096)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_4096,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto size = sigEncode.GetMaxInputSize();
    ASSERT_EQ(api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16, size);
}

TEST(SigEncodePrivateCtx, GetMaxOutputSize_SIG_RSA_2048)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto size = sigEncode.GetMaxOutputSize();
    ASSERT_EQ(api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16, size);
}

TEST(SigEncodePrivateCtx, SignAndEncode_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto encode = sigEncode.SignAndEncode({});
    ASSERT_FALSE(encode.HasValue());
    ASSERT_TRUE(encode.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST(SigEncodePrivateCtx, SignAndEncode_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    auto encode = sigEncode.SignAndEncode(kMessage);
    ASSERT_FALSE(encode.HasValue());
    ASSERT_TRUE(encode.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST(SigEncodePrivateCtx, SignAndEncode_Falied)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    ipc.Send_SetOnce(false);

    auto encode = sigEncode.SignAndEncode(kMessage);
    ASSERT_TRUE(encode.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(encode.HasValue());
}

TEST(SigEncodePrivateCtx, SignAndEncode_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};

    SigEncodePrivateCtxImpl sigEncode{CtxAlgId::SIG_RSA_2048,
                                      nullptr,
                                      ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    auto isInit = sigEncode.SetKey(key);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    ipc.mTargetMem->buffType.inOutSz_2 = api::utils::RSA_KEY_SIZE_256;

    auto encode = sigEncode.SignAndEncode(kMessage);
    ASSERT_TRUE(encode) << encode.Error().Message();

    ASSERT_EQ(encode->size(), sizeof(kMessage));

    ASSERT_TRUE(api::utils::bytes::eq((const std::uint8_t*)encode->data(),
                                      encode->size(),
                                      kMessage,
                                      sizeof(kMessage)));
}

TEST(SigEncodePrivateCtx, SignAndEncodeMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SigEncodeCtx};
    SigEncodePrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.sigEncode({});
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    res = h.sigEncode(std::array<uint8_t, 32>{});
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
