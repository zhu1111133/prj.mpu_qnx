#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "MockCipher.hpp"
#include "MockCryptoProviderConfigParser.hpp"
#include "MockFs.hpp"
#include "MockFsDir.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "config/seccfg/KeyStoreManager.hpp"
#include "config/seccfg/TypeUtil.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace
{
const keys::KeySlotPrototypeProps kDefaultPrototypeProps{
    KeySlotType::kApplication,
    kAlgIdUndefined,
    size_t{42},
    CryptoObjectType::kUndefined,
    false,
    true,
    -1,
    true,
    kAllowPrototypedOnly,
};

std::vector<uint8_t> CreateH1Flatbuffer()
{
    config::seccfg::Header1T h1;
    h1.crypto_provider = static_cast<uint16_t>(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    h1.key = 42;

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::Header1::Pack(fbb, &h1));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

std::vector<uint8_t> CreateH2Flatbuffer(ipc::crypto_providers::CryptoProviderId cryptoProvider,
                                        config::seccfg::KeyType keyType,
                                        const std::vector<std::vector<uint8_t>>& ksIds)
{
    config::seccfg::Header2T h2;
    h2.crypto_provider = ipc::crypto_providers::ServiceProviderToString(cryptoProvider);

    h2.key = std::make_unique<config::seccfg::KeyT>();
    h2.key->type = keyType;
    if (keyType == config::seccfg::KeyType::LOCAL)
    {
        h2.key->local = std::vector<uint8_t>(16, 42);
    }
    else
    {
        h2.key->hsm = 42;
    }

    for (const auto& ksId: ksIds)
    {
        h2.keyslots.push_back(api::utils::bytes::toHex(ksId));
    }

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::Header2::Pack(fbb, &h2));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

std::vector<uint8_t> CreateROKSFlatbuffer(const core::InstanceSpecifier& ispec, uint32_t ksUid)
{
    auto mapping = std::make_unique<config::seccfg::KeySlotMappingT>();
    mapping->uid = ksUid;
    mapping->instance_specifier = std::string{ispec.ToString().data(), ispec.ToString().size()};

    config::seccfg::KeySlotReadOnlyDataT ks{};

    ks.mappings.push_back(std::move(mapping));

    ks.crypto_provider =
        ipc::crypto_providers::ServiceProviderToString(ipc::crypto_providers::WOLFCRYPT_PROVIDER);

    ks.prototype_props = std::make_unique<config::seccfg::KeySlotPrototypePropsT>();
    config::seccfg::ConvertPrototypeProps(*ks.prototype_props, kDefaultPrototypeProps);

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::KeySlotReadOnlyData::Pack(fbb, &ks));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

std::vector<uint8_t>
CreateRWKSFlatbuffer(const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                     const std::vector<uint8_t> keyMaterial)
{
    config::seccfg::KeySlotReadWriteDataT ks{};
    ks.update_counter = 0;

    ks.content_props = std::make_unique<config::seccfg::KeySlotContentPropsT>();
    ks.content_props->object_uid = std::make_unique<config::seccfg::CryptoObjectUidT>();
    ks.content_props->object_uid->generator_uid = std::make_unique<config::seccfg::UuidT>();
    config::seccfg::ConvertContentProps(*ks.content_props, contentProps);

    ks.payload = std::make_unique<config::seccfg::KeyT>();
    ks.payload->type = config::seccfg::KeyType::LOCAL;
    ks.payload->local = keyMaterial;

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::KeySlotReadWriteData::Pack(fbb, &ks));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

} // namespace

class DaemonConfigSeccfgKeyStoreManager : public Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    MockCryptoProviderConfigParser mCryptoProviderConfigParser;
};

TEST_F(DaemonConfigSeccfgKeyStoreManager, ParseOk)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    core::InstanceSpecifier ksIspec{"dummy"};
    uint32_t ksUid{42};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = KeyAlgId::kAes128;
    ksContentProps.mObjectSize = 16;
    ksContentProps.mContentAllowedUsage = kAllowDataEncryption;
    ksContentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    const std::vector<uint8_t> ksKeyMaterial(16, 0);

    const auto roKsFlatbuffer = CreateROKSFlatbuffer(ksIspec, ksUid);
    const auto rwKsFlatbuffer = CreateRWKSFlatbuffer(ksContentProps, ksKeyMaterial);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot; ro first then rw
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke([&h2Flatbuffer, &roKsFlatbuffer, &rwKsFlatbuffer, &decryptCallCount](
                                   core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
            decryptCallCount++;
            if (decryptCallCount == 1)
            {
                return h2Flatbuffer;
            }
            if (decryptCallCount % 2 == 0)
            {
                return roKsFlatbuffer;
            }
            return rwKsFlatbuffer;
        }));

    // parse keystore
    {
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));
        auto res = m.parse();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // get all keyslot IDs for wolfssl provider
    {
        auto keyslotIds = m.getAllKeySlotIds(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
        ASSERT_TRUE(keyslotIds) << keyslotIds.Error().Message();
        ASSERT_EQ(keyslotIds->size(), 1);
    }

    // try first with an unexpected ispec
    {
        core::InstanceSpecifier badIspec{"a_very_unexpected_instance_specifier"};
        ASSERT_FALSE(m.getKeySlotId(badIspec, ksUid));
    }

    auto ksId = m.getKeySlotId(ksIspec, ksUid);
    ASSERT_TRUE(ksId) << ksId.Error().Message();
    ASSERT_EQ(*ksId, 0);

    // get associated provider
    {
        // valid id
        auto res = m.getAssociatedProviderHandle(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    }

    // get content props
    {
        // valid id
        auto res = m.GetContentProps(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, ksContentProps);
    }

    // GetPlainTextKey
    {
        // valid id
        IKeyStorageProvider::CryptoObject plainTextObject{};
        auto res = m.GetPlainTextKey(*ksId, plainTextObject);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(plainTextObject.Props, ksContentProps);
        ASSERT_TRUE(api::utils::bytes::eq(plainTextObject.Data, ksKeyMaterial));
    }

    // ExportKey
    {
        // valid id
        IKeyStorageProvider::CryptoObject exportObject{};
        auto res = m.ExportKey(*ksId, exportObject);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(exportObject.Props, ksContentProps);
        ASSERT_TRUE(api::utils::bytes::eq(exportObject.Data, ksKeyMaterial));
    }

    // get prototype props
    {
        // valid id
        auto res = m.getPrototypeProps(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, kDefaultPrototypeProps);
    }

    // get update counter
    {
        // valid id
        auto res = m.GetUpdateCounter(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, 0);
    }

    // get key material
    {
        // null input buffer
        ASSERT_FALSE(m.GetCryptoMaterial(*ksId, nullptr, 0));

        std::array<uint8_t, 64> buf{};

        // wrong size for input buffer
        ASSERT_FALSE(m.GetCryptoMaterial(*ksId, buf.data(), 0));

        auto res = m.GetCryptoMaterial(*ksId, &buf[0], sizeof(buf));
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // clear the keyslot
    {
        auto res = m.Clear(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // is keyslot empty
    {
        auto res = m.IsKeySlotEmpty(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // update the keyslot
    {
        IKeyStorageProvider::CryptoMaterialContentPropertiesType propsType;
        propsType.mObjectUid = ara::crypto::CryptoObjectUid{
            ara::crypto::Uuid{1, 2},
            42,
        };
        propsType.mAlgId = KeyAlgId::kAes128;
        propsType.mObjectSize = 16;
        propsType.mContentAllowedUsage = kAllowDataEncryption;
        propsType.mObjectType = CryptoObjectType::kSymmetricKey;
        const IKeyStorageProvider::CryptoObject cryptoObj{propsType, {0}};
        CryptoObjectHandleType objectHandle = 0;
        ResourceId resId = 0;
        std::shared_ptr<svc::crypto::ksp::test::MockIRuntimeKeyContainer> runCon =
            std::make_shared<svc::crypto::ksp::test::MockIRuntimeKeyContainer>();

        EXPECT_CALL(*runCon, GetCryptoObject(resId))
            .WillOnce(Return(
                core::Result<const IKeyStorageProvider::CryptoObject>::FromValue(cryptoObj)));

        auto res = m.UpdateKeySlot(*ksId, runCon, objectHandle, false);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // is keyslot empty
    {
        auto res = m.IsKeySlotEmpty(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_FALSE(*res);
    }

    // clear the keyslot fails because of ksp insert
    {
        auto& ksp = KeyStorageProviderFactory::GetKeyStorageProvider();

        auto* kspMock = dynamic_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)));

        ASSERT_FALSE(m.Clear(*ksId));

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }

    // CopyToKeySlot with invalid handle
    {
        auto rkc = std::make_shared<NiceMock<svc::crypto::ksp::test::MockIRuntimeKeyContainer>>();

        EXPECT_CALL(*rkc, GetCryptoObject)
            .WillOnce(Return(
                core::Result<const svc::crypto::ksp::IKeyStorageProvider::CryptoObject>::FromError(
                    CryptoErrc::kRuntimeFault)));

        svc::crypto::ksp::CryptoObjectHandleType handle{0};

        auto res = m.CopyToKeySlot(42, rkc, handle, false);
        ASSERT_FALSE(res);
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetKeyslotIdFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    core::InstanceSpecifier ispec{"dummy"};
    ASSERT_FALSE(m.getKeySlotId(ispec, 0));
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, H1ParseFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    EXPECT_CALL(roDir, ReadFile).WillOnce(Return(false));
    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                {std::make_pair("", "")})));

    ASSERT_TRUE(m.parse());
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, H2ParseFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    // key insert fails
    {
        EXPECT_CALL(roDir, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                    if (file.find("h1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    return true;
                }));

        auto& ksp = KeyStorageProviderFactory::GetKeyStorageProvider();

        auto* kspMock = dynamic_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));
        ASSERT_FALSE(m.parse());

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }

    // h2 file read fails
    {
        EXPECT_CALL(roDir, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                    if (file.find("h1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    if (file.find("h2") != std::string::npos)
                    {
                        return false;
                    }
                    return true;
                }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_TRUE(m.parse());
    }

    // h2 decrypt fails
    {
        EXPECT_CALL(roDir, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                    if (file.find("h1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                    }
                    return true;
                }));

        EXPECT_CALL(cipher, Decrypt)
            .WillOnce(Return(
                core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kRuntimeFault)));

        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));
        ASSERT_TRUE(m.parse());
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, KsParseFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    // h2 crypto provider not supported
    {
        const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::PROVIDER_NOT_DEFINED,
                                                     config::seccfg::KeyType::HSM,
                                                     ksHashes);

        EXPECT_CALL(cipher, Decrypt)
            .WillOnce(
                Invoke([&h2Flatbuffer](core::Span<const uint8_t> buf,
                                       core::Span<const uint8_t> nonce,
                                       ipc::crypto_providers::CryptoProviderId cp,
                                       IKeyStorageProvider& ksp,
                                       ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
                    return h2Flatbuffer;
                }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_FALSE(m.parse());
    }

    // h2 key type not supported
    {
        const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                     config::seccfg::KeyType::HSM,
                                                     ksHashes);

        EXPECT_CALL(cipher, Decrypt)
            .WillOnce(
                Invoke([&h2Flatbuffer](core::Span<const uint8_t> buf,
                                       core::Span<const uint8_t> nonce,
                                       ipc::crypto_providers::CryptoProviderId cp,
                                       IKeyStorageProvider& ksp,
                                       ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
                    return h2Flatbuffer;
                }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_FALSE(m.parse());
    }

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(
            Invoke([&h2Flatbuffer](core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
                return h2Flatbuffer;
            }));

    // insert key fails
    {
        auto& ksp = KeyStorageProviderFactory::GetKeyStorageProvider();

        auto* kspMock = dynamic_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        // core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)

        int insertCallCount = 0;
        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Invoke(
                [&insertCallCount](
                    const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                    const std::uint8_t* keyData,
                    size_t keyDataSize) -> core::Result<ResourceId> {
                    insertCallCount++;
                    if (insertCallCount == 1)
                    {
                        return core::Result<ResourceId>::FromValue();
                    }
                    return core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault);
                }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_FALSE(m.parse());

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }

    // ks file read fails
    {
        EXPECT_CALL(roDir, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                    if (file.find("h1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    if (file.find("h2") != std::string::npos)
                    {
                        return true;
                    }
                    return false;
                }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_TRUE(m.parse());
    }

    // ks decrypt fails
    {
        EXPECT_CALL(roDir, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                    if (file.find("h1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                    }
                    return true;
                }));

        int decryptCallCount = 0;
        EXPECT_CALL(cipher, Decrypt)
            .WillRepeatedly(Invoke([&decryptCallCount, &h2Flatbuffer](
                                       core::Span<const uint8_t> buf,
                                       core::Span<const uint8_t> nonce,
                                       ipc::crypto_providers::CryptoProviderId cp,
                                       IKeyStorageProvider& ksp,
                                       ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
                decryptCallCount++;
                if (decryptCallCount == 1)
                {
                    return h2Flatbuffer;
                }
                return core::Result<std::vector<std::uint8_t>>::FromError(
                    CryptoErrc::kRuntimeFault);
            }));
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));

        ASSERT_TRUE(m.parse());
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, CallGettersWithInvalidId)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const KeySlotId id = 42;

    // get all keyslot IDs for unexpected provider
    {
        auto keyslotIds = m.getAllKeySlotIds(ipc::crypto_providers::PROVIDER_NOT_DEFINED);
        ASSERT_TRUE(keyslotIds) << keyslotIds.Error().Message();
        ASSERT_EQ(keyslotIds->size(), 0);
    }

    ASSERT_FALSE(m.GetContentProps(id));
    ASSERT_FALSE(m.getPrototypeProps(id));
    ASSERT_FALSE(m.getAssociatedProviderHandle(id));
    ASSERT_FALSE(m.GetCryptoMaterial(id, nullptr, 0));
    ASSERT_FALSE(m.GetUpdateCounter(id));
    ASSERT_FALSE(m.Clear(id));
    ASSERT_FALSE(m.IsKeySlotEmpty(id));
    {
        IKeyStorageProvider::CryptoMaterialContentPropertiesType propsType;
        const IKeyStorageProvider::CryptoObject cryptoObj{propsType, {0}};
        CryptoObjectHandleType objectHandle = 0;
        ResourceId resId = 0;
        auto runCon = std::make_shared<svc::crypto::ksp::test::MockIRuntimeKeyContainer>();

        EXPECT_CALL(*runCon, GetCryptoObject(resId))
            .WillOnce(Return(
                core::Result<const IKeyStorageProvider::CryptoObject>::FromValue(cryptoObj)));
        ASSERT_FALSE(m.UpdateKeySlot(id, runCon, objectHandle, 0));
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, RootPath)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;

    // without trailing /
    {
        config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir, "/foo/bar"};
    }

    // with trailing /
    {
        config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir, "/foo/bar/"};
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, TypeUtil)
{
    // ConvertObjectType
    {
        constexpr size_t len{6};

        constexpr std::array<config::seccfg::CryptoObjectType, len> seccfgValues{
            config::seccfg::CryptoObjectType::kUndefined,
            config::seccfg::CryptoObjectType::kSymmetricKey,
            config::seccfg::CryptoObjectType::kPrivateKey,
            config::seccfg::CryptoObjectType::kPublicKey,
            config::seccfg::CryptoObjectType::kSignature,
            config::seccfg::CryptoObjectType::kSecretSeed,
        };

        constexpr std::array<ara::crypto::CryptoObjectType, len> araValues{
            ara::crypto::CryptoObjectType::kUndefined,
            ara::crypto::CryptoObjectType::kSymmetricKey,
            ara::crypto::CryptoObjectType::kPrivateKey,
            ara::crypto::CryptoObjectType::kPublicKey,
            ara::crypto::CryptoObjectType::kSignature,
            ara::crypto::CryptoObjectType::kSecretSeed,
        };

        for (size_t i = 0; i < seccfgValues.size(); ++i)
        {
            auto res = config::seccfg::ConvertObjectType(seccfgValues.at(i));
            ASSERT_EQ(res, araValues.at(i));
        }

        for (size_t i = 0; i < araValues.size(); ++i)
        {
            auto res = config::seccfg::ConvertObjectType(araValues.at(i));
            ASSERT_EQ(res, seccfgValues.at(i));
        }
    }

    // ConvertKeySlotType
    {
        constexpr size_t len{3};

        constexpr std::array<config::seccfg::KeySlotType, len> seccfgValues{
            config::seccfg::KeySlotType::kUnknown,
            config::seccfg::KeySlotType::kMachine,
            config::seccfg::KeySlotType::kApplication,
        };

        constexpr std::array<ara::crypto::KeySlotType, len> araValues{
            static_cast<ara::crypto::KeySlotType>(config::seccfg::KeySlotType::kUnknown),
            ara::crypto::KeySlotType::kMachine,
            ara::crypto::KeySlotType::kApplication,
        };

        for (size_t i = 0; i < seccfgValues.size(); ++i)
        {
            auto res = config::seccfg::ConvertKeySlotType(seccfgValues.at(i));
            ASSERT_EQ(res, araValues.at(i));
        }

        for (size_t i = 0; i < araValues.size(); ++i)
        {
            auto res = config::seccfg::ConvertKeySlotType(araValues.at(i));
            ASSERT_EQ(res, seccfgValues.at(i));
        }

        config::seccfg::ConvertKeySlotType(static_cast<ara::crypto::KeySlotType>(0));
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderIdMapping_Empty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
                CryptoErrc::kEmptyContainer)));
    auto res = m.parse();
    ASSERT_TRUE(res);

    auto ret = m.GetCryptoProviderIdMapping();
    ASSERT_EQ(ret->size(), 1); // always 1 because of "default" provider
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderIdMapping_Not_Empty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    core::InstanceSpecifier ksIspec{"dummy"};
    uint32_t ksUid{42};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = kAlgIdUndefined;
    ksContentProps.mObjectSize = 0;
    ksContentProps.mContentAllowedUsage = 0;
    ksContentProps.mObjectType = CryptoObjectType::kUndefined;

    const std::vector<uint8_t> ksKeyMaterial(32, 0);

    const auto ksFlatbuffer = CreateROKSFlatbuffer(ksIspec, ksUid);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke([&h2Flatbuffer, &ksFlatbuffer, &decryptCallCount](
                                   core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
            std::vector<std::uint8_t> plaintext;
            if (decryptCallCount == 0)
            {
                plaintext = h2Flatbuffer;
            }
            else
            {
                plaintext = ksFlatbuffer;
            }
            decryptCallCount++;
            return plaintext;
        }));

    // parse keystore
    {
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));
        auto res = m.parse();
        ASSERT_TRUE(res);
    }

    auto ret = m.GetCryptoProviderConfigMapping();
    ASSERT_FALSE(ret.Value().empty());
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderConfigMapping_Empty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
                CryptoErrc::kEmptyContainer)));
    auto res = m.parse();
    ASSERT_TRUE(res);

    auto ret = m.GetCryptoProviderConfigMapping();
    ASSERT_EQ(ret->size(), 1); // always 1 because of "default" provider
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderConfigMapping_Not_Empty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    core::InstanceSpecifier ksIspec{"dummy"};
    uint32_t ksUid{42};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = kAlgIdUndefined;
    ksContentProps.mObjectSize = 0;
    ksContentProps.mContentAllowedUsage = 0;
    ksContentProps.mObjectType = CryptoObjectType::kUndefined;

    const std::vector<uint8_t> ksKeyMaterial(32, 0);

    const auto ksFlatbuffer = CreateROKSFlatbuffer(ksIspec, ksUid);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke([&h2Flatbuffer, &ksFlatbuffer, &decryptCallCount](
                                   core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
            std::vector<std::uint8_t> plaintext;
            if (decryptCallCount == 0)
            {
                plaintext = h2Flatbuffer;
            }
            else
            {
                plaintext = ksFlatbuffer;
            }
            decryptCallCount++;
            return plaintext;
        }));

    // parse keystore
    {
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair("", "")})));
        auto res = m.parse();
        ASSERT_TRUE(res);
    }

    auto ret = m.GetCryptoProviderConfigMapping();
    ASSERT_FALSE(ret.Value().empty());
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderId_Empty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const ara::core::InstanceSpecifier instExample{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"};

    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
                CryptoErrc::kEmptyContainer)));
    auto res = m.parse();
    ASSERT_TRUE(res);

    auto ret = m.GetCryptoProviderId(instExample, 0U);
    ASSERT_FALSE(ret) << ret.Error().Message();
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderId_NotEmpty)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const ara::core::InstanceSpecifier instExample{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    core::InstanceSpecifier ksIspec{"dummy"};
    uint32_t ksUid{42};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = kAlgIdUndefined;
    ksContentProps.mObjectSize = 0;
    ksContentProps.mContentAllowedUsage = 0;
    ksContentProps.mObjectType = CryptoObjectType::kUndefined;

    const std::vector<uint8_t> ksKeyMaterial(32, 0);

    const auto ksFlatbuffer = CreateROKSFlatbuffer(ksIspec, ksUid);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke([&h2Flatbuffer, &ksFlatbuffer, &decryptCallCount](
                                   core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
            std::vector<std::uint8_t> plaintext;
            if (decryptCallCount == 0)
            {
                plaintext = h2Flatbuffer;
            }
            else
            {
                plaintext = ksFlatbuffer;
            }
            decryptCallCount++;
            return plaintext;
        }));

    // parse keystore
    {
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair(
                        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP",
                        "WOLFCRYPT_PROVIDER")})));
        auto res = m.parse();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto ret = m.GetCryptoProviderId(instExample, 0U);

    ASSERT_TRUE(ret);
    ASSERT_EQ(ret.Value(), ipc::crypto_providers::WOLFCRYPT_PROVIDER);
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetCryptoProviderId_NotEmpty_BadInstance)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    const ara::core::InstanceSpecifier instExample{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/BadInstance"};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(roDir, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](core::StringView file, core::Vector<uint8_t>& buf) -> bool {
                if (file.find("h1") != std::string::npos)
                {
                    buf = h1Flatbuffer;
                }
                return true;
            }));

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    const auto h2Flatbuffer = CreateH2Flatbuffer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                 config::seccfg::KeyType::LOCAL,
                                                 ksHashes);

    core::InstanceSpecifier ksIspec{"dummy"};
    uint32_t ksUid{42};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = kAlgIdUndefined;
    ksContentProps.mObjectSize = 0;
    ksContentProps.mContentAllowedUsage = 0;
    ksContentProps.mObjectType = CryptoObjectType::kUndefined;

    const std::vector<uint8_t> ksKeyMaterial(32, 0);

    const auto ksFlatbuffer = CreateROKSFlatbuffer(ksIspec, ksUid);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke([&h2Flatbuffer, &ksFlatbuffer, &decryptCallCount](
                                   core::Span<const uint8_t> buf,
                                   core::Span<const uint8_t> nonce,
                                   ipc::crypto_providers::CryptoProviderId cp,
                                   IKeyStorageProvider& ksp,
                                   ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
            std::vector<std::uint8_t> plaintext;
            if (decryptCallCount == 0)
            {
                plaintext = h2Flatbuffer;
            }
            else
            {
                plaintext = ksFlatbuffer;
            }
            decryptCallCount++;
            return plaintext;
        }));

    // parse keystore
    {
        EXPECT_CALL(mCryptoProviderConfigParser, Parse)
            .WillOnce(Return(
                ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                    {std::make_pair(
                        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP",
                        "WOLFCRYPT_PROVIDER")})));
        auto res = m.parse();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    auto ret = m.GetCryptoProviderId(instExample, 0U);
    ASSERT_FALSE(ret) << ret.Error().Message();
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, Parse_RoDirOpenFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                {std::make_pair("", "")})));

    EXPECT_CALL(roDir, Open).WillOnce(Return(false));

    auto res = m.parse();
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, Parse_RwDirOpenFails)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    EXPECT_CALL(mCryptoProviderConfigParser, Parse)
        .WillOnce(
            Return(ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(
                {std::make_pair("", "")})));

    EXPECT_CALL(rwDir, Open).WillOnce(Return(false));
    auto res = m.parse();
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, getKeyDeployment)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    m.getKeyDeployment(0);
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, LoadHeader2_CorruptedFlatbuffer)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    NiceMock<MockKeyStorageProvider> ksp;

    EXPECT_CALL(roDir, ReadFile).WillOnce(Return(true));

    const std::vector<std::uint8_t> fbs = {1, 2, 3, 4};
    EXPECT_CALL(cipher, Decrypt)
        .WillOnce(Return(core::Result<std::vector<std::uint8_t>>::FromValue(fbs)));

    auto res = m.LoadHeader2(ipc::crypto_providers::DEFAULT_PROVIDER, ksp, 0, {});
    ASSERT_FALSE(res);
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, LoadKeySlot_CorruptedFlatbuffer)
{
    NiceMock<MockFsDir> roDir;
    NiceMock<MockFsDir> rwDir;
    NiceMock<MockFsDir> cpDir;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, roDir, rwDir, cpDir};

    NiceMock<MockKeyStorageProvider> ksp;

    EXPECT_CALL(roDir, ReadFile).WillOnce(Return(true));

    const std::vector<std::uint8_t> fbs = {1, 2, 3, 4};
    EXPECT_CALL(cipher, Decrypt)
        .WillOnce(Return(core::Result<std::vector<std::uint8_t>>::FromValue(fbs)));

    auto res = m.LoadReadOnlyKeySlot("", ipc::crypto_providers::DEFAULT_PROVIDER, ksp, 0, {});
    ASSERT_FALSE(res);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
