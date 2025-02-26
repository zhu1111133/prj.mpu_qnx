#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "MockCipher.hpp"
#include "MockFsUtil.hpp"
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
using std::vector;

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
    h2.crypto_provider = static_cast<uint16_t>(cryptoProvider);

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
        auto entry = std::make_unique<config::seccfg::KeySlotIndexEntryT>();
        entry->id = api::utils::bytes::toHex(ksId);
        h2.keyslot_index.push_back(std::move(entry));
    }

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::Header2::Pack(fbb, &h2));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

std::vector<uint8_t> CreateKSFlatbuffer(
    const core::InstanceSpecifier& ispec,
    uint32_t ksUid,
    const svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
        contentProps,
    const std::vector<uint8_t> keyMaterial)
{
    config::seccfg::KeySlotT ks;
    ks.instance_specifier = std::string(ispec.ToString().data(), ispec.ToString().size());
    ks.uid = ksUid;

    ks.ks_header = std::make_unique<config::seccfg::KeySlotHeaderT>();
    ks.ks_header->crypto_provider =
        static_cast<uint16_t>(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    ks.ks_header->update_counter = 0;

    ks.prototype_props = std::make_unique<config::seccfg::KeySlotPrototypePropsT>();
    config::seccfg::ConvertPrototypeProps(*ks.prototype_props, kDefaultPrototypeProps);

    ks.content_props = std::make_unique<config::seccfg::KeySlotContentPropsT>();
    ks.content_props->object_uid = std::make_unique<config::seccfg::CryptoObjectUidT>();
    ks.content_props->object_uid->generator_uid = std::make_unique<config::seccfg::UuidT>();
    config::seccfg::ConvertContentProps(*ks.content_props, contentProps);

    ks.payload = std::make_unique<config::seccfg::KeyT>();
    ks.payload->type = config::seccfg::KeyType::LOCAL;
    ks.payload->local = keyMaterial;

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::KeySlot::Pack(fbb, &ks));

    auto* const b = fbb.GetBufferPointer();
    return {b, b + fbb.GetSize()};
}

} // namespace

class DaemonConfigSeccfgKeyStoreManager : public Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonConfigSeccfgKeyStoreManager, ParseOk)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    EXPECT_CALL(fs, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                if (file.find("header1") != std::string::npos)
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

    svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType ksContentProps;
    ksContentProps.mAlgId = kAlgIdUndefined;
    ksContentProps.mObjectSize = 0;
    ksContentProps.mContentAllowedUsage = 0;
    ksContentProps.mObjectType = CryptoObjectType::kUndefined;

    const std::vector<uint8_t> ksKeyMaterial(32, 0);

    const auto ksFlatbuffer = CreateKSFlatbuffer(ksIspec, ksUid, ksContentProps, ksKeyMaterial);

    // count how many times Decrypt was called
    // first call -> return H1
    // further calls -> return keyslot
    int decryptCallCount = 0;

    EXPECT_CALL(cipher, Decrypt)
        .WillRepeatedly(Invoke(
            [&h2Flatbuffer, &ksFlatbuffer, &decryptCallCount](
                core::Span<const uint8_t> buf,
                core::Span<const uint8_t> nonce,
                ipc::crypto_providers::CryptoProviderId cp,
                svc::crypto::keystore::IKeyStorageProvider& ksp,
                svc::crypto::keystore::ResourceId key) -> core::Result<std::vector<std::uint8_t>> {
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
        auto res = m.parse();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // get all keyslot IDs for wolfssl provider
    {
        auto keyslotIds = m.getAllKeySlotIds(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
        ASSERT_TRUE(keyslotIds) << keyslotIds.Error().Message();
        ASSERT_EQ(keyslotIds->size(), 1);
    }

    // get keyslot id
    EXPECT_CALL(mWolfssl, wc_Sha256Hash)
        .WillRepeatedly(Invoke([&ksHashes](const byte* data, word32 len, byte* hash) -> int {
            std::memcpy(hash, ksHashes[0].data(), ksHashes[0].size());
            return 0;
        }));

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
        auto res = m.getContentProps(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, ksContentProps);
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
        auto res = m.getUpdateCounter(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, 0);
    }

    // is keyslot empty
    {
        auto res = m.isKeySlotEmpty(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // get key material
    {
        // null input buffer
        ASSERT_FALSE(m.getKeyMaterial(*ksId, nullptr, 0));

        uint8_t buf[64];

        // wrong size for input buffer
        ASSERT_FALSE(m.getKeyMaterial(*ksId, &buf[0], 0));

        auto res = m.getKeyMaterial(*ksId, &buf[0], sizeof(buf));
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // clear the keyslot
    {
        auto res = m.Clear(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // update the keyslot
    {
        svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType
            contentProps;
        contentProps.mObjectUid = ara::crypto::CryptoObjectUid{
            ara::crypto::Uuid{1, 2},
            42,
        };
        contentProps.mAlgId = KeyAlgId::kAes128;
        contentProps.mObjectSize = 16;
        contentProps.mContentAllowedUsage = kAllowDataEncryption;
        contentProps.mObjectType = CryptoObjectType::kSymmetricKey;

        const std::vector<uint8_t> key(16, 42);

        auto res = m.update(*ksId, contentProps, key.data(), key.size(), 1);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // is keyslot empty
    {
        auto res = m.isKeySlotEmpty(*ksId);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_FALSE(*res);
    }

    // clear the keyslot fails because of ksp insert
    {
        auto& ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance()
                        .Get(ipc::crypto_providers::WOLFCRYPT_PROVIDER)
                        ->get();

        auto kspMock = static_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)));

        ASSERT_FALSE(m.Clear(*ksId));

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, GetKeyslotIdFails)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    EXPECT_CALL(mWolfssl, wc_Sha256Hash).WillOnce(Return(-1));

    core::InstanceSpecifier ispec{"dummy"};
    ASSERT_FALSE(m.getKeySlotId(ispec, 0));
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, H1ParseFails)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    EXPECT_CALL(fs, ReadFile).WillOnce(Return(false));

    ASSERT_FALSE(m.parse());
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, H2ParseFails)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    // key insert fails
    {
        EXPECT_CALL(fs, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                    if (file.find("header1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    return true;
                }));

        auto& ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance()
                        .Get(ipc::crypto_providers::WOLFCRYPT_PROVIDER)
                        ->get();

        auto kspMock = static_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)));
        ASSERT_FALSE(m.parse());

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }

    // h2 file read fails
    {
        EXPECT_CALL(fs, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                    if (file.find("header1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    if (file.find("header2") != std::string::npos)
                        return false;
                    return true;
                }));

        ASSERT_FALSE(m.parse());
    }

    // h2 decrypt fails
    {
        EXPECT_CALL(fs, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                    if (file.find("header1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                    }
                    return true;
                }));

        EXPECT_CALL(cipher, Decrypt)
            .WillOnce(Return(
                core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kRuntimeFault)));

        ASSERT_FALSE(m.parse());
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, KsParseFails)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    const auto h1Flatbuffer = CreateH1Flatbuffer();

    const std::vector<std::vector<uint8_t>> ksHashes{
        std::vector<uint8_t>(32, 0),
    };

    EXPECT_CALL(fs, ReadFile)
        .WillRepeatedly(
            Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                if (file.find("header1") != std::string::npos)
                    buf = h1Flatbuffer;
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
                                       svc::crypto::keystore::IKeyStorageProvider& ksp,
                                       svc::crypto::keystore::ResourceId key)
                           -> core::Result<std::vector<std::uint8_t>> { return h2Flatbuffer; }));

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
                                       svc::crypto::keystore::IKeyStorageProvider& ksp,
                                       svc::crypto::keystore::ResourceId key)
                           -> core::Result<std::vector<std::uint8_t>> { return h2Flatbuffer; }));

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
                                   svc::crypto::keystore::IKeyStorageProvider& ksp,
                                   svc::crypto::keystore::ResourceId key)
                       -> core::Result<std::vector<std::uint8_t>> { return h2Flatbuffer; }));

    // insert key fails
    {
        auto& ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance()
                        .Get(ipc::crypto_providers::WOLFCRYPT_PROVIDER)
                        ->get();

        auto kspMock = static_cast<NiceMock<MockKeyStorageProvider>*>(&ksp);

        // core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault)

        int insertCallCount = 0;
        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(
                Invoke([&insertCallCount](const svc::crypto::keystore::IKeyStorageProvider::
                                              CryptoMaterialContentPropertiesType& contentProps,
                                          const std::uint8_t* keyData,
                                          size_t keyDataSize) -> core::Result<ResourceId> {
                    insertCallCount++;
                    if (insertCallCount == 1)
                    {
                        return core::Result<ResourceId>::FromValue();
                    }
                    return core::Result<ResourceId>::FromError(CryptoErrc::kRuntimeFault);
                }));

        ASSERT_FALSE(m.parse());

        EXPECT_CALL(*kspMock, InsertCryptoObject)
            .WillRepeatedly(Return(core::Result<ResourceId>::FromValue()));
    }

    // ks file read fails
    {
        EXPECT_CALL(fs, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                    if (file.find("header1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                        return true;
                    }
                    if (file.find("header2") != std::string::npos)
                    {
                        return true;
                    }
                    return false;
                }));

        ASSERT_FALSE(m.parse());
    }

    // ks decrypt fails
    {
        EXPECT_CALL(fs, ReadFile)
            .WillRepeatedly(
                Invoke([&h1Flatbuffer](const std::string& file, std::vector<uint8_t>& buf) -> bool {
                    if (file.find("header1") != std::string::npos)
                    {
                        buf = h1Flatbuffer;
                    }
                    return true;
                }));

        int decryptCallCount = 0;
        EXPECT_CALL(cipher, Decrypt)
            .WillRepeatedly(Invoke(
                [&decryptCallCount, &h2Flatbuffer](core::Span<const uint8_t> buf,
                                                   core::Span<const uint8_t> nonce,
                                                   ipc::crypto_providers::CryptoProviderId cp,
                                                   svc::crypto::keystore::IKeyStorageProvider& ksp,
                                                   svc::crypto::keystore::ResourceId key)
                    -> core::Result<std::vector<std::uint8_t>> {
                    decryptCallCount++;
                    if (decryptCallCount == 1)
                    {
                        return h2Flatbuffer;
                    }
                    return core::Result<std::vector<std::uint8_t>>::FromError(
                        CryptoErrc::kRuntimeFault);
                }));

        ASSERT_FALSE(m.parse());
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, CallGettersWithInvalidId)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;
    config::seccfg::KeyStoreManager m{cipher, fs};

    const svc::crypto::keystore::KeySlotIdType id = 42;

    // get all keyslot IDs for unexpected provider
    {
        auto keyslotIds = m.getAllKeySlotIds(ipc::crypto_providers::PROVIDER_NOT_DEFINED);
        ASSERT_TRUE(keyslotIds) << keyslotIds.Error().Message();
        ASSERT_EQ(keyslotIds->size(), 0);
    }

    ASSERT_FALSE(m.getContentProps(id));
    ASSERT_FALSE(m.getPrototypeProps(id));
    ASSERT_FALSE(m.getAssociatedProviderHandle(id));
    ASSERT_FALSE(m.getKeyMaterial(id, nullptr, 0));
    ASSERT_FALSE(m.getUpdateCounter(id));
    ASSERT_FALSE(m.Clear(id));
    ASSERT_FALSE(m.isKeySlotEmpty(id));
    {
        svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType
            contentProps;
        ASSERT_FALSE(m.update(id, contentProps, nullptr, 0, 0));
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, RootPath)
{
    NiceMock<MockFsUtil> fs;
    NiceMock<MockCipher> cipher;

    // without trailing /
    {
        config::seccfg::KeyStoreManager m{cipher, fs, "/foo/bar"};
    }

    // with trailing /
    {
        config::seccfg::KeyStoreManager m{cipher, fs, "/foo/bar/"};
    }
}

TEST_F(DaemonConfigSeccfgKeyStoreManager, TypeUtil)
{
    // ConvertCryptoProvider
    {
        std::vector<ipc::crypto_providers::CryptoProviderId> input{
            ipc::crypto_providers::PROVIDER_NOT_DEFINED,
            ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        };
        for (auto v: input)
        {
            config::seccfg::ConvertCryptoProvider(static_cast<uint16_t>(v));
        }
    }

    // ConvertObjectType
    {
        std::vector<config::seccfg::CryptoObjectType> input{
            config::seccfg::CryptoObjectType::kUndefined,
            config::seccfg::CryptoObjectType::kSymmetricKey,
            config::seccfg::CryptoObjectType::kPrivateKey,
            config::seccfg::CryptoObjectType::kPublicKey,
            config::seccfg::CryptoObjectType::kSignature,
            config::seccfg::CryptoObjectType::kSecretSeed,
        };
        std::vector<ara::crypto::CryptoObjectType> expected{
            ara::crypto::CryptoObjectType::kUndefined,
            ara::crypto::CryptoObjectType::kSymmetricKey,
            ara::crypto::CryptoObjectType::kPrivateKey,
            ara::crypto::CryptoObjectType::kPublicKey,
            ara::crypto::CryptoObjectType::kSignature,
            ara::crypto::CryptoObjectType::kSecretSeed,
        };
        for (auto v: input)
        {
            config::seccfg::ConvertObjectType(v);
        }
        for (auto v: expected)
        {
            config::seccfg::ConvertObjectType(v);
        }
    }

    // ConvertKeySlotType
    {
        std::vector<config::seccfg::KeySlotType> input{
            config::seccfg::KeySlotType::kUnknown,
            config::seccfg::KeySlotType::kMachine,
            config::seccfg::KeySlotType::kApplication,
        };
        std::vector<ara::crypto::KeySlotType> expected{
            ara::crypto::KeySlotType::kMachine,
            ara::crypto::KeySlotType::kApplication,
        };
        for (auto v: input)
        {
            config::seccfg::ConvertKeySlotType(v);
        }
        for (auto v: expected)
        {
            config::seccfg::ConvertKeySlotType(v);
        }
        config::seccfg::ConvertKeySlotType(static_cast<ara::crypto::KeySlotType>(0));
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
