#include "KeyStoreManager.hpp"

#include "AlgId.hpp"
#include "SafeMemFunctions.hpp"
#include "config/seccfg/TypeUtil.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/Entrypoint.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "wolfssl/wolfcrypt/hash.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{

namespace
{

const char* kRootDir = "keystore/";

// should be taken from H1, use wolfssl for now
const auto kH1CP = ipc::crypto_providers::WOLFCRYPT_PROVIDER;

// ignore H1 key and use hardcoded key for now
constexpr std::array<uint8_t, 16> kH1Key{{
    0x00U,
    0x01U,
    0x02U,
    0x03U,
    0x04U,
    0x05U,
    0x06U,
    0x07U,
    0x08U,
    0x09U,
    0x0aU,
    0x0bU,
    0x0cU,
    0x0dU,
    0x0eU,
    0x0fU,
}};
constexpr std::array<uint8_t, 12> kH1Nonce{{
    0xb6U,
    0x52U,
    0x63U,
    0x3aU,
    0x1dU,
    0x60U,
    0x22U,
    0x8cU,
    0xe5U,
    0x7aU,
    0x66U,
    0x70U,
}};

core::Result<svc::crypto::keystore::ResourceId>
InsertTempKey(svc::crypto::keystore::IKeyStorageProvider& ksp, core::Span<const uint8_t> key);

std::string CreateKeyslotHash(const core::InstanceSpecifier& iSpec, uid_t peerUid);

} // namespace

KeyStoreManager::KeyStoreManager(const Cipher& cipher,
                                 const FsUtil& fs,
                                 const std::string& rootPath):
    IKeyManagerConfig(),
    mRootPath{rootPath},
    mCipher{cipher},
    mFs{fs},
    mCPConfigParser{fs}
{
    if (!mRootPath.empty() && (mRootPath.back() != '/'))
    {
        mRootPath.push_back('/');
    }
}

core::Result<void> KeyStoreManager::parse()
{
    // parse crypto provider config
    {
        auto res = mCPConfigParser.Parse(mRootPath);
        if (!res)
        {
            return core::Result<void>::FromError(res.Error());
        }
        mCPMapping = res.Value();
    }

    // load header1
    auto h1 = loadHeader1(mRootPath + std::string(kRootDir) + "header1", kH1CP);
    if (!h1)
    {
        CLOG_ERROR("LoadHeader1 failed: %s", h1.Error().Message().data());
        return core::Result<void>::FromError(h1.Error());
    }

    // load header2
    seccfg::Header2T h2;
    {
        // TODO: use this instead of hardcoded cp
        // const auto h1CP = ConvertCryptoProvider(h1.crypto_provider);
        // if (h1CP == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
        // {
        //     CLOG_ERROR("header1 crypto provider is not valid");
        //     return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
        // }

        auto res = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(kH1CP);
        if (!res)
        {
            CLOG_ERROR("ksp get failed: %s", res.Error().Message().data());
            return core::Result<void>::FromError(res.Error());
        }
        auto& ksp = res.Value().get();

        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
        auto h1Key = InsertTempKey(ksp, kH1Key);
        if (!h1Key)
        {
            CLOG_ERROR("InsertTempKey failed: %s", h1Key.Error().Message().data());
            return core::Result<void>::FromError(h1Key.Error());
        }
        svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h1Key};

        // RULECHECKER_comment(1, 5, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
        auto h2Res = loadHeader2(mRootPath + std::string(kRootDir) + "header2",
                                 kH1CP,
                                 ksp,
                                 *h1Key,
                                 kH1Nonce);
        if (!h2Res)
        {
            CLOG_ERROR("LoadHeader2 failed: %s", h2Res.Error().Message().data());
            return core::Result<void>::FromError(h2Res.Error());
        }

        h2 = *std::move(h2Res);
    }

    // load keyslots
    std::vector<seccfg::KeySlotT> keyslots;
    {
        const auto h2CP = ConvertCryptoProvider(h2.crypto_provider);

        if (h2CP == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
        {
            CLOG_ERROR("header2 crypto provider is not valid");
            return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
        }

        if (h2.key->type != seccfg::KeyType::LOCAL)
        {
            CLOG_ERROR("header2 key is not local, other key types are not supported(e.g. HSM)");
            return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
        }

        auto res = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(h2CP);
        if (!res)
        {
            CLOG_ERROR("ksp get failed: %s", res.Error().Message().data());
            return core::Result<void>::FromError(res.Error());
        }
        auto& ksp = res.Value().get();

        const auto& key = h2.key->local;

        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
        auto h2Key = InsertTempKey(ksp, key);
        if (!h2Key)
        {
            CLOG_ERROR("InsertTempKey failed: %s", h2Key.Error().Message().data());
            return core::Result<void>::FromError(h2Key.Error());
        }
        svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h2Key};

        const auto& ksIndex = h2.keyslot_index;

        keyslots.reserve(ksIndex.size());

        for (const auto& e: ksIndex)
        {
            const auto filepath = mRootPath + std::string(kRootDir) + e->id;
            // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
            auto ks = loadKeySlot(filepath, h2CP, ksp, *h2Key, h2.nonce);
            if (!ks)
            {
                CLOG_ERROR("failed to load key slot %s: %s",
                           e->id.c_str(),
                           ks.Error().Message().data());
                return core::Result<void>::FromError(ks.Error());
            }
            auto v = std::move(ks).Value();
            keyslots.emplace_back(std::move(v));
        }
    }

    mH1 = *h1;
    mH2 = std::move(h2);
    mKeyslots = std::move(keyslots);

    return {};
}

core::Result<svc::crypto::keystore::KeySlotIdType>
KeyStoreManager::getKeySlotId(const core::InstanceSpecifier& iSpec, uid_t peerUid) const
{
    // IAM check
    {
        const auto calculatedHash = CreateKeyslotHash(iSpec, peerUid);
        auto it = std::find_if(
            mH2.keyslot_index.begin(),
            mH2.keyslot_index.end(),
            [calculatedHash](const auto& e) -> bool { return e->id == calculatedHash; });
        if (it == mH2.keyslot_index.end())
        {
            CLOG_ERROR("no keyslot found for: iSpec=%s, uid=%u, hash=%s",
                       iSpec.ToString().data(),
                       peerUid,
                       calculatedHash.c_str());
            return core::Result<svc::crypto::keystore::KeySlotIdType>::FromError(
                CryptoErrc::kUnreservedResource);
        }
    }

    auto it = std::find_if(mKeyslots.begin(), mKeyslots.end(), [iSpec](const auto& ks) -> bool {
        return core::StringView(ks.instance_specifier) == iSpec.ToString();
    });
    if (it == mKeyslots.end())
    {
        CLOG_ERROR("no keyslot found with ispec %s", iSpec.ToString().data());
        return core::Result<svc::crypto::keystore::KeySlotIdType>::FromError(
            CryptoErrc::kUnreservedResource);
    }

    return static_cast<svc::crypto::keystore::KeySlotIdType>(it - mKeyslots.begin());
}

core::Result<const svc::crypto::config::IKeyManagerConfig::KeySlotIdVecType>
KeyStoreManager::getAllKeySlotIds(ipc::crypto_providers::CryptoProviderId cryptoProvider)
{
    KeySlotIdVecType ids;
    for (size_t i = 0U; i < mKeyslots.size(); ++i)
    {
        auto ksCp = ConvertCryptoProvider(mKeyslots[i].ks_header->crypto_provider);
        if (ksCp != cryptoProvider)
        {
            continue;
        }
        ids.push_back(static_cast<svc::crypto::keystore::KeySlotIdType>(i));
    }
    return ids;
}

core::Result<void> KeyStoreManager::update(
    svc::crypto::keystore::KeySlotIdType keyslotId,
    const svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
        contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    // update values
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need to cast to size_t from an integer, see PWI #39591 #43427", false);
    auto& ks = mKeyslots[keyslotId];
    ConvertContentProps(*ks.content_props.get(), contentProps);
    ks.payload->local.assign(keyMaterial, keyMaterial + keyMaterialSize);
    ks.ks_header->update_counter = updateCounter;
    return save(keyslotId);
}

bool KeyStoreManager::idInRange(svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    return keyslotId < mKeyslots.size();
}

core::Result<void> KeyStoreManager::save(svc::crypto::keystore::KeySlotIdType id)
{
    flatbuffers::FlatBufferBuilder fbb;

    // update keyslot file
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    auto& ks = mKeyslots[id];

    // serialize
    fbb.Reset();
    auto ksRoot = seccfg::KeySlot::Pack(fbb, &ks);
    fbb.Finish(ksRoot);

    // encrypt
    auto h2CP = ConvertCryptoProvider(mH2.crypto_provider);
    if (h2CP == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        CLOG_ERROR("header2 crypto provider is invalid");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (mH2.key->type != seccfg::KeyType::LOCAL)
    {
        CLOG_ERROR("header2 key is not local, other key types are not supported(e.g. HSM)");
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }

    auto& key = mH2.key->local;

    auto res = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(h2CP);
    if (!res)
    {
        CLOG_ERROR("ksp get failed: %s", res.Error().Message().data());
        return core::Result<void>::FromError(res.Error());
    }
    auto& ksp = res.Value().get();

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto h2Key = InsertTempKey(ksp, key);
    if (!h2Key)
    {
        CLOG_ERROR("InsertTempKey failed: %s", h2Key.Error().Message().data());
        return core::Result<void>::FromError(h2Key.Error());
    }
    svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h2Key};

    // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto ciphertext =
        mCipher.Encrypt({fbb.GetBufferPointer(), fbb.GetSize()}, mH2.nonce, h2CP, ksp, *h2Key);
    if (!ciphertext)
    {
        CLOG_ERROR("failed to encrypt keyslot");
        return core::Result<void>::FromError(ciphertext.Error());
    }

    // write to file
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    auto& ksId = mH2.keyslot_index[id]->id;
    if (!mFs.WriteFile(mRootPath + kRootDir + ksId, *ciphertext))
    {
        CLOG_ERROR("failed to write keyslot to file");
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    return {};
}

core::Result<ipc::crypto_providers::CryptoProviderId>
KeyStoreManager::getAssociatedProviderHandle(svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
            CryptoErrc::kInvalidArgument);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    return ConvertCryptoProvider(mKeyslots[keyslotId].ks_header->crypto_provider);
}

core::Result<bool>
KeyStoreManager::isKeySlotEmpty(svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<bool>::FromError(CryptoErrc::kInvalidArgument);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    if (!mKeyslots[keyslotId].content_props)
    {
        CLOG_ERROR("keyslot content props = null");
        return core::Result<bool>::FromError(CryptoErrc::kResourceFault);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    const auto& props = *mKeyslots[keyslotId].content_props;
    if (!props.object_uid || !props.object_uid->generator_uid)
    {
        CLOG_ERROR("keyslot object uid or generator uid = null");
        return core::Result<bool>::FromError(CryptoErrc::kResourceFault);
    }
    const auto isObjectUidEmpty = ((props.object_uid->version_stamp == 0UL) &&
                                   ((props.object_uid->generator_uid->qword_ms == 0UL) &&
                                    (props.object_uid->generator_uid->qword_ls == 0UL)));
    const auto isEmpty = isObjectUidEmpty && (props.object_size == 0U) &&
                         (props.object_type == seccfg::CryptoObjectType::kUndefined) &&
                         (props.alg_id == kAlgIdUndefined) && (props.content_allowed_usage == 0U);
    return isEmpty;
}

core::Result<void> KeyStoreManager::Clear(svc::crypto::keystore::KeySlotIdType keyslotId)
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    // set keyslot content props to defaults
    auto contentProps = std::make_unique<seccfg::KeySlotContentPropsT>();
    contentProps->object_uid = std::make_unique<seccfg::CryptoObjectUidT>();
    contentProps->object_uid->generator_uid = std::make_unique<seccfg::UuidT>();
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    mKeyslots[keyslotId].content_props = std::move(contentProps);

    // clear keyslot key material
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    if (mKeyslots[keyslotId].payload->type == seccfg::KeyType::LOCAL)
    {
        // RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
        static_cast<void>(std::memset(mKeyslots[keyslotId].payload->local.data(),
                                      0,
                                      mKeyslots[keyslotId].payload->local.size()));
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    mKeyslots[keyslotId].payload = std::make_unique<seccfg::KeyT>();

    return save(keyslotId);
}

core::Result<keys::KeySlotPrototypeProps>
KeyStoreManager::getPrototypeProps(svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<keys::KeySlotPrototypeProps>::FromError(CryptoErrc::kInvalidArgument);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    return ConvertPrototypeProps(*mKeyslots[keyslotId].prototype_props);
}

core::Result<svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStoreManager::getContentProps(svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<
            svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kInvalidArgument);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    auto props = ConvertContentProps(*mKeyslots[keyslotId].content_props);
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    props.mIsExportable = mKeyslots[keyslotId].prototype_props->export_allowed;
    props.mIsSession = false; // TODO: should this come from keyslot file?
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    props.mProvider = ConvertCryptoProvider(mKeyslots[keyslotId].ks_header->crypto_provider);
    return props;
}

core::Result<void> KeyStoreManager::getKeyMaterial(svc::crypto::keystore::KeySlotIdType keyslotId,
                                                   std::uint8_t* buffer,
                                                   std::size_t bufSize) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (buffer == nullptr)
    {
        CLOG_ERROR("buffer is null");
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    if (mKeyslots[keyslotId].payload->type == seccfg::KeyType::HSM)
    {
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
        const auto key = mKeyslots[keyslotId].payload->hsm;
        if (sizeof(key) > bufSize)
        {
            CLOG_ERROR("output buffer smaller than key: key=%zu, buf=%zu", sizeof(key), bufSize);
            return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
        }
        static_cast<void>(std::memcpy(buffer, &key, sizeof(key)));
        return {};
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    if (mKeyslots[keyslotId].payload->type == seccfg::KeyType::LOCAL)
    {
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
        const auto& key = mKeyslots[keyslotId].payload->local;
        const core::Span<uint8_t> buf{buffer, bufSize};
        auto copyRes = util::safemem::Copy(buf, key, key.size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy");
            return core::Result<void>::FromError(copyRes.Error());
        }
        return {};
    }
    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

core::Result<const std::uint32_t>
KeyStoreManager::getUpdateCounter(const svc::crypto::keystore::KeySlotIdType keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        CLOG_ERROR("keyslot id %u is out of range", keyslotId);
        return core::Result<const std::uint32_t>::FromError(CryptoErrc::kInvalidArgument);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    return mKeyslots[keyslotId].ks_header->update_counter;
}

core::Result<svc::crypto::config::CryptoProviderConfigMapping>
KeyStoreManager::GetCryptoProviderConfigMapping() const
{
    return mCPMapping;
}

core::Result<Header1T>
KeyStoreManager::loadHeader1(const std::string& file,
                             ipc::crypto_providers::CryptoProviderId cp) const noexcept
{
    std::vector<std::uint8_t> buf;
    if (!mFs.ReadFile(file, buf))
    {
        CLOG_ERROR("read file failed");
        return core::Result<Header1T>::FromError(CryptoErrc::kResourceFault);
    }
    Header1T h1;
    flatbuffers::GetRoot<Header1>(buf.data())->UnPackTo(&h1);
    return h1;
}

core::Result<Header2T>
KeyStoreManager::loadHeader2(const std::string& file,
                             ipc::crypto_providers::CryptoProviderId cp,
                             svc::crypto::keystore::IKeyStorageProvider& ksp,
                             svc::crypto::keystore::ResourceId h1Key,
                             core::Span<const uint8_t> h1Nonce) const noexcept
{
    std::vector<std::uint8_t> buf;
    if (!mFs.ReadFile(file, buf))
    {
        CLOG_ERROR("read file failed");
        return core::Result<Header2T>::FromError(CryptoErrc::kResourceFault);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto plaintext = mCipher.Decrypt(buf, h1Nonce, cp, ksp, h1Key);
    if (!plaintext)
    {
        CLOG_ERROR("Decrypt failed");
        return core::Result<Header2T>::FromError(plaintext.Error());
    }
    Header2T h2;
    flatbuffers::GetRoot<Header2>(plaintext->data())->UnPackTo(&h2);
    return h2;
}

core::Result<KeySlotT>
KeyStoreManager::loadKeySlot(const std::string& file,
                             ipc::crypto_providers::CryptoProviderId h2CP,
                             svc::crypto::keystore::IKeyStorageProvider& ksp,
                             svc::crypto::keystore::ResourceId h2Key,
                             core::Span<const uint8_t> h2Nonce) const noexcept
{
    std::vector<std::uint8_t> buf;
    if (!mFs.ReadFile(file, buf))
    {
        CLOG_ERROR("read file failed");
        return core::Result<KeySlotT>::FromError(CryptoErrc::kResourceFault);
    }

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto plaintext = mCipher.Decrypt(buf, h2Nonce, h2CP, ksp, h2Key);
    if (!plaintext)
    {
        CLOG_ERROR("Decrypt failed");
        return core::Result<KeySlotT>::FromError(plaintext.Error());
    }
    KeySlotT ks;
    flatbuffers::GetRoot<KeySlot>(plaintext->data())->UnPackTo(&ks);
    return ks;
}

namespace
{

core::Result<svc::crypto::keystore::ResourceId>
InsertTempKey(svc::crypto::keystore::IKeyStorageProvider& ksp, core::Span<const uint8_t> key)
{
    svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    // contentProps.mObjectUid = ?;
    contentProps.mAlgId = CtxAlgId::GCM_AES_128;
    contentProps.mObjectSize = key.size();
    contentProps.mContentAllowedUsage = kAllowDataDecryption | kAllowDataEncryption;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    return ksp.InsertCryptoObject(contentProps, key.data(), key.size());
}

std::string CreateKeyslotHash(const core::InstanceSpecifier& iSpec, uid_t peerUid)
{
    const auto peerUidStr = std::to_string(peerUid);
    const auto iSpecStr = std::string(iSpec.ToString().data(), iSpec.ToString().size());

    const auto data = peerUidStr + iSpecStr;

    std::array<uint8_t, 32> hash{};

    // reinterpret_cast added in order to avoid the c_style_cast and the extended SCA warnings
    // regarding the usage of it. the below cast will not have a negative impact. We are casting two
    // similar data types (from char* to uint8_t*).
    auto rc = wc_Sha256Hash(reinterpret_cast<const byte*>(data.data()),
                            static_cast<word32>(data.size()),
                            hash.data());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_Sha256Hash", rc);
        return "";
    }

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    return api::utils::bytes::toHex(hash);
}

} // namespace

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
