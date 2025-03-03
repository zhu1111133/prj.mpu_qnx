#include "AlgId.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "MockPublicKey.hpp"
#include "MockSignature.hpp"
#include "VerifierPublicCtxImpl.hpp"
#include "ara/crypto/common/entry_point.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace api::utils;

static const std::array<std::uint8_t, 256> kSignature{0};
static const std::vector<std::uint8_t> kMessage{0x72};
static const std::vector<std::uint8_t> kSignatureEmpty{};
static const std::vector<std::uint8_t> kMessageEmpty{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
static void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);
static void TestVerifyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);

TEST(VerifierPublicCtx, IsInitialized)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    ASSERT_FALSE(ctx.IsInitialized());

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST(VerifierPublicCtx, GetSignatureService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetSignatureService());
}

TEST(VerifierPublicCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

TEST(VerifierPublicCtx, VerifyPrehashed_Ok)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockSignature> sig{};
    EXPECT_CALL(sig, GetPayloadSize).WillRepeatedly(Return(256));

    NiceMock<MockPublicKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sig);
    ASSERT_TRUE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, VerifyPrehashed_RunTimeFault)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockSignature> signature{};
    EXPECT_CALL(signature, GetPayloadSize).WillRepeatedly(Return(256));

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    ipcVerif.Send_SetOnce(false);

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, signature);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kRuntimeFault))
        << verifyResult.Error().Message();
}

TEST(VerifierPublicCtx, VerifyPrehashed_ProcessingNotFinished)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                                 nullptr,
                                 ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);

    NiceMock<MockSignature> sig{};
    EXPECT_CALL(sig, ExportPublicly).WillRepeatedly(Return(core::Vector<core::Byte>{}));
    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sig);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
}

TEST(VerifierPublicCtx, VerifyPrehashed_InvalidArgument)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                                 nullptr,
                                 ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockSignature> sig{};
    EXPECT_CALL(sig, ExportPublicly).WillRepeatedly(Return(core::Vector<core::Byte>{}));
    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sig);
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));

    ASSERT_FALSE(verifyResult.HasValue());
}
TEST(VerifierPublicCtx, VerifyPrehashed_SignatureDependence_Ok)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion hashValue(kMessage.data(), kMessage.size());
    CryptoContext::AlgId algId = CtxAlgId::SHA_1;

    NiceMock<MockSignature> signature;
    EXPECT_CALL(signature, GetPayloadSize).WillRepeatedly(Return(256));
    EXPECT_CALL(signature, HasDependence).WillRepeatedly(Invoke([]() -> CryptoObject::COIdentifier {
        CryptoObject::COIdentifier dep;
        dep.mCOType = CryptoObjectType::kSignature;
        return dep;
    }));
    EXPECT_CALL(signature, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{
            new CryptoPrimitiveIdImpl(CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048)};
    }));

    NiceMock<MockPublicKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    EXPECT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(algId, hashValue, signature);
    ASSERT_TRUE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, VerifyPrehashed_SignatureDependence_FailedIPC)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion hashValue(kMessage.data(), kMessage.size());
    CryptoContext::AlgId algId = CtxAlgId::SHA_1;

    NiceMock<MockSignature> signature{};
    EXPECT_CALL(signature, GetPayloadSize).WillRepeatedly(Return(256));
    EXPECT_CALL(signature, HasDependence).WillRepeatedly(Invoke([]() -> CryptoObject::COIdentifier {
        CryptoObject::COIdentifier dep;
        dep.mCOType = CryptoObjectType::kSignature;
        return dep;
    }));
    EXPECT_CALL(signature, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{
            new CryptoPrimitiveIdImpl(CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048)};
    }));

    NiceMock<MockPublicKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    EXPECT_TRUE(ctx.IsInitialized());

    ipcVerif.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;
    auto verifyResult = ctx.VerifyPrehashed(algId, hashValue, signature);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(VerifierPublicCtx, VerifyPrehashed_Failed_Validation)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockSignature> signature{};
    EXPECT_CALL(signature, GetPayloadSize).WillRepeatedly(Return(256));

    ReadOnlyMemRegion context{};
    auto verifyResult = ctx.VerifyPrehashed(hashFunc, signature, context);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kUninitializedContext));
}

TEST(VerifierPublicCtx, VerifyPrehashed_SignatureDependence_NOk)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion hashValue(kMessage.data(), kMessage.size());
    ReadOnlyMemRegion context{};
    CryptoContext::AlgId algId = CtxAlgId::SHA_1;

    NiceMock<MockSignature> signature{};
    EXPECT_CALL(signature, GetPayloadSize).WillRepeatedly(Return(256));
    EXPECT_CALL(signature, HasDependence).WillRepeatedly(Invoke([]() -> CryptoObject::COIdentifier {
        CryptoObject::COIdentifier dep;
        dep.mCOType = CryptoObjectType::kSignature;
        return dep;
    }));
    EXPECT_CALL(signature, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{
            new CryptoPrimitiveIdImpl(CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048)};
    }));

    auto result = ctx.VerifyPrehashed(algId, hashValue, signature, context);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST(VerifierPublicCtx, VerifyPrehashedValue_IncompatibleObj)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}}; // m_algid!=signature id

    ReadOnlyMemRegion hashValue(kMessage.data(), kMessage.size());
    CryptoContext::AlgId algId = CtxAlgId::RSASSA_PSS_RSA_2048;

    NiceMock<MockSignature> signature;
    EXPECT_CALL(signature, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(algId, hashValue, signature);
    ASSERT_FALSE(verifyResult.HasValue());
    // Disable for now until we clarify if this error is compatible with kInvalidArgument
    // ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(VerifierPublicCtx, VerifyPrehashedValue_InvalidArg)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion hashValue(kMessage.data(), kMessage.size());
    CryptoContext::AlgId algId = CtxAlgId::EDDSA_ED25519; // hash id != signature id

    NiceMock<MockSignature> signature;
    EXPECT_CALL(signature, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kEd25519)};
        return aPrimitive;
    }));

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(algId, hashValue, signature);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));
}

TEST(VerifierPublicCtx, VerifyPrehashed_HashFn_Ok)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sign);

    ASSERT_TRUE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, VerifyPrehashed_HashFn_ProcessingNotFinished)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sign);

    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
}

TEST(VerifierPublicCtx, VerifyPrehashed_HashFn_InvalidArg)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sign);

    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));

    ASSERT_FALSE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, VerifyPrehashed_HashFn_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    ReadOnlyMemRegion sign(kSignatureEmpty.data(), kSignatureEmpty.size());

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(kSignature);
    hashFunc.Finish();

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
    ASSERT_FALSE(ctx.IsInitialized());

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sign);

    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, VerifyPrehashed_HashFn_RunTimeFault)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    HashFunctionCtxImpl hashFunc{CtxAlgId::SHA_1, nullptr, ipc::Connection::Uptr{ipcHash.mMock}};

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());

    hashFunc.Start(ReadOnlyMemRegion{});
    hashFunc.Update(0x00);
    hashFunc.Finish();

    NiceMock<MockPublicKey> key{};
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    ipcVerif.Send_SetOnce(false);

    auto verifyResult = ctx.VerifyPrehashed(hashFunc, sign);

    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(VerifierPublicCtx, SetKey_KeyNotSet)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ipcVerif.Send_SetOnce(false);

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_FALSE(result);
}

TEST(VerifierPublicCtx, SetKey_UnknownAlgId)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject))
        << result.Error().Value() << ": " << result.Error().Message();

    EXPECT_FALSE(ctx.IsInitialized());
}

TEST(VerifierPublicCtx, SetKey_WrongKeyAlgId)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject)) << result.Error().Message();

    EXPECT_FALSE(ctx.IsInitialized());
}

TEST(VerifierPublicCtx, Reset)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    auto result = ctx.Reset();

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST(VerifierPublicCtx, MyProvider)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ctx.MyProvider();
    ASSERT_TRUE(true);
}

TEST(VerifierPublicCtx, verify_RunTimeFault)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PSS_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());
    ReadOnlyMemRegion value(kMessage.data(), kMessage.size());

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    ipcVerif.Send_SetOnce(false);

    auto verifyResult = ctx.Verify(value, sign);
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(verifyResult.HasValue());
}

TEST(VerifierPublicCtx, verify_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{KeyAlgId::kAes128, nullptr, ipc::Connection::Uptr{ipcVerif.mMock}};

    ReadOnlyMemRegion sign(kSignature.data(), kSignature.size());
    ReadOnlyMemRegion value(kMessage.data(), kMessage.size());

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
    ASSERT_FALSE(ctx.IsInitialized());

    auto verifyResult = ctx.Verify(sign, value);
    ASSERT_FALSE(verifyResult.HasValue());
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
}

TEST(VerifierPublicCtx, Verify_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << result.Error().Message();

    auto verifyResult = ctx.Verify({}, {});
    ASSERT_FALSE(verifyResult) << "expected error, got value";
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidInputSize));

    const std::array<uint8_t, 1> msg{42};
    verifyResult = ctx.Verify(msg, {});
    ASSERT_FALSE(verifyResult) << "expected error, got value";
    ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST(VerifierPublicCtx, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048,
                              nullptr,
                              ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto result = ctx.SetKey(key);
    ASSERT_FALSE(result) << "expected error, got value";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST(VerifierPublicCtx, TestAllAlgIDs)
{
    struct Input
    {
        CryptoAlgId keyAlgId;
        CryptoAlgId ctxAlgId;
    };
    const auto inputs = std::vector<Input>{
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048},
        {KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072},
        {KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048},
        {KeyAlgId::kRsa2048, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048},
        {KeyAlgId::kRsa3072, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072},
        {KeyAlgId::kRsa4096, CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096},
        {KeyAlgId::kEd25519, CtxAlgId::EDDSA_ED25519},
        {KeyAlgId::kSecp256R1, CtxAlgId::ECDSA_SECP256R1_SHA_256},
    };
    for (const auto input: inputs)
    {
        TestVerifyOk(input.keyAlgId, input.ctxAlgId);
        TestSetKeyOk(input.keyAlgId, input.ctxAlgId);
    }
}

void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};

    VerifierPublicCtxImpl ctx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

void TestVerifyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipcVerif{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxImpl ctx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipcVerif.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    const std::vector<uint8_t> sign(SignatureSizeFromAlgId(ctxAlgId));
    ReadOnlyMemRegion value(kMessage.data(), kMessage.size());

    auto res = ctx.Verify(value, sign);
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST(VerifierPublicCtx, VerifyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.Verify({}, {}, {});
    ASSERT_FALSE(res);

    res = h.Verify(std::array<uint8_t, 42>{}, {}, {});
    ASSERT_FALSE(res);
}

TEST(VerifierPublicCtx, VerifyPreHashedMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::VerifierCtx};
    VerifierPublicCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.VerifyPreHashedWithHashValAndSigObj(CtxAlgId::SHA_1, {}, 42, {});
    ASSERT_FALSE(res);

    res = h.VerifyPreHashedWithHashCtxAndSigVal(42, {}, {});
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
