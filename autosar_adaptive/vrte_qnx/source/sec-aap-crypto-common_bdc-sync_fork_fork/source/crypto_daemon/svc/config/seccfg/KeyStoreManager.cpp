/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "KeyStoreManager.hpp"

#include "AlgId.hpp"
#include "SafeMemFunctions.hpp"
#include "config/seccfg/TypeUtil.hpp"
#include "config/seccfg/fs/Path.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/Entrypoint.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"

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

// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kRootDirReadOnly{"keystore/ro/"};
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kRootDirReadWrite{"keystore/rw/"};
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kHeader1Filename{"h1"};
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kHeader2Filename{"h2"};

core::Result<svc::crypto::ksp::ResourceId> InsertTempKey(svc::crypto::ksp::IKeyStorageProvider& ksp,
                                                         core::Span<const uint8_t> key);

} // namespace

KeyStoreManager::KeyStoreManager(const Cipher& cipher,
                                 fs::Dir& roDir,
                                 fs::Dir& rwDir,
                                 fs::Dir& cpDir,
                                 core::StringView rootPath):
    IKeyManagerConfig(),
    IPersistantKeyManager(),
    mCipher{cipher},
    mRoDir{roDir},
    mRwDir{rwDir},
    mProviderConfigParser{cpDir, rootPath}
{
    mRoDirPath = fs::path::Join(rootPath, kRootDirReadOnly);
    mRwDirPath = fs::path::Join(rootPath, kRootDirReadWrite);
}

core::Result<void>
KeyStoreManager::UpdateKeySlot(ksp::KeySlotId keyslotId,
                               ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                               ksp::CryptoObjectHandleType& keyHandle,
                               bool isExportable,
                               std::uint32_t updateCounter)
{
    return ImportKey(keyslotId, runtimeKeyContainer, keyHandle, isExportable, updateCounter);
}

core::Result<void> KeyStoreManager::GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                                      std::uint8_t* buffer,
                                                      std::size_t bufferSize) const
{
    return getKeyMaterial(keyslotId, buffer, bufferSize);
}

core::Result<void>
KeyStoreManager::CopyToKeySlot(ksp::KeySlotId keyslotId,
                               ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                               ksp::CryptoObjectHandleType& copyHandle,
                               bool isExportable,
                               std::uint32_t updateCounter)
{
    return ImportKey(keyslotId, runtimeKeyContainer, copyHandle, isExportable, updateCounter);
}

core::Result<void> KeyStoreManager::ImportKey(ksp::KeySlotId keyslotId,
                                              ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                                              ksp::CryptoObjectHandleType& importHandle,
                                              bool isExportable,
                                              std::uint32_t updateCounter)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto cryptoObj = runtimeKeyContainer->GetCryptoObject(importHandle);
    if (!cryptoObj)
    {
        return core::Result<void>::FromError(cryptoObj.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto contentProps = cryptoObj->Props;
    contentProps.mIsExportable = isExportable;

    return update(keyslotId,
                  contentProps,
                  cryptoObj->Data.data(),
                  cryptoObj->Data.size(),
                  updateCounter);
}

core::Result<void>
KeyStoreManager::GetPlainTextKey(ksp::KeySlotId keyslotId,
                                 ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const
{
    return ExportKey(keyslotId, plainTextObject);
}

core::Result<void>
KeyStoreManager::ExportKey(ksp::KeySlotId keyslotId,
                           ksp::IKeyStorageProvider::CryptoObject& exportObject) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto contentProps = GetContentProps(keyslotId);
    if (!contentProps)
    {
        return core::Result<void>::FromError(contentProps.Error());
    }

    exportObject.Props = contentProps.Value();
    exportObject.Data.resize(exportObject.Props.mObjectSize);

    return getKeyMaterial(keyslotId, exportObject.Data.data(), exportObject.Props.mObjectSize);
}

core::Result<void> KeyStoreManager::parse()
{
    // parse crypto provider config
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto res = mProviderConfigParser.Parse();
        if (res)
        {
            // ispec->name mapping
            mProviderIspecToNameMapping = res.Value();

            // IDs for dynamic providers start after the last static ID
            ipc::crypto_providers::CryptoProviderId dynamicId{ipc::crypto_providers::PROVIDER_END};
            for (const auto& it: mProviderIspecToNameMapping)
            {
                // try to find a static ID for the given provider SHORT-NAME
                // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
                const auto id = ipc::crypto_providers::ServiceProviderFromString(it.second);
                if (id != ipc::crypto_providers::PROVIDER_NOT_DEFINED)
                {
                    // if found, use it
                    mProviderNameToIdMapping[it.second] = id;
                }
                else
                {
                    // otherwise, use the current dynamic ID and then increment it
                    // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation:FALSE] It is a finit number of CryptoProviderId that is less than limit of uint16_t, so cannot wrap
                ++dynamicId;
                    // clang-format on
                    mProviderNameToIdMapping[it.second] = dynamicId;
                }
            }
        }
    }

    // add default CryptoProvider mapping
    mProviderIspecToNameMapping.emplace("default", "DEFAULT");
    mProviderNameToIdMapping.emplace("DEFAULT", ipc::crypto_providers::DEFAULT_PROVIDER);

    if (!mRoDir.Open(mRoDirPath.c_str()))
    {
        LOG_ERROR << "failed to open RO dir => start without keystore config";
        return {};
    }
    if (!mRwDir.Open(mRwDirPath.c_str()))
    {
        LOG_ERROR << "failed to open RW dir => start without keystore config";
        return {};
    }

    // load header1
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto h1 = LoadHeader1();
    if (!h1)
    {
        LOG_ERROR << "LoadHeader1 failed:" << h1.Error().Message();
        return {};
    }

    // load header2
    seccfg::Header2T h2{};
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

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

        // clang-format off
        // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false)
        // clang-format on
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto h1Key = InsertTempKey(ksp, kH1Key);
        if (!h1Key)
        {
            LOG_ERROR << "InsertTempKey failed for H1:" << h1Key.Error().Message();
            return core::Result<void>::FromError(h1Key.Error());
        }
        svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h1Key};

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

        // clang-format off
        // RULECHECKER_comment(3, 5, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false)
        // clang-format on
        const std::uint16_t kH1CP{ipc::crypto_providers::DEFAULT_PROVIDER};

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto h2Res = LoadHeader2(kH1CP, ksp, *h1Key, kH1Nonce);
        if (!h2Res)
        {
            LOG_ERROR << "LoadHeader2 failed:" << h2Res.Error().Message();
            return {};
        }

        h2 = *std::move(h2Res);
    }

    // load keyslots
    std::vector<seccfg::KeySlotReadOnlyDataT> keyslotsRO{};
    std::vector<seccfg::KeySlotReadWriteDataT> keyslotsRW{};
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto h2CP = ipc::crypto_providers::ServiceProviderFromString(h2.crypto_provider);

        if (h2CP == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
        {
            LOG_ERROR << "header2 crypto provider is not valid";
            return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
        }

        if (h2.key->type != seccfg::KeyType::LOCAL)
        {
            LOG_ERROR << "header2 key is not local, other key types are not supported(e.g. HSM)";
            return core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
        }

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

        const auto& key{h2.key->local};

        // clang-format off
        // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false)
        // clang-format on
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto h2Key = InsertTempKey(ksp, key);
        if (!h2Key)
        {
            LOG_ERROR << "InsertTempKey failed:" << h2Key.Error().Message();
            return core::Result<void>::FromError(h2Key.Error());
        }
        svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h2Key};

        for (const auto& ksId: h2.keyslots)
        {
            // RO
            {
                auto ks = LoadReadOnlyKeySlot(ksId, h2CP, ksp, *h2Key, h2.nonce);
                if (!ks)
                {
                    LOG_ERROR << "failed to load key slot" << ksId << ks.Error().Message();
                    continue;
                }

                auto v = std::move(ks).Value();

                keyslotsRO.emplace_back(std::move(v));
            }

            // RW
            {
                auto ks = LoadReadWriteKeySlot(ksId, h2CP, ksp, *h2Key, h2.nonce);
                if (!ks)
                {
                    LOG_ERROR << "failed to load key slot" << ksId << ks.Error().Message();

                    // remove RO data
                    keyslotsRO.pop_back();

                    continue;
                }

                auto v = std::move(ks).Value();

                keyslotsRW.emplace_back(std::move(v));
            }
        }
    }

    mH1 = *h1;
    mH2 = std::move(h2);
    mKeyslotsRO = std::move(keyslotsRO);
    mKeyslotsRW = std::move(keyslotsRW);

    return {};
}

core::Result<svc::crypto::ksp::KeySlotId>
KeyStoreManager::getKeySlotId(const core::InstanceSpecifier& instanceSpec, uid_t uid) const
{
    // IAM check
    const auto it = std::find_if(mKeyslotsRO.cbegin(),
                                 mKeyslotsRO.cend(),
                                 [&instanceSpec, &uid](const auto& ks) -> bool {
                                     for (const auto& mapping: ks.mappings)
                                     {
                                         if (mapping->uid == static_cast<uint32_t>(uid) &&
                                             mapping->instance_specifier == instanceSpec)
                                         {
                                             return true;
                                         }
                                     }
                                     return false;
                                 });
    if (it == mKeyslotsRO.cend())
    {
        LOG_ERROR << "no keyslot found with"
                  << "uid" << uid << "ispec" << instanceSpec.ToString();
        return core::Result<svc::crypto::ksp::KeySlotId>::FromError(
            CryptoErrc::kUnreservedResource);
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] 'it' will return in range (mKeyslots.begin(), mKeyslots.end()), then will stop, so cannot lead to data loss.
    return static_cast<svc::crypto::ksp::KeySlotId>(it - mKeyslotsRO.cbegin());
    // clang-format on
}

core::Result<const svc::crypto::config::IKeyManagerConfig::KeySlotIdVecType>
KeyStoreManager::getAllKeySlotIds(ipc::crypto_providers::CryptoProviderId cryptoProvider)
{
    KeySlotIdVecType ids{};
    for (size_t i{0U}; i < mKeyslotsRO.size(); ++i)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto ksCp =
            ipc::crypto_providers::ServiceProviderFromString(mKeyslotsRO[i].crypto_provider);
        if (ksCp != cryptoProvider)
        {
            continue;
        }

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] The number of keyslots is less than uint32_t limit, so cannot lead to data loss.
        ids.push_back(static_cast<svc::crypto::ksp::KeySlotId>(i));
        // clang-format on
    }
    return ids;
}

core::Result<void> KeyStoreManager::update(
    svc::crypto::ksp::KeySlotId id,
    const svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
    const std::uint8_t* keyMaterial,
    std::size_t keyMaterialSize,
    std::uint32_t updateCounter)
{
    if (!idInRange(id))
    {
        LOG_ERROR << "keyslot id" << id << "is out of range";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: access container position no need to cast to size_t from an integer, see PWI #39591 #43427", false)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& ks = mKeyslotsRW[id];

    // update values
    ConvertContentProps(*ks.content_props.get(), contentProps);

    // clang-format off
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic - PWI #62176
    ks.payload->local.assign(keyMaterial, keyMaterial + keyMaterialSize);
    // clang-format on
    ks.update_counter = updateCounter;

    return save(id);
}

bool KeyStoreManager::idInRange(svc::crypto::ksp::KeySlotId keyslotId) const
{
    return keyslotId < mKeyslotsRO.size();
}

core::Result<void> KeyStoreManager::save(svc::crypto::ksp::KeySlotId id)
{
    flatbuffers::FlatBufferBuilder fbb{};

    // update keyslot file

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& ks = mKeyslotsRW[id];

    // serialize
    fbb.Reset();
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ksRoot = seccfg::KeySlotReadWriteData::Pack(fbb, &ks);
    fbb.Finish(ksRoot);

    // encrypt
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto h2CP = ipc::crypto_providers::ServiceProviderFromString(mH2.crypto_provider);
    if (h2CP == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        LOG_ERROR << "header2 crypto provider is invalid";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    if (mH2.key->type != seccfg::KeyType::LOCAL)
    {
        LOG_ERROR << "header2 key is not local, other key types are not supported(e.g. HSM)";
        return core::Result<void>::FromError(CryptoErrc::kUnsupported);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& key = mH2.key->local;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto h2Key = InsertTempKey(ksp, key);
    if (!h2Key)
    {
        LOG_ERROR << "InsertTempKey failed:" << h2Key.Error().Message();
        return core::Result<void>::FromError(h2Key.Error());
    }
    svc::crypto::util::ksp::CryptoObjectCleanup h1KeyCleaner{ksp, *h2Key};

    // clang-format off
    // RULECHECKER_comment(3, 2, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ciphertext =
        mCipher.Encrypt({fbb.GetBufferPointer(), fbb.GetSize()}, mH2.nonce, h2CP, ksp, *h2Key);
    if (!ciphertext)
    {
        LOG_ERROR << "failed to encrypt keyslot";
        return core::Result<void>::FromError(ciphertext.Error());
    }

    const auto& ksFilename = mH2.keyslots[id];

    // write to file
    if (!mRwDir.WriteFile(ksFilename, *ciphertext))
    {
        LOG_ERROR << "failed to write keyslot to file";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    return {};
}

core::Result<ipc::crypto_providers::CryptoProviderId>
KeyStoreManager::getAssociatedProviderHandle(svc::crypto::ksp::KeySlotId keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        LOG_ERROR << "keyslot id" << keyslotId << "is out of range";
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
            CryptoErrc::kInvalidArgument);
    }
    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    return ipc::crypto_providers::ServiceProviderFromString(mKeyslotsRO[keyslotId].crypto_provider);
}

core::Result<bool> KeyStoreManager::IsKeySlotEmpty(svc::crypto::ksp::KeySlotId keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        LOG_ERROR << "keyslot id" << keyslotId << "is out of range";
        return core::Result<bool>::FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto& ks = mKeyslotsRW[keyslotId];

    if (!ks.content_props)
    {
        LOG_ERROR << "keyslot content props = null";
        return core::Result<bool>::FromError(CryptoErrc::kResourceFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto& props = *ks.content_props;
    if (!props.object_uid || !props.object_uid->generator_uid)
    {
        LOG_ERROR << "keyslot object uid or generator uid = null";
        return core::Result<bool>::FromError(CryptoErrc::kResourceFault);
    }

    const bool isObjectUidEmpty{(props.object_uid->version_stamp == 0UL) &&
                                ((props.object_uid->generator_uid->qword_ms == 0UL) &&
                                 (props.object_uid->generator_uid->qword_ls == 0UL))};

    const bool isEmpty{isObjectUidEmpty && (props.object_size == 0U) &&
                       (props.object_type == seccfg::CryptoObjectType::kUndefined) &&
                       (props.alg_id == kAlgIdUndefined) && (props.content_allowed_usage == 0U)};

    return isEmpty;
}

core::Result<void> KeyStoreManager::Clear(svc::crypto::ksp::KeySlotId keyslotId)
{
    if (!idInRange(keyslotId))
    {
        LOG_ERROR << "keyslot id" << keyslotId << "is out of range";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    // set keyslot content props to defaults
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto contentProps = std::make_unique<seccfg::KeySlotContentPropsT>();
    contentProps->object_uid = std::make_unique<seccfg::CryptoObjectUidT>();
    contentProps->object_uid->generator_uid = std::make_unique<seccfg::UuidT>();

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    mKeyslotsRW[keyslotId].content_props = std::move(contentProps);

    // clear keyslot key material

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    if (mKeyslotsRW[keyslotId].payload->type == seccfg::KeyType::LOCAL)
    {
        // clang-format off
        // RULECHECKER_comment(2, 3, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
        // clang-format on
        static_cast<void>(std::memset(mKeyslotsRW[keyslotId].payload->local.data(),
                                      0,
                                      mKeyslotsRW[keyslotId].payload->local.size()));
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    mKeyslotsRW[keyslotId].payload = std::make_unique<seccfg::KeyT>();

    return save(keyslotId);
}

core::Result<keys::KeySlotPrototypeProps>
KeyStoreManager::getPrototypeProps(svc::crypto::ksp::KeySlotId keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        LOG_ERROR << "keyslot id" << keyslotId << "is out of range";
        return core::Result<keys::KeySlotPrototypeProps>::FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    return ConvertPrototypeProps(*mKeyslotsRO[keyslotId].prototype_props);
}

core::Result<svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStoreManager::GetContentProps(svc::crypto::ksp::KeySlotId keyslotId) const
{
    if (!idInRange(keyslotId))
    {
        LOG_ERROR << "keyslot id" << keyslotId << "is out of range";
        return core::Result<
            svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto& ksRW = mKeyslotsRW[keyslotId];
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto props = ConvertContentProps(*ksRW.content_props);

    const auto& ksRO = mKeyslotsRO[keyslotId];

    props.mIsExportable = ksRO.prototype_props->export_allowed;
    props.mIsSession = false; // TODO: should this come from keyslot file?

    props.ContainerProps.TargetProvider =
        ipc::crypto_providers::ServiceProviderFromString(ksRO.crypto_provider);

    // @brief: Default deployment type for seccfg use case
    props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    // @brief: Represents the actual encoding format for the keydata. can take
    //         values RAW, DER, PEM or CUSTOM (which provider specific structure)
    //          Assumed to be RAW for all the keys from seccfg use-case
    props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;

    // @brief: mObjectSize is the size of the object irrespective of the encoding
    //         format. PayloadSize is the actual memory footprint of the object
    props.PayLoadSize = props.mObjectSize;

    return props;
}

core::Result<void> KeyStoreManager::getKeyMaterial(svc::crypto::ksp::KeySlotId id,
                                                   std::uint8_t* buffer,
                                                   std::size_t bufferSize) const
{
    if (!idInRange(id))
    {
        LOG_ERROR << "keyslot id" << id << "is out of range";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (buffer == nullptr)
    {
        LOG_ERROR << "buffer is null";
        return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto& ks = mKeyslotsRW[id];

    if (ks.payload->type == seccfg::KeyType::HSM)
    {
        const uint32_t key{ks.payload->hsm};
        if (sizeof(key) > bufferSize)
        {
            LOG_ERROR << "output buffer smaller than key: key=" << sizeof(key)
                      << ", buf=" << bufferSize;
            return core::Result<void>::FromError(CryptoErrc::kInvalidArgument);
        }
        static_cast<void>(std::memcpy(buffer, &key, sizeof(key)));
        return {};
    }

    if (ks.payload->type == seccfg::KeyType::LOCAL)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto& key = ks.payload->local;
        const core::Span<uint8_t> buf{buffer, bufferSize};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto copyRes = util::safemem::Copy(buf, key, key.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy";
            return core::Result<void>::FromError(copyRes.Error());
        }
        return {};
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

core::Result<const std::uint32_t>
KeyStoreManager::GetUpdateCounter(const svc::crypto::ksp::KeySlotId id) const
{
    if (!idInRange(id))
    {
        LOG_ERROR << "keyslot id" << id << "is out of range";
        return core::Result<const std::uint32_t>::FromError(CryptoErrc::kInvalidArgument);
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: access container position no need cast to size_t from an integer, see PWI #39591 #43427", false);
    // clang-format on
    return mKeyslotsRW[id].update_counter;
}

core::Result<svc::crypto::config::CryptoProviderConfigMapping>
KeyStoreManager::GetCryptoProviderConfigMapping() const
{
    return mProviderIspecToNameMapping;
}

core::Result<svc::crypto::config::CryptoProviderIdMapping>
KeyStoreManager::GetCryptoProviderIdMapping() const
{
    return mProviderNameToIdMapping;
}

core::Result<ipc::crypto_providers::CryptoProviderId>
KeyStoreManager::GetCryptoProviderId(const core::InstanceSpecifier& instanceSpec, uid_t uid) const
{
    static_cast<void>(uid);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto ispecAndName =
        mProviderIspecToNameMapping.find(core::String{instanceSpec.ToString()});
    if (ispecAndName == mProviderIspecToNameMapping.end())
    {
        LOG_ERROR << "cannot find provider with ispec:" << instanceSpec.ToString();
        return core::Result<std::uint16_t>(CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto nameAndId = mProviderNameToIdMapping.find(ispecAndName->second);
    if (nameAndId == mProviderNameToIdMapping.end())
    {
        LOG_ERROR << "cannot find provider with name:" << ispecAndName->second;
        return core::Result<std::uint16_t>(CryptoErrc::kUnreservedResource);
    }
    return nameAndId->second;
}

core::Result<const svc::crypto::ksp::KeyDeploymentProperties>
KeyStoreManager::getKeyDeployment(const svc::crypto::ksp::KeySlotId keyslotId) const
{
    static_cast<void>(keyslotId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto deploymentProps =
        std::make_pair(svc::crypto::ksp::KeyDeploymentType::FILESYSTEM, std::string(""));
    return deploymentProps;
}

core::Result<Header1T> KeyStoreManager::LoadHeader1() const noexcept
{
    std::vector<std::uint8_t> buf{};
    if (!mRoDir.ReadFile(kHeader1Filename, buf))
    {
        LOG_ERROR << "read file failed";
        return core::Result<Header1T>::FromError(CryptoErrc::kResourceFault);
    }
    flatbuffers::Verifier v{buf.data(), buf.size()};
    if (!v.VerifyBuffer<Header1>(nullptr))
    {
        LOG_ERROR << "file is corrupted: flatbuffer fails verification";
        return core::Result<Header1T>::FromError(CryptoErrc::kRuntimeFault);
    }
    Header1T h1{};
    flatbuffers::GetRoot<Header1>(buf.data())->UnPackTo(&h1);
    return h1;
}

core::Result<Header2T>
KeyStoreManager::LoadHeader2(ipc::crypto_providers::CryptoProviderId cp,
                             svc::crypto::ksp::IKeyStorageProvider& ksp,
                             svc::crypto::ksp::ResourceId h1Key,
                             core::Span<const uint8_t> h1Nonce) const noexcept
{
    std::vector<std::uint8_t> buf{};
    if (!mRoDir.ReadFile(kHeader2Filename, buf))
    {
        LOG_ERROR << "read file failed";
        return core::Result<Header2T>::FromError(CryptoErrc::kResourceFault);
    }
    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto plaintext = mCipher.Decrypt(buf, h1Nonce, cp, ksp, h1Key);
    if (!plaintext)
    {
        LOG_ERROR << "Decrypt failed";
        return core::Result<Header2T>::FromError(plaintext.Error());
    }
    flatbuffers::Verifier v{plaintext->data(), plaintext->size()};
    if (!v.VerifyBuffer<Header2>(nullptr))
    {
        LOG_ERROR << "file is corrupted: flatbuffer fails verification";
        return core::Result<Header2T>::FromError(CryptoErrc::kRuntimeFault);
    }
    Header2T h2{};
    flatbuffers::GetRoot<Header2>(plaintext->data())->UnPackTo(&h2);
    return h2;
}

core::Result<KeySlotReadOnlyDataT>
KeyStoreManager::LoadReadOnlyKeySlot(const std::string& file,
                                     ipc::crypto_providers::CryptoProviderId cp,
                                     svc::crypto::ksp::IKeyStorageProvider& ksp,
                                     svc::crypto::ksp::ResourceId h2Key,
                                     core::Span<const uint8_t> h2Nonce) const noexcept
{
    std::vector<std::uint8_t> buf{};
    if (!mRoDir.ReadFile(file, buf))
    {
        LOG_ERROR << "read file failed";
        return core::Result<KeySlotReadOnlyDataT>::FromError(CryptoErrc::kResourceFault);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto plaintext = mCipher.Decrypt(buf, h2Nonce, cp, ksp, h2Key);
    if (!plaintext)
    {
        LOG_ERROR << "Decrypt failed";
        return core::Result<KeySlotReadOnlyDataT>::FromError(plaintext.Error());
    }

    flatbuffers::Verifier v{plaintext->data(), plaintext->size()};
    if (!v.VerifyBuffer<KeySlotReadOnlyData>(nullptr))
    {
        LOG_ERROR << "file is corrupted: flatbuffer fails verification";
        return core::Result<KeySlotReadOnlyDataT>::FromError(CryptoErrc::kRuntimeFault);
    }

    KeySlotReadOnlyDataT ks{};
    flatbuffers::GetRoot<KeySlotReadOnlyData>(plaintext->data())->UnPackTo(&ks);

    return ks;
}

core::Result<KeySlotReadWriteDataT>
KeyStoreManager::LoadReadWriteKeySlot(const std::string& file,
                                      ipc::crypto_providers::CryptoProviderId cp,
                                      svc::crypto::ksp::IKeyStorageProvider& ksp,
                                      svc::crypto::ksp::ResourceId h2Key,
                                      core::Span<const uint8_t> h2Nonce) const noexcept
{
    std::vector<std::uint8_t> buf{};
    if (!mRwDir.ReadFile(file, buf))
    {
        LOG_ERROR << "read file failed";
        return core::Result<KeySlotReadWriteDataT>::FromError(CryptoErrc::kResourceFault);
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto plaintext = mCipher.Decrypt(buf, h2Nonce, cp, ksp, h2Key);
    if (!plaintext)
    {
        LOG_ERROR << "Decrypt failed";
        return core::Result<KeySlotReadWriteDataT>::FromError(plaintext.Error());
    }

    flatbuffers::Verifier v{plaintext->data(), plaintext->size()};
    if (!v.VerifyBuffer<KeySlotReadWriteData>(nullptr))
    {
        LOG_ERROR << "file is corrupted: flatbuffer fails verification";
        return core::Result<KeySlotReadWriteDataT>::FromError(CryptoErrc::kRuntimeFault);
    }

    KeySlotReadWriteDataT ks{};
    flatbuffers::GetRoot<KeySlotReadWriteData>(plaintext->data())->UnPackTo(&ks);

    return ks;
}

namespace
{

core::Result<svc::crypto::ksp::ResourceId> InsertTempKey(svc::crypto::ksp::IKeyStorageProvider& ksp,
                                                         core::Span<const uint8_t> key)
{
    svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    // contentProps.mObjectUid = ?;
    contentProps.mAlgId = CtxAlgId::GCM_AES_128;
    contentProps.mObjectSize = key.size();
    contentProps.mContentAllowedUsage = kAllowDataDecryption | kAllowDataEncryption;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    return ksp.InsertCryptoObject(contentProps, key.data(), key.size());
}

} // namespace

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
