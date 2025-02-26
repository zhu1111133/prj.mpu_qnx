/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "MockKeyDerivationFunctionCtx.hpp"
#include "MockPrivateKey.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "ObjectAllocator.hpp"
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
class KeyDecapsulatorPrivateCtx_UT : public testing::Test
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};
    decapsulatorCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, GetEncapsulatedSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto size = decapsulatorCtx.GetEncapsulatedSize();
    ASSERT_EQ(size, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, GetKekEntropy)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto entropy = decapsulatorCtx.GetKekEntropy();
    ASSERT_EQ(entropy, 0);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto reset = decapsulatorCtx.Reset();
    ASSERT_TRUE(reset) << "Error : " << reset.Error().Message();
    ASSERT_TRUE(reset.HasValue());
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = decapsulatorCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, GetExtentionsService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    auto extension = decapsulatorCtx.GetExtensionService();
    ASSERT_NE(nullptr, extension);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};

    KeyDecapsulatorPrivateCtxImpl decapsulatorCtx{CtxAlgId::KEM_RSA_2048,
                                                  nullptr,
                                                  ipc::Connection::Uptr{ipc.mMock}};

    CryptoPrimitiveId::Uptr aPrimitive = decapsulatorCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, aPrimitive);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, SetKey_OK)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, SetKey_IncompatiblePrivateKey)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, SetKey_AllowUsageFailed)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, SetKey_Failed)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_NotInitialized)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_InvalidMemRegionSize)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_WrongKekAlgId)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_RequestNotSent)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_Failed)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_OK_KEYWRAP_AES_128)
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
                                                       core::nullopt);

    ASSERT_TRUE(decapsulated.HasValue()) << "Error" << decapsulated.Error().Message();
    ASSERT_NE(nullptr, decapsulated.Value());
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_OK_KEYWRAP_AES_192)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKey_OK_KEYWRAP_AES_256)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeed_NotInitialized)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeed_RequestNotSent)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeed_Failed)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeed_InvalidMemRegionSize)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeed_OK)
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

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateSeedMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};
    std::size_t newOutSize{0};
    CryptoObject ::COIdentifier coid;
    auto res = h.decapsulateSeed({}, newOutSize, coid);
    ASSERT_FALSE(res);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, DecapsulateKeyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    KeyDecapsulatorPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};
    std::size_t newOutSize{0};
    CryptoObject ::COIdentifier coid;
    auto res = h.decapsulateKey({},
                                1,
                                KeyAlgId::kAes128,
                                KeyAlgId::kAes128,
                                kAllowDataEncryption,
                                coid,
                                newOutSize);
    ASSERT_FALSE(res);
}

TEST_F(KeyDecapsulatorPrivateCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDecapsulatorCtx};
    auto ctx = new KeyDecapsulatorPrivateCtxImpl{CtxAlgId::KEM_RSA_2048,
                                                 nullptr,
                                                 ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
