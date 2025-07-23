#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <cstdint>

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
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
    IKeyStorageProvider::CryptoMaterialContentPropertiesType mContentPropsFromKsp;
};

TEST_F(DaemonWolfsslKeyDerivFunc, SetSheConst)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp, CtxAlgId::PBKDF2_SHA_224);

    kdf.SetSHEConst(0);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Init)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp, CtxAlgId::PBKDF2_SHA_224);
    kdf.Init(0, 0, 0, {});
}

TEST_F(DaemonWolfsslKeyDerivFunc, AddSalt)
{
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(GetDw(), mKsp, CtxAlgId::PBKDF2_SHA_224);

    const std::array<uint8_t, 1> salt{};
    auto ret = kdf.AddSalt(salt);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_EmptySalt)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2_SHA_224);

    cryp::CryptoObject::COIdentifier coid{};

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_EmptySalt)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    cryp::CryptoObject::COIdentifier coid{};

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DeriveMP)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 16> salt{};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::AES_MP);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    cryp::CryptoObject::COIdentifier coid{};

    auto ret = kdf.Derive(true, true, coid);

    std::array<uint8_t, 32> mem{};

    /// Insert into key store fails
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(mem)));
    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(core::Result<ksp::ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) {
            memset(out, 42, 16);
            return 16;
        }));

    ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(mem)));
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(core::Result<ksp::ResourceId>({0})));

    ret = kdf.Derive(true, true, coid);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DeriveMP_SetKeyFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 16> salt{};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::AES_MP);

    cryp::CryptoObject::COIdentifier coid{};

    std::array<uint8_t, 32> mem{};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(mem)));

    int count = 0;

    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect)
        .WillRepeatedly(
            Invoke([&count](Aes* aes, const byte* key, word32 len, const byte* iv, int dir) -> int {
                count++;
                if (count == 1)
                {
                    return 0;
                }
                return -1;
            }));

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_EQ(ret, CryptoErrc::kRuntimeFault) << "Error : " << MakeErrorCode(ret, 0).Message();
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_KeySize0)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(0);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_KeySize0)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(0);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_NoSrcKm)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_NoSrcKm)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_NoContentProps)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_NoContentProps)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_WC_PBDKF2_FAIL)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(-1));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_WC_HKDF_Fails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_HKDF).WillOnce(Return(-1));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2_Insert_Fail)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(0));
    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(core::Result<ksp::ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, Derive_HKDF_Insert_Fail)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));

    EXPECT_CALL(mWolfssl, wc_HKDF).WillOnce(Return(0));

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(core::Result<ksp::ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DerivePBKDF2)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));
    EXPECT_CALL(mWolfssl, wc_PBKDF2).WillOnce(Return(0));
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(core::Result<ksp::ResourceId>({0})));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, DeriveHKDF)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);
    dw->SetTargetAlgId(KeyAlgId::kAes128);

    cryp::CryptoObject::COIdentifier coid{};

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::HKDF_SHA_256);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(
            Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>(props)));

    EXPECT_CALL(mWolfssl, wc_HKDF).WillOnce(Return(0));

    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(core::Result<ksp::ResourceId>({0})));

    auto ret = kdf.Derive(true, true, coid);

    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, ConfigIterations)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    auto ret = kdf.ConfigIterations(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial_ContentPropsFails)
{
    std::uint32_t kdfId = 1;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto setSourceKeyRes = kdf.SetSourceKeyMaterial(kdfId);
    ASSERT_EQ(setSourceKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial_DifferentProvider)
{
    std::uint32_t kdfId = 1;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(mContentPropsFromKsp));

    ASSERT_EQ(kdf.SetSourceKeyMaterial(kdfId), CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslKeyDerivFunc, SetSourceKeyMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    mContentPropsFromKsp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(mContentPropsFromKsp));

    auto ret = kdf.SetSourceKeyMaterial(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDerivFunc, AddSecretSalt)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf(dw, mKsp, CtxAlgId::PBKDF2);

    auto ret = kdf.AddSecretSalt(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ;
    ret = kdf.AddSecretSalt(1);
    ASSERT_NE(ret, CryptoErrc::kNoError);

    std::array<uint8_t, 32> mem{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(mem)));
    ret = kdf.AddSecretSalt(1);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
