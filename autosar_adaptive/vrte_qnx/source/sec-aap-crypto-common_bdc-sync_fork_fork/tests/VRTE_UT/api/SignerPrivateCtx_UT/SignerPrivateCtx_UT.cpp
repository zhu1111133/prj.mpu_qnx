/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "MockPrivateKey.hpp"
#include "ObjectAllocator.hpp"
#include "SignatureServiceImpl.hpp"
#include "SignerPrivateCtxImpl.hpp"
#include "entry_point.h"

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
const uint8_t kMessageValue[128]{
    0xf8, 0x66, 0xae, 0x4a, 0x8c, 0x37, 0xce, 0x71, 0xc0, 0xe0, 0x47, 0xec, 0xdf, 0x0b, 0x6b, 0xd0,
    0x7f, 0x8b, 0x11, 0xad, 0xbd, 0x92, 0xf3, 0x63, 0xca, 0x24, 0x55, 0x36, 0xa7, 0xcb, 0xe8, 0x24,
    0x2c, 0x8d, 0xed, 0x75, 0x4f, 0x1b, 0x9d, 0x95, 0xa3, 0x4b, 0xc9, 0x1f, 0x1f, 0xc8, 0xbe, 0x3a,
    0x21, 0x08, 0x6b, 0x28, 0xb2, 0x7f, 0xc6, 0x1c, 0x0c, 0x13, 0x6b, 0x4c, 0x5a, 0xcf, 0x86, 0x48,
    0xbe, 0xdb, 0xf4, 0x8a, 0x98, 0xac, 0xa5, 0x4e, 0x06, 0x78, 0x45, 0xa4, 0xa7, 0xed, 0x1b, 0xc3,
    0xa5, 0x22, 0x31, 0xa0, 0xf2, 0xce, 0xb5, 0xbf, 0xd1, 0xb8, 0x9f, 0x49, 0x99, 0x6e, 0x94, 0x60,
    0xb5, 0x3a, 0x0a, 0xaf, 0xf0, 0x52, 0xae, 0x45, 0xf0, 0x4f, 0x02, 0xa3, 0xff, 0xe0, 0x4b, 0x13,
    0x12, 0xc0, 0xaa, 0x3c, 0x03, 0xe5, 0x89, 0xf4, 0x22, 0xfb, 0x38, 0x55, 0xec, 0x10, 0xd8, 0x13,
};

const uint8_t kMessageContext[32]{
    0x71, 0x07, 0xf6, 0x95, 0x02, 0x2a, 0x78, 0x2b, 0xf6, 0x9f, 0x0b, 0xaa, 0x55, 0xc2, 0xf2, 0x94,
    0x39, 0xaa, 0x8a, 0x14, 0xef, 0x49, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f, 0x1b, 0xf9, 0x9d, 0xd2, 0x3f,
};

void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
void TestSignOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
void TestSignPreHashedOk(CryptoAlgId keyAlgId,
                         CryptoAlgId ctxAlgId,
                         CryptoAlgId hashAlgId,
                         size_t messageSize);
void TestSignPrehashedHashFuncRef(CryptoAlgId keyAlgId,
                                  CryptoAlgId ctxAlgId,
                                  CryptoAlgId hashAlgId,
                                  size_t messageSize);

} // namespace

class SignerPrivateCtx_UT : public testing::Test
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

TEST_F(SignerPrivateCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    signer.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(SignerPrivateCtx_UT, CtxNotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = signer.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(SignerPrivateCtx_UT, GetSignatureService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    SignatureService::Uptr aService = signer.GetSignatureService();
    ASSERT_NE(nullptr, aService);
}

TEST_F(SignerPrivateCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    CryptoPrimitiveId::Uptr aPrimitive = signer.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, aPrimitive);
}

TEST_F(SignerPrivateCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Result<void> result = signer.Reset();
    ASSERT_TRUE(result.HasValue()) << "Error " << result.Error().Message();
}

TEST_F(SignerPrivateCtx_UT, SetKey_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};
    SignerPrivateCtxImpl signer{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    ASSERT_FALSE(signer.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto result = signer.SetKey(key);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleArguments));

    ASSERT_FALSE(signer.IsInitialized());
}

TEST_F(SignerPrivateCtx_UT, SetKey_InvalidUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};
    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    ASSERT_FALSE(signer.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto result = signer.SetKey(key);
    ASSERT_FALSE(result) << result.Error().Message();

    ASSERT_FALSE(signer.IsInitialized());
}

TEST_F(SignerPrivateCtx_UT, SetKey_InvalidKeyAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    ASSERT_FALSE(signer.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto result = signer.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleArguments));

    ASSERT_FALSE(signer.IsInitialized());
}

TEST_F(SignerPrivateCtx_UT, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    ASSERT_FALSE(signer.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
    }));

    auto result = signer.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));

    ASSERT_FALSE(signer.IsInitialized());
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PSS)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_PSS_SHA_1_RSA_2048)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PSS_SHA_224)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PSS_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_PSS_SHA_384_RSA_2048)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PSS_SHA_512)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_3072_PSS_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_4096_PSS_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5_SHA_1)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5_SHA_224)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_3072_PKCS1_v1_5_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_4096_PKCS1_v1_5_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5_SHA_384)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_Ok_RSASSA_2048_PKCS1_v1_5_SHA_512)
{
    TestSetKeyOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, SetKey_EDDSA_ED25519)
{
    TestSetKeyOk(KeyAlgId::kEd25519, CtxAlgId::EDDSA_ED25519);
}

TEST_F(SignerPrivateCtx_UT, SetKey_ECDSA_SECP256R1_SHA_256)
{
    TestSetKeyOk(KeyAlgId::kSecp256R1, CtxAlgId::ECDSA_SECP256R1_SHA_256);
}

TEST_F(SignerPrivateCtx_UT, Sign_InvalidAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion value{kMessageValue, sizeof(kMessageValue)};
    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        ;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrc::kIncompatibleArguments));

    ASSERT_FALSE(signer.IsInitialized());

    auto result = signer.Sign(value, context);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(SignerPrivateCtx_UT, Sign_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion value{kMessageValue, sizeof(kMessageValue)};
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc.Send_SetOnce(false);

    auto result = signer.Sign(value);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));

    ASSERT_FALSE(result.HasValue());
}

TEST_F(SignerPrivateCtx_UT, Sign_Empty_MemRegion)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.Sign({});

    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST_F(SignerPrivateCtx_UT, Sign_KeyNotSet)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion value{kMessageValue, sizeof(kMessageValue)};
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrc::kIncompatibleArguments));
    ASSERT_FALSE(signer.IsInitialized());

    auto result = signer.Sign(value);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_2048_PSS)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_PSS_SHA_1_RSA_2048)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_2048_PSS_SHA_224)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_2048_PSS_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_PSS_SHA_384_RSA_2048)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_2048_PSS_SHA_512)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_Ok_RSASSA_3072_PSS_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_4096_PSS_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5_SHA_1)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5_SHA_224)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5_SHA_384)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_2048_PKCS1_v1_5_SHA_512)
{
    TestSignOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_3072_PKCS1_v1_5_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072);
}

TEST_F(SignerPrivateCtx_UT, Sign_RSASSA_4096_PKCS1_v1_5_SHA_256)
{
    TestSignOk(KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096);
}

TEST_F(SignerPrivateCtx_UT, Sign_EDDSA_ED25519)
{
    TestSignOk(KeyAlgId::kEd25519, CtxAlgId::EDDSA_ED25519);
}

TEST_F(SignerPrivateCtx_UT, Sign_ECDSA_SECP256R1_SHA_256)
{
    TestSignOk(KeyAlgId::kSecp256R1, CtxAlgId::ECDSA_SECP256R1_SHA_256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_InvalidAlgId_EDDSA_ED25519)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::EDDSA_ED25519, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    uint8_t kMessageValueEDDSA[64]{0xf8, 0x66, 0xae, 0x4a, 0x8c, 0x37, 0xce, 0x71, 0xc0, 0xe0, 0x47,
                                   0xec, 0xdf, 0x0b, 0x6b, 0xd0, 0x7f, 0x8b, 0x11, 0xad, 0xbd, 0x92,
                                   0xf3, 0x63, 0xca, 0x24, 0x55, 0x36, 0xa7, 0xcb, 0xe8, 0x24, 0x2c,
                                   0x8d, 0xed, 0x75, 0x4f, 0x1b, 0x9d, 0x95, 0xa3, 0x4b, 0xc9, 0x1f,
                                   0x1f, 0xc8, 0xbe, 0x3a, 0x21, 0x08, 0x6b, 0x28, 0xb2, 0x7f, 0xc6,
                                   0x1c, 0x0c, 0x13, 0x6b, 0x4c, 0x5a, 0xcf, 0x86, 0x48};
    ReadOnlyMemRegion hashValue{kMessageValueEDDSA, sizeof(kMessageValueEDDSA)};

    CryptoContext::AlgId algId = CtxAlgId::EDDSA_ED25519;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kEd25519)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(algId, hashValue);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_ContextMemRegionEmpty)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    CryptoContext::AlgId algId = CtxAlgId::RSASSA_PSS_RSA_2048;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(algId, {}, {});

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_ConnectionFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion hashValue{kMessageValue, (size_t)20};
    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    CryptoContext::AlgId algId = CtxAlgId::SHA_1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc::ut::IpcConnectionFactoryWillReturnNull conn;
    auto result = signer.SignPreHashed(algId, hashValue, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_KeyNotSet)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion hashValue{kMessageValue, sizeof(kMessageValue)};
    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    CryptoContext::AlgId algId = CtxAlgId::RSASSA_PSS_RSA_2048;
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrc::kIncompatibleArguments));
    ASSERT_FALSE(signer.IsInitialized());

    auto result = signer.SignPreHashed(algId, hashValue, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion hashValue{kMessageValue, (size_t)20};

    CryptoContext::AlgId hashAlgId = CtxAlgId::SHA_1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc.Send_SetOnce(false);

    auto result = signer.SignPreHashed(hashAlgId, hashValue);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_ConnFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion hashValue{kMessageValue, (size_t)20};

    CryptoContext::AlgId hashAlgId = CtxAlgId::SHA_1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc::ut::IpcConnectionFactoryWillReturnNull conn;
    auto result = signer.SignPreHashed(hashAlgId, hashValue);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PSS)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_RSA_2048, CtxAlgId::SHA_1, 20);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_PSS_SHA_1_RSA_2048)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                        CtxAlgId::SHA_1,
                        20);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PSS_SHA_224)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
                        CtxAlgId::SHA_224,
                        28);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PSS_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_PSS_SHA_384_RSA_2048)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
                        CtxAlgId::SHA_384,
                        48);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PSS_SHA_512)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
                        CtxAlgId::SHA_512,
                        64);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_3072_PSS_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa3072,
                        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_4096_PSS_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa4096,
                        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                        CtxAlgId::SHA_1,
                        20);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5_SHA_1)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
                        CtxAlgId::SHA_1,
                        20);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5_SHA_224)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
                        CtxAlgId::SHA_224,
                        28);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_3072_PKCS1_v1_5_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa3072,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_4096_PKCS1_v1_5_SHA_256)
{
    TestSignPreHashedOk(KeyAlgId::kRsa4096,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                        CtxAlgId::SHA_256,
                        32);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5_SHA_384)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
                        CtxAlgId::SHA_384,
                        48);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_RSASSA_2048_PKCS1_v1_5_SHA_512)
{
    TestSignPreHashedOk(KeyAlgId::kRsa2048,
                        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                        CtxAlgId::SHA_512,
                        64);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_KeyNotSet)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrc::kIncompatibleArguments));
    ASSERT_FALSE(signer.IsInitialized());

    auto result = signer.SignPreHashed(hashFunc, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(hashFunc, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kProcessingNotFinished));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    auto hashRes = hashFunc.Finish();

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc.Send_SetOnce(false);

    auto result = signer.SignPreHashed(hashFunc, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_ConnFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PSS_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion context{kMessageContext, sizeof(kMessageContext)};

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    auto hashRes = hashFunc.Finish();

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc::ut::IpcConnectionFactoryWillReturnNull conn;
    auto result = signer.SignPreHashed(hashFunc, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(SignerPrivateCtx_UT, SignPrehashed_HashFuncRef_InvalidArgument)

{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    auto keyAlgId = KeyAlgId::kRsa2048;

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_256, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    auto hashRes = hashFunc.Finish();

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(hashFunc);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument));
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PSS)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_RSA_2048,
                                 CtxAlgId::SHA_1,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_PSS_SHA_1_RSA_2048)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                                 CtxAlgId::SHA_1,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PSS_SHA_224)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
                                 CtxAlgId::SHA_224,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PSS_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
                                 CtxAlgId::SHA_256,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_PSS_SHA_384_RSA_2048)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
                                 CtxAlgId::SHA_384,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PSS_SHA_512)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
                                 CtxAlgId::SHA_512,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_3072_PSS_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa3072,
                                 CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                                 CtxAlgId::SHA_256,
                                 384);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_4096_PSS_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa4096,
                                 CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
                                 CtxAlgId::SHA_256,
                                 512);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                                 CtxAlgId::SHA_1,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5_SHA_1)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
                                 CtxAlgId::SHA_1,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5_SHA_224)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
                                 CtxAlgId::SHA_224,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                 CtxAlgId::SHA_256,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_3072_PKCS1_v1_5_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa3072,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                                 CtxAlgId::SHA_256,
                                 384);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_4096_PKCS1_v1_5_SHA_256)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa4096,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                 CtxAlgId::SHA_256,
                                 512);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5_SHA_384)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
                                 CtxAlgId::SHA_384,
                                 256);
}

TEST_F(SignerPrivateCtx_UT, SignPreHashed_HashFunctionRef_RSASSA_2048_PKCS1_v1_5_SHA_512)
{
    TestSignPrehashedHashFuncRef(KeyAlgId::kRsa2048,
                                 CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
                                 CtxAlgId::SHA_512,
                                 256);
}

namespace
{
void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    ASSERT_FALSE(signer.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(keyAlgId)};
        }));

    auto result = signer.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();

    ASSERT_TRUE(signer.IsInitialized());
}

void TestSignOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion value{kMessageValue, sizeof(kMessageValue)};
    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    ipc.mTargetMem->buffType.inOutSz_2 = 32;
    auto result = signer.Sign(value);
    ASSERT_TRUE(result.HasValue());
}

void TestSignPreHashedOk(CryptoAlgId keyAlgId,
                         CryptoAlgId ctxAlgId,
                         CryptoAlgId hashAlgId,
                         size_t messageSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion hashValue{kMessageValue, messageSize};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(hashAlgId, hashValue);

    ASSERT_TRUE(result.HasValue());
}

void TestSignPrehashedHashFuncRef(CryptoAlgId keyAlgId,
                                  CryptoAlgId ctxAlgId,
                                  CryptoAlgId hashAlgId,
                                  size_t messageSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    SignerPrivateCtxImpl signer{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion context{kMessageContext, messageSize};

    NiceMock<MockPrivateKey> key{};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{hashAlgId, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    auto hashRes = hashFunc.Finish();

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isSet = signer.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(signer.IsInitialized());

    auto result = signer.SignPreHashed(hashFunc, context);

    ASSERT_TRUE(result.HasValue());
}

} // namespace

TEST_F(SignerPrivateCtx_UT, SignPreHashedMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};
    SignerPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    CryptoObject::COIdentifier coid;
    std::size_t signatureSize{0};

    auto res = h.SignPreHashedWithHashValue({}, coid, signatureSize);
    ASSERT_FALSE(res);
}

TEST_F(SignerPrivateCtx_UT, SignMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};
    SignerPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.Sign({});
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    res = h.Sign(std::array<uint8_t, 32>{});
    ASSERT_FALSE(res);
}

TEST_F(SignerPrivateCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::SignerCtx};

    auto ctx = new SignerPrivateCtxImpl{CtxAlgId::RSASSA_PSS_RSA_2048,
                                        nullptr,
                                        ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
