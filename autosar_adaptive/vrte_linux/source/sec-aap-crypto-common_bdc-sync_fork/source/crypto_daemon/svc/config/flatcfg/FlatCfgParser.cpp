#include "FlatCfgParser.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

// FlatCfg header - always needed
#include "AlgId.hpp"
#include "flatcfg/flatcfg.h"
#include <cstdlib>

namespace svc
{
namespace crypto
{
namespace config
{
/// @brief     Demo code that outputs the configuration to console
/// @details   This function outputs the whole configuration to the console.
///            It shall demonstrate, how to access the configuration items
///            with the example config for CRYPTO.
///            All DSL files can be downloaded from
///            https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_git/vrte-adaptive-core?path=/plugins/com.bosch.vrte.adaptive.ecucfg.dsl.generator/dsls
/// @attention This code is only valid for CRYPTO - please do not blindly reuse it

FlatCfgParsingStatus FlatCfgParser::parseCryptoAllData(
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    if (nullptr == buffer)
    {
        CLOG_INFO("Empty configuration , null flatbuffer ");
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    // ~~~~~~~~~~~~
    // Get some generic information (should be available in all configurations)
    // Function Cluster name
    if (nullptr == buffer->functionCluster())
    {
        CLOG_INFO("Function cluster is improper! ");
        return FlatCfgParsingStatus::kEmptyConfig;
    }

    if (std::string("CRYPTO") != std::string(buffer->functionCluster()->c_str()))
    {
        CLOG_INFO("Function cluster is improper! ");
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    CLOG_INFO("Configuration for FC: %s ", buffer->functionCluster()->c_str());
    // Version number
    CLOG_INFO("Version of the config: %d . %d ", buffer->versionMajor(), buffer->versionMinor());

    return parseModuleInstantiation(buffer, keySlotConfiguration);
}

FlatCfgParsingStatus FlatCfgParser::parseModuleInstantiation(
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    if (nullptr == buffer)
    {
        CLOG_INFO("Empty configuration , null flatbuffer ");
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    // Parse Module Instantiation
    if (nullptr == buffer->CryptoModuleInstantiation())
    {
        CLOG_ERROR("CryptoModuleInstantiation has not been configured");
        return FlatCfgParsingStatus::kNoModuleInstantiation;
    }

    if (0U == buffer->CryptoModuleInstantiation()->size())
    {
        CLOG_ERROR("CryptoModuleInstantiation has not been configured");
        return FlatCfgParsingStatus::kNoModuleInstantiation;
    }

    std::uint32_t moduleInstantionCount = 0U;
    for (auto moduleInstantiationElement: *buffer->CryptoModuleInstantiation())
    {
        if (notNull(moduleInstantiationElement))
        {
            CLOG_ERROR(
                " Module instantiation is not proper -  nullptr , skipping to next element ");
            continue;
        }

        if (nullptr == moduleInstantiationElement->ruleContextKey())
        {
            CLOG_ERROR(
                " Module instantiation is not proper - ruleContextKey nullptr , skipping to next "
                "element ");
            continue;
        }
        else
        {
            moduleInstantionCount++;
        }
    }

    if (0U == moduleInstantionCount)
    {
        return FlatCfgParsingStatus::kNoModuleInstantiation;
    }

    return parseProviders(buffer, keySlotConfiguration);
}

FlatCfgParsingStatus FlatCfgParser::parseProviders(
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    // Parse Module Instantiation
    if (nullptr == buffer->CryptoProvider())
    {
        CLOG_ERROR("CryptoModuleInstantiation has not been configured");
        return FlatCfgParsingStatus::kNoProvider;
    }

    if (0U == buffer->CryptoProvider()->size())
    {
        CLOG_ERROR("CryptoModuleInstantiation has not been configured");
        return FlatCfgParsingStatus::kNoProvider;
    }

    return parseKeySlots(buffer, keySlotConfiguration);
}

FlatCfgParsingStatus FlatCfgParser::parseKeySlots(
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    if (nullptr == buffer->CryptoKeySlot())
    {
        CLOG_ERROR("No CryptoKeySlots have not been configured");
        return FlatCfgParsingStatus::kNoKeySlots;
    }
    else
    {
        // Parse Crypto Keyslot
        if (0U == buffer->CryptoKeySlot()->size())
        {
            CLOG_ERROR("No CryptoKeySlots have not been configured");
            return FlatCfgParsingStatus::kNoKeySlots;
        }

        for (auto keyslot: *buffer->CryptoKeySlot())
        {
            if (notNull(keyslot))
            {
                CLOG_ERROR(" Invalid Keyslot -  nullptr Skipping ");
                continue;
            }
            if (nullptr == keyslot->ruleContextKey())
            {
                CLOG_ERROR(" Invalid keyslot rule context -  nullptr Skipping ");
                continue;
            }
            CLOG_INFO("Parsing keyslot: %s", keyslot->ruleContextKey()->c_str());
            if (keyslot->shortName() == nullptr)
            {
                CLOG_ERROR("Skipping empty/incomplete configuration: %s",
                           keyslot->ruleContextKey()->c_str());
                continue;
            }

            //  DeploymentType dep;
            ara::core::InstanceSpecifier empty(
                "empty"); // cannot create empty instance specifier , exception is thrown
            KeySlotConfigurationType keyslotconfig = {
                {empty},
                {
                    ara::crypto::KeySlotType::kApplication,
                    ara::crypto::kAlgIdAny,
                    static_cast<std::size_t>(0), // mSlotCapacity
                    ara::crypto::CryptoObjectType::kPrivateKey,
                    false,                        // mAllocateSpareSlot
                    false,                        // mAllowContentTypeChange
                    static_cast<std::int32_t>(0), // Max update allowed
                    false,                        // mExportAllowed
                    ara::crypto::kAllowPrototypedOnly,
                },
                std::make_pair("", ""),
                ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED, // Associated
                                                                           // provider
            };

            // 1. Key Slot ID
            keystore::KeySlotIdType keyslotnum =
                static_cast<keystore::KeySlotIdType>(keyslot->vrte_keySlotNum());

            if (keySlotConfiguration.end() != keySlotConfiguration.find(keyslotnum))
            {
                CLOG_ERROR(" duplicate keyslot number for : %s",
                           keyslot->ruleContextKey()->c_str());
                continue;
            }

            // 2. Instance specifier

            if (nullptr == keyslot->mappedInstanceSpecifier())
            {
                CLOG_ERROR(" Mapped instance specifier not ok, skipping ");
                continue;
            }

            std::string str(keyslot->mappedInstanceSpecifier()->c_str());
            keyslotconfig.KeySlotInstanceSpecifier = getInstanceSpecifierFromIrefKey(str);
            // 3. Keyslottype
            // Note :: The enum values need to be changed as 0:machine  1: is application
            keyslotconfig.PrototypeProps.mSlotType = static_cast<ara::crypto::KeySlotType>(
                static_cast<std::uint32_t>(keyslot->slotType()) + 1U);

            // 4. algoid
            if (keyslot->cryptoAlgId() == nullptr)
            {
                CLOG_ERROR(" Alg ID is nullptr,hence skipping ");
                continue;
            }

            ara::crypto::CryptoAlgId alg_id =
                static_cast<std::uint64_t>(atoi((keyslot->cryptoAlgId()->c_str())));

            if (true == ara::crypto::IsValidKeyAlgId(alg_id))
            {
                keyslotconfig.PrototypeProps.mAlgId = alg_id;
            }
            else if (alg_id == ara::crypto::kAlgIdAny)
            {
                keyslotconfig.PrototypeProps.mAlgId = alg_id;
            }
            else
            {
                CLOG_ERROR(" Alg ID is out of defined / supported range , hence skipping ");
                continue;
            }

            // 5 . slot capacity
            keyslotconfig.PrototypeProps.mSlotCapacity = keyslot->slotCapacity();

            // 6 . crypto object type
            keyslotconfig.PrototypeProps.mObjectType = static_cast<ara::crypto::CryptoObjectType>(
                static_cast<std::uint32_t>(keyslot->cryptoObjectType()));

            // 7. allocate spareslot
            keyslotconfig.PrototypeProps.mAllocateSpareSlot = keyslot->allocateShadowCopy();

            // 8 . allocate contenttype change
            keyslotconfig.PrototypeProps.mAllowContentTypeChange =
                keyslot->allowedModification_allowContentTypeChange();

            // 9.   max update allowed
            keyslotconfig.PrototypeProps.mMaxUpdateAllowed =
                static_cast<std::int32_t>(keyslot->allowedModification_maxNumberOfAllowedUpdates());

            // 10 . export allowed
            keyslotconfig.PrototypeProps.mExportAllowed =
                keyslot->allowedModification_exportability();

            // 11 . allowed usage
            ara::crypto::AllowedUsageFlags allowedusage_attr = 0U;
            if (nullptr == keyslot->keySlotContentAllowedUsage())
            {
                CLOG_ERROR(
                    " Content allowed usage is not present hence Skipping to next "
                    "element ");
                continue;
            }
            if (0U == keyslot->keySlotContentAllowedUsage()->size())
            {
                CLOG_ERROR(
                    " Content allowed usage is not present hence Skipping to next "
                    "element ");
                continue;
            }

            for (auto ks_content_allowed_usage_element: *keyslot->keySlotContentAllowedUsage())
            {
                if (notNull(ks_content_allowed_usage_element))
                {
                    CLOG_ERROR(" Invalid content allowed usage  -  nullptr, hence Skipping  ");
                    continue;
                }

                if (nullptr == ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage())
                {
                    CLOG_ERROR(
                        " Invalid content allowed usage  - string is nullptr, hence Skipping  ");
                    continue;
                }

                std::string keyallowedusagestr =
                    ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage()->c_str();

                allowedusage_attr |= static_cast<ara::crypto::AllowedUsageFlags>(
                    mallowedKeyslotUsageFlags[keyallowedusagestr]);
            }
            keyslotconfig.PrototypeProps.mContentAllowedUsage = allowedusage_attr;

            // keyslotconfig.PrototypeProps.mContentAllowedUsage =
            // 12 . deployment type
            if (nullptr == keyslot->vrte_deploymentType())
            {
                CLOG_ERROR(" Deployment Type not correct, hence skipping for keyslot :%s ",
                           keyslot->ruleContextKey()->c_str());
                continue;
            }
            keyslotconfig.Deployment.DeploymentType.first = keyslot->vrte_deploymentType()->c_str();

            // 13. deployment details
            if (nullptr == keyslot->vrte_deploymentDetails())
            {
                CLOG_ERROR(" Deployment details not correct, hence skipping for keyslot : %s ",
                           keyslot->ruleContextKey()->c_str());
                continue;
            }
            keyslotconfig.Deployment.DeploymentType.second =
                keyslot->vrte_deploymentDetails()->c_str();

            // 14 provider
            if (nullptr == keyslot->associatedProvider())
            {
                CLOG_ERROR(" Associated provider not OK, hence skipping .. ");
                continue;
            }

            auto provider = keyslot->associatedProvider()->c_str();
            if (kProviderConversionMap.find(provider) == kProviderConversionMap.end())
            {
                CLOG_ERROR(" Associated provider : %s is not supported, hence skipping .. ",
                           provider);
                continue;
            }

            keyslotconfig.AssociatedCryptoProvider = kProviderConversionMap.at(provider);

            auto ret = keySlotConfiguration.insert(std::make_pair(keyslotnum, keyslotconfig));
            static_cast<void>(ret);
        }
    }
    return FlatCfgParsingStatus::kParseSuccess;
}

ara::core::InstanceSpecifier FlatCfgParser::getInstanceSpecifierFromIrefKey(std::string& irefkey)
{
    // conversion from tool generated format to instance specifier
    std::replace(irefkey.begin(), irefkey.end(), '$', '/');
    // remove prefix and trailing forward slash "/" to make it valid instance specifier

    irefkey = irefkey.substr(1U, irefkey.length() - 2U);

    return ara::core::InstanceSpecifier(irefkey.c_str());
}

} // namespace config
} // namespace crypto
} // namespace svc
