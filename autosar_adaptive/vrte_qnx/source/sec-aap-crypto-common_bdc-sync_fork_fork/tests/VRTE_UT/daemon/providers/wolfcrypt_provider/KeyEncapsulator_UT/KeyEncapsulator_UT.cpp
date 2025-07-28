#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "MockIRuntimeKeyContainer.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyEncapsulatorImpl.hpp"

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

class DaemonWolfsslKeyEncapsulator : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslKeyEncapsulator, SetKey)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};
    std::uint32_t keyId = 1;

    ASSERT_TRUE(encapsulator.SetKey(keyId) == ara::crypto::CryptoErrc::kNoError)
        << MakeErrorCode(encapsulator.SetKey(keyId), 0).Message();
}

TEST_F(DaemonWolfsslKeyEncapsulator, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));
    const auto err = encapsulator.SetKey(42);
    ASSERT_EQ(err, CryptoErrc::kIncompatibleObject) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslKeyEncapsulator, SetKeyContentPropsFails)
{
    std::uint32_t keyId = 1;
    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));
    auto setKeyRes = encapsulator.SetKey(keyId);
    ASSERT_EQ(setKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator(mKsp);
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::array<uint8_t, 1024> out{};

    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    EXPECT_CALL(mWolfssl, wc_AesKeyWrap).WillOnce(Return(16));

    ASSERT_EQ(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_kdfDeriveFail)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_InvalidKDF)
{
    std::uint64_t kdfId = 0;
    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_EncryptionFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, EncapsulateRandomIntInsertFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, EncapsulateOutBufferTooSmall)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 0;
    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, nullptr, outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_KekDataFail)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    const std::uint64_t kdfId = 0;

    // keep these unique
    const std::uint32_t keyId = 1;
    const std::uint32_t keyingDataId = 1;

    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(keyId), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(keyingDataId), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    auto kspGetCryptoObjectData = [](ResourceId resourceId)
        -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
        if (resourceId == kdfId)
        {
            return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource);
        }
        return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue();
    };

    EXPECT_CALL(mKsp, GetCryptoObjectData).WillRepeatedly(Invoke(kspGetCryptoObjectData));
    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError)
        << "failed to get kekData: %s";
}

TEST_F(DaemonWolfsslKeyEncapsulator, EncapsulateFailedToGetKeyingData)
{
    const std::uint64_t kdfId = 0;

    // keep these unique
    const std::uint32_t keyingDataId = 1;
    const std::uint32_t keyId = 1;

    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(keyId), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(keyingDataId), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    auto kspGetCryptoObjectData = [](ResourceId resourceId)
        -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
        if (resourceId == keyingDataId)
        {
            return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource);
        }
        return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue();
    };

    EXPECT_CALL(mKsp, GetCryptoObjectData).WillRepeatedly(Invoke(kspGetCryptoObjectData));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate__init)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(-1));
    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_read_unsigned_bin)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_mod)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_mod).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_unsigned_bin_len)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_to_unsigned_bin_len).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Encapsulate_AesKeyWrapFail)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    EXPECT_CALL(mWolfssl, wc_AesKeyWrap).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, SetKeyInvalidKeyId)
{
    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_NE(encapsulator.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, RngInit_Failed)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);
    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyEncapsulator, Rng_Generate)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    providers::wolfcrypt_provider::KeyEncapsulatorImpl encapsulator{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(encapsulator.SetKey(0), CryptoErrc::kNoError);

    ASSERT_EQ(encapsulator.AddKeyingData(1), CryptoErrc::kNoError);

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};

    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    std::size_t outLen = 1024;
    std::vector<uint8_t> out{};
    out.resize(outLen);

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock).WillOnce(Return(-1));

    ASSERT_NE(encapsulator.Encapsulate(kdfId, CtxAlgId::KEYWRAP_AES_128, out.data(), outLen),
              CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
