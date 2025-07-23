#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "MockKeyDerivationFunctionCtx.hpp"
#include "MockPrivateKey.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "entry_point.h"

static const uint8_t kMessage[24]{0x00};

static const uint8_t kInvalidMessage[3]{0x00};

ara::crypto::ReadOnlyMemRegion memRegion{kMessage, sizeof(kMessage)};

ara::crypto::ReadOnlyMemRegion memRegionInvalid{kInvalidMessage, sizeof(kInvalidMessage)};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(KeyDecapsulatorPrivateCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};
    decapsulatorCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST(KeyDecapsulatorPrivateCtx, GetEncapsulatedSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto size = decapsulatorCtx.GetEncapsulatedSize();
    ASSERT_EQ(size, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE);
}

TEST(KeyDecapsulatorPrivateCtx, GetKekEntropy)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto entropy = decapsulatorCtx.GetKekEntropy();
    ASSERT_EQ(entropy, 0);
}

TEST(KeyDecapsulatorPrivateCtx, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto reset = decapsulatorCtx.Reset();
    ASSERT_TRUE(reset) << "Error : " << reset.Error().Message();
    ASSERT_TRUE(reset.HasValue());
}

TEST(KeyDecapsulatorPrivateCtx, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = decapsulatorCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST(KeyDecapsulatorPrivateCtx, GetExtentionsService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto extension = decapsulatorCtx.GetExtensionService();
    ASSERT_NE(nullptr, extension);
}

TEST(KeyDecapsulatorPrivateCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    CryptoPrimitiveId::Uptr aPrimitive = decapsulatorCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, aPrimitive);
}

TEST(KeyDecapsulatorPrivateCtx, SetKey_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());
}

TEST(KeyDecapsulatorPrivateCtx, SetKey_IncompatiblePrivateKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa4096)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject))
        << "Error : " << result.Error().Message();
    ASSERT_FALSE(result) << "Error : " << result.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, SetKey_AllowUsageFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(decapsulatorCtx.IsInitialized());
}

TEST(KeyDecapsulatorPrivateCtx, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_FALSE(result.HasValue());
    ASSERT_FALSE(decapsulatorCtx.IsInitialized());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2_SHA_256,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKdfMaterialAnyUsage};

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_128,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(decapsulated.HasValue());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_InvalidMemRegionSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2_SHA_384,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    NiceMock<MockPrivateKey> key{};

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegionInvalid,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_128,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize))
        << "Error : " << decapsulated.Error().Message();
    ASSERT_FALSE(decapsulated.HasValue());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_WrongKekAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrorDomain::Errc::kInvalidArgument))
        << "Error" << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_RequestNotSent)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2_SHA_384,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_256,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << decapsulated.Error().Message();
    ASSERT_FALSE(decapsulated.HasValue()) << "Error :" << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2_SHA_384,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_256,
                                                       allowedUsage);

    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << decapsulated.Error().Message();
    ASSERT_FALSE(decapsulated.HasValue()) << "Error :" << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_OK_KEYWRAP_AES_128)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_128,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.HasValue()) << "Error" << decapsulated.Error().Message();
    ASSERT_NE(nullptr, decapsulated.Value());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_OK_KEYWRAP_AES_192)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_192,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.HasValue()) << "Error" << decapsulated.Error().Message();
    ASSERT_NE(nullptr, decapsulated.Value());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKey_OK_KEYWRAP_AES_256)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl derivationFunc{CtxAlgId::PBKDF2,
                                                nullptr,
                                                ipc::Connection::Uptr{ipc2.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc.IsInitialized());

    CryptoAlgId alg = KeyAlgId::kRsa2048;
    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateKey(memRegion,
                                                       alg,
                                                       derivationFunc,
                                                       CtxAlgId::KEYWRAP_AES_256,
                                                       allowedUsage);

    ASSERT_TRUE(decapsulated.HasValue()) << "Error" << decapsulated.Error().Message();
    ASSERT_NE(nullptr, decapsulated.Value());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeed_NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKdfMaterialAnyUsage};

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateSeed(memRegion, allowedUsage);

    ASSERT_TRUE(decapsulated.CheckError(CryptoErrorDomain::Errc::kUninitializedContext))
        << "Error : " << decapsulated.Error().Message();
    ASSERT_FALSE(decapsulated.HasValue());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeed_RequestNotSent)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    ;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    auto decapsulated = decapsulatorCtx.DecapsulateSeed(memRegion, allowedUsage);

    ASSERT_FALSE(decapsulated);
    ASSERT_TRUE(decapsulated.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeed_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    ;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;

    auto decapsulated = decapsulatorCtx.DecapsulateSeed(memRegion, allowedUsage);

    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(decapsulated);
    ASSERT_TRUE(decapsulated.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeed_InvalidMemRegionSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateSeed(memRegionInvalid, allowedUsage);

    ASSERT_FALSE(decapsulated);
    ASSERT_TRUE(decapsulated.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << decapsulated.Error().Message();
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeed_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};
    core::Optional<AllowedUsageFlags> allowedUsage{kAllowKeyImporting};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(decapsulatorCtx.IsInitialized());

    auto result = decapsulatorCtx.SetKey(key);

    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
    ASSERT_TRUE(decapsulatorCtx.IsInitialized());

    auto decapsulated = decapsulatorCtx.DecapsulateSeed(memRegion, allowedUsage);

    ASSERT_TRUE(decapsulated.HasValue()) << "Error : " << decapsulated.Error().Message();
    ASSERT_NE(nullptr, decapsulated.Value());
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateSeedMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};
    std::uint32_t outKeyID{0};
    std::size_t newOutSize{0};
    ara::crypto::Guid generator;
    std::uint64_t version{0};
    auto res = h.decapsulateSeed({}, outKeyID, newOutSize, generator, version);
    ASSERT_FALSE(res);
}

TEST(KeyDecapsulatorPrivateCtx, DecapsulateKeyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};
    std::uint32_t outKeyID{0};
    std::size_t newOutSize{0};
    ara::crypto::Guid generator;
    std::uint64_t version{0};
    auto res = h.decapsulateKey({},
                                1,
                                KeyAlgId::kAes128,
                                KeyAlgId::kAes128,
                                kAllowDataEncryption,
                                outKeyID,
                                generator,
                                version,
                                newOutSize);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
