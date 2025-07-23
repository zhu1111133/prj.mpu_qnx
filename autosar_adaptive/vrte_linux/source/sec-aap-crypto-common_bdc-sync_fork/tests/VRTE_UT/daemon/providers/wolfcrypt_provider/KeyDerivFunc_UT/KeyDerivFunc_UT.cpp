#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <cstdint>

#include "AlgId.hpp"
#include "MockIRamKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "datastore/Kdf.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"

namespace ara

{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

std::shared_ptr<datastore::kdf::DataWrapper> GetDw()
{
    std::uint64_t id = 0;
    datastore::GetInstance().Kdf.Add(id);
    return datastore::GetInstance().Kdf.Get(id);
}

class DaemonWolfsslKeyDerivFunc : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
};

TEST_F(DaemonWolfsslKeyDerivFunc, SetSheConst)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp);

    kdf.SetSHEConst(0);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetDataWrapper)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp);
    kdf.Init(0, 0);

    datastore::kdf::DataWrapper::Sptr kDFDataWrapper = datastore::GetInstance().Kdf.Get(1);
    kdf.SetDataWrapper(kDFDataWrapper);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Init)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp);
    kdf.Init(0, 0);
}

TEST_F(DaemonWolfsslKeyDerivFunc, AddSalt)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp);

    const std::uint8_t salt = 0;
    const std::size_t size = 1;
    auto ret = kdf.AddSalt(&salt, size);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_EmptySalt)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    auto ret = kdf.Derive(keyId, generator, version);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DeriveMP)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[16]{0};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::AES_MP);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(keyId, generator, version);

    std::uint8_t mem[32] = {0};

    /// Insert into key store fails
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>({&mem[0], 32})));
    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(core::Result<keystore::ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) { memset(out, 42, 16); }));

    ret = kdf.Derive(keyId, generator, version);
    ASSERT_NE(ret, CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>({&mem[0], 32})));
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(core::Result<keystore::ResourceId>({0})));

    ret = kdf.Derive(keyId, generator, version);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DeriveMP_SetKeyFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[16]{0};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::AES_MP);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    std::uint8_t mem[32] = {0};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>({&mem[0], 32})));

    int count = 0;

    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect)
        .WillRepeatedly(Invoke([&count](Aes* aes, const byte* key, word32 len, const byte* iv, int dir)->int{
            count++;
            if(count == 1)
                return 0;
            else 
                return -1;

        }));

    auto ret = kdf.Derive(keyId, generator, version);
    ASSERT_EQ(ret, CryptoErrc::kRuntimeFault) << "Error : "  << MakeErrorCode(ret, 0).Message();
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_KeySize0)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(0);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    auto ret = kdf.Derive(keyId, generator, version);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_NoSrcKm)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(keyId, generator, version);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_NoContentProps)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(keyId, generator, version);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_WC_PBDKF2_FAIL)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(-1));

    auto ret = kdf.Derive(keyId, generator, version);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_Insert_Fail)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(0));
    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(core::Result<keystore::ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(keyId, generator, version);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);
    dw->SetAlgId(CtxAlgId::PBKDF2);

    std::uint32_t keyId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version;

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(0));
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(core::Result<keystore::ResourceId>({0})));

    auto ret = kdf.Derive(keyId, generator, version);

    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, ConfigIterations)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    auto ret = kdf.ConfigIterations(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial_ContentPropsFails)
{
    std::uint32_t kdfId = 1;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<CryptoMaterialContentProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto setSourceKeyRes = kdf.SetSourceKeyMaterial(kdfId);
    ASSERT_EQ(setSourceKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial_DifferentProvider)
{
    std::uint32_t kdfId = 1;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(kdf.SetSourceKeyMaterial(kdfId), CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    auto ret = kdf.SetSourceKeyMaterial(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, AddSecretSalt)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp);

    auto ret = kdf.AddSecretSalt(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ;
    ret = kdf.AddSecretSalt(1);
    ASSERT_NE(ret, CryptoErrc::kNoError);

    std::uint8_t mem[32] = {0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>({&mem[0], 32})));
    ret = kdf.AddSecretSalt(1);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
