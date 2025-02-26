//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>&
        cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap)
{
    if (nullptr == buffer)
    {
        LOG_INFO << "Empty configuration , null flatbuffer ";
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    // ~~~~~~~~~~~~
    // Get some generic information (should be available in all configurations)
    // Function Cluster name
    if (nullptr == buffer->functionCluster())
    {
        LOG_INFO << "Function cluster is improper! ";
        return FlatCfgParsingStatus::kEmptyConfig;
    }

    // coverity[cert_exp34_c_violation:FALSE] -> False positive, buffer->functionCluster() null pointer case is handled above.
    // coverity[NULL_RETURNS:FALSE] -> False positive, buffer->functionCluster() null pointer case is handled above.
    if (std::string("CRYPTO") != std::string(buffer->functionCluster()->c_str()))
    {
        LOG_INFO << "Function cluster is improper! ";
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    LOG_INFO << "Configuration for FC:  " << buffer->functionCluster()->c_str();
    // Version number
    LOG_INFO << "Version of the config: " << buffer->versionMajor() << buffer->versionMinor();

    return parseModuleInstantiation(buffer, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
}

FlatCfgParsingStatus FlatCfgParser::parseModuleInstantiation(
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>&
        cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap)
{
    if (nullptr == buffer)
    {
        LOG_INFO << "Empty configuration , null flatbuffer ";
        return FlatCfgParsingStatus::kEmptyConfig;
    }
    // Parse Module Instantiation
    if (nullptr == buffer->CryptoModuleInstantiation())
    {
        LOG_ERROR << "CryptoModuleInstantiation has not been configured";
        return FlatCfgParsingStatus::kNoModuleInstantiation;
    }

    if (0U == buffer->CryptoModuleInstantiation()->size())
    {
        LOG_ERROR << "CryptoModuleInstantiation has not been configured";
        return FlatCfgParsingStatus::kNoModuleInstantiation;
    }

    std::uint32_t moduleInstantionCount = 0U;
    for (auto moduleInstantiationElement: *buffer->CryptoModuleInstantiation())
    {
        if (isNull(moduleInstantiationElement))
        {
            LOG_ERROR
                << " Module instantiation is not proper -  nullptr , skipping to next element ";
            continue;
        }

        if (nullptr == moduleInstantiationElement->ruleContextKey())
        {
            LOG_ERROR << " Module instantiation is not proper - ruleContextKey nullptr , skipping "
                         "to next "
                         "element ";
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

    return parseProviders(buffer, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
}

FlatCfgParsingStatus FlatCfgParser::parseProviders(
    // coverity[autosar_cpp14_a8_4_10_violation] parameters that can be NULL shall be passed by pointer
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>&
        cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap)
{
    // Parse Crypto Provider
    if (nullptr == buffer->CryptoProvider())
    {
        LOG_ERROR << "CryptoModuleInstantiation has not been configured";
        return FlatCfgParsingStatus::kNoProvider;
    }

    if (0U == buffer->CryptoProvider()->size())
    {
        LOG_ERROR << "CryptoProvider has not been configured - size 0";
        return FlatCfgParsingStatus::kNoProvider;
    }
    // Start from the current size of cryptoProviderConfiguration
    std::uint16_t providerCount = ara::crypto::ipc::crypto_providers::PROVIDER_END;
    for (auto provider: *buffer->CryptoProvider())
    {
        if (isNull(provider))
        {
            LOG_ERROR << " Crypto Provider is not proper - nullptr, skipping to next element";
            continue;
        }
        if (nullptr == provider->shortName())
        {
            LOG_ERROR << "Invalid Crypto Provider Short Name -  nullptr Skipping ";
            continue;
        }
        // coverity[cert_exp34_c_violation:FALSE] -> False positive, provider->shortName() null pointer case is handled above.
        // coverity[NULL_RETURNS:FALSE] -> False positive, provider->shortName() null pointer case is handled above.
        const std::string providerName(provider->shortName()->c_str());
        std::uint16_t providerId =
            ara::crypto::ipc::crypto_providers::ServiceProviderFromString(providerName);
        if (providerId == ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED)
        {
            // Increment provider count
            providerId = ++providerCount;
        }
        // cryptoProviderConfiguration[providerName] = CryptoProviderConfiguration {providerId, {}};
        static_cast<void>(cryptoProviderConfiguration.insert(
            std::make_pair(providerName, CryptoProviderConfiguration{providerId, {}})));
        // clang-format off
        // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // clang-format on
        LOG_INFO << "Added Crypto Provider: " << providerName.c_str() << " with ID:" << providerId;
    }

    if (0U == cryptoProviderConfiguration.size())
    {
        LOG_ERROR << "Crypto Provider Configuration is not success - size 0";
        return FlatCfgParsingStatus::kNoProvider;
    }

    for (const auto& it: cryptoProviderConfiguration)
    {
        LOG_INFO << it.first.c_str() << " -> " << it.second.providerId;
    }

    // Parse Crypto Provider To Port Prototype mapping
    if ((nullptr != buffer->CryptoProviderToPortPrototypeMapping()) &&
        (0U < buffer->CryptoProviderToPortPrototypeMapping()->size()))
    {
        // Store RPortPrototype and associated Crypto Provider from
        // CryptoProviderToPortPrototypeMapping
        for (auto mapping: *buffer->CryptoProviderToPortPrototypeMapping())
        {
            if (isNull(mapping))
            {
                LOG_ERROR
                    << " Crypto Provider to Port Prototype mapping is not proper -  nullptr , "
                       "skipping to next element ";
                continue;
            }

            if (nullptr == mapping->providerShortName())
            {
                LOG_ERROR << "Invalid Crypto Provider short name -  nullptr Skipping ";
                continue;
            }
            // Crypto Provider Short name
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, mapping->providerShortName() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, mapping->providerShortName() null pointer case is handled above.
            const std::string name(mapping->providerShortName()->c_str());

            if (nullptr == mapping->mappedInstanceSpecifier())
            {
                LOG_ERROR << " Invalid Crypto Provider rule context -  nullptr Skipping ";
                continue;
            }
            // Instance specifier
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, mapping->mappedInstanceSpecifier() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, mapping->mappedInstanceSpecifier() null pointer case is handled above.
            std::string ispec_str(mapping->mappedInstanceSpecifier()->c_str());
            auto ispec = getInstanceSpecifierFromIref(ispec_str);
            const auto it = cryptoProviderConfiguration.find(name);
            if (it != cryptoProviderConfiguration.end())
            {
                auto foundISpec = std::find_if(
                    cryptoProviderConfiguration.begin(),
                    cryptoProviderConfiguration.end(),
                    [&ispec](const ara::core::Map<
                             std::string,
                             FlatCfgParser::CryptoProviderConfiguration>::value_type& element)
                        -> bool {
                        return (element.second.mappedInstanceSpecifiers.find(ispec) !=
                                element.second.mappedInstanceSpecifiers.end());
                    });
                if (foundISpec == cryptoProviderConfiguration.end())
                {
                    LOG_INFO << " ISpec: " << ispec.ToString().data()
                             << "mapped to Provider : " << name.c_str();
                    // Insert the instance specifier and provider name.
                    // Later when uid of process is used, instance specifier is mapped to uid.
                    (void)cryptoProviderConfiguration.at(name).mappedInstanceSpecifiers.insert(
                        std::make_pair(ispec, ""));
                }
                else
                {
                    LOG_INFO << " ISpec: " << ispec.ToString().data()
                             << " can't be mapped to Provider: " << name.c_str()
                             << " because it is already mapped to " << foundISpec->first.c_str();
                }
            }
            else
            {
                LOG_INFO << " ISpec: " << ispec.ToString().data()
                         << " can't be mapped to Provider: " << name.c_str()
                         << " which is not configured";

                ;
                continue;
            }
        }
    }
    else
    {
        LOG_ERROR << "CryptoProviderToPortPrototypeMapping has not been configured";
    }
    return parseKeySlots(buffer, keySlotConfiguration, cryptoProviderConfiguration, ispecToKeySlotIdMap);
}

FlatCfgParsingStatus FlatCfgParser::parseKeySlots(
    // coverity[autosar_cpp14_a8_4_10_violation] parameters that can be NULL shall be passed by pointer
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>&
        cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap)
{
    if (nullptr == buffer->KeySlotISpecs())
    {
        LOG_ERROR << "No CryptoKeySlots have not been configured";
        return FlatCfgParsingStatus::kNoKeySlots;
    }

    if (nullptr == buffer->CryptoKeySlot())
    {
        LOG_ERROR << "No CryptoKeySlots have not been configured";
        return FlatCfgParsingStatus::kNoKeySlots;
    }
    else
    {
        // Parse Crypto Keyslot
        if (0U == buffer->CryptoKeySlot()->size())
        {
            LOG_ERROR << "No CryptoKeySlots have not been configured";
            return FlatCfgParsingStatus::kNoKeySlots;
        }

        for (auto keyslot: *buffer->CryptoKeySlot())
        {
            if (isNull(keyslot))
            {
                LOG_ERROR << " Invalid Keyslot -  nullptr Skipping ";
                continue;
            }
            if (nullptr == keyslot->ruleContextKey())
            {
                LOG_ERROR << " Invalid keyslot rule context -  nullptr Skipping ";
                continue;
            }
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, keyslot->ruleContextKey() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, keyslot->ruleContextKey() null pointer case is handled above.
            std::string keyslot_rulecontext{keyslot->ruleContextKey()->c_str()};
            LOG_INFO << "Parsing keyslot: " << keyslot_rulecontext;
            if (keyslot->shortName() == nullptr)
            {
                LOG_ERROR << "Skipping empty/incomplete configuration: " << keyslot_rulecontext;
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
                std::make_pair(ksp::KeyDeploymentType::DEFAULT, ""),
                ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED, // Associated Provider
                0U,
                {},
            };

            // 1. Key Slot ID
            // Check if the keyslot AR Path is not present in the map
            if (FlatCfgParser::pKeySlotARPathToIdMap.find(keyslot_rulecontext) ==
                FlatCfgParser::pKeySlotARPathToIdMap.end())
            {
                static_cast<void>(FlatCfgParser::pKeySlotARPathToIdMap.insert(
                    std::make_pair(keyslot_rulecontext, FlatCfgParser::pKeySlotIdCounter++)));
                LOG_INFO << "Mapping -> keyslot->ARPath:keyslot->Id " << keyslot_rulecontext << ":"
                         << FlatCfgParser::pKeySlotARPathToIdMap.at(keyslot_rulecontext);
            }
            else
            {
                LOG_ERROR << " duplicate keyslot AR Path for : " << keyslot_rulecontext;
                continue;
            }

            // 2. Keyslottype
            // Note :: The enum values need to be changed as 0:machine  1: is application
            keyslotconfig.PrototypeProps.mSlotType = static_cast<ara::crypto::KeySlotType>(
                static_cast<std::uint32_t>(keyslot->slotType()) + 1U);

            // 3. algoid
            if (keyslot->cryptoAlgId() == nullptr)
            {
                LOG_ERROR << " Alg ID is nullptr,hence skipping ";
                continue;
            }

            // coverity[cert_exp34_c_violation:FALSE] -> False positive, keyslot->cryptoAlgId() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, keyslot->cryptoAlgId() null pointer case is handled above.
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
                LOG_ERROR << " Alg ID is out of defined / supported range , hence skipping ";
                continue;
            }

            // 4 . slot capacity
            keyslotconfig.PrototypeProps.mSlotCapacity = keyslot->slotCapacity();

            // 5 . crypto object type
            keyslotconfig.PrototypeProps.mObjectType = static_cast<ara::crypto::CryptoObjectType>(
                static_cast<std::uint32_t>(keyslot->cryptoObjectType()));

            // 6. allocate spareslot
            keyslotconfig.PrototypeProps.mAllocateSpareSlot = keyslot->allocateShadowCopy();

            // 7 . allocate contenttype change
            keyslotconfig.PrototypeProps.mAllowContentTypeChange =
                keyslot->allowedModification_allowContentTypeChange();

            // 8.   max update allowed
            keyslotconfig.PrototypeProps.mMaxUpdateAllowed =
                static_cast<std::int32_t>(keyslot->allowedModification_maxNumberOfAllowedUpdates());

            // 9 . export allowed
            keyslotconfig.PrototypeProps.mExportAllowed =
                keyslot->allowedModification_exportability();

            // 10 . allowed usage
            ara::crypto::AllowedUsageFlags allowedusage_attr = 0U;
            if (nullptr == keyslot->keySlotContentAllowedUsage())
            {
                LOG_ERROR << " Content allowed usage is not present hence Skipping to next "
                             "element ";
                continue;
            }
            if (0U == keyslot->keySlotContentAllowedUsage()->size())
            {
                LOG_ERROR << " Content allowed usage is not present hence Skipping to next "
                             "element ";
                continue;
            }

            for (auto ks_content_allowed_usage_element: *keyslot->keySlotContentAllowedUsage())
            {
                if (isNull(ks_content_allowed_usage_element))
                {
                    LOG_ERROR << " Invalid content allowed usage  -  nullptr, hence Skipping  ";
                    continue;
                }

                if (nullptr == ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage())
                {
                    LOG_ERROR
                        << " Invalid content allowed usage  - string is nullptr, hence Skipping  ";
                    continue;
                }

                // coverity[cert_exp34_c_violation:FALSE] -> False positive, ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage() null pointer case is handled above.
                // coverity[NULL_RETURNS:FALSE] -> False positive, ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage() null pointer case is handled above.
                std::string keyallowedusagestr =
                    ks_content_allowed_usage_element->cryptoAllowedKeyslotUsage()->c_str();

                allowedusage_attr |= static_cast<ara::crypto::AllowedUsageFlags>(
                    mallowedKeyslotUsageFlags[keyallowedusagestr]);
            }
            keyslotconfig.PrototypeProps.mContentAllowedUsage = allowedusage_attr;

            // keyslotconfig.PrototypeProps.mContentAllowedUsage =
            // 11 . deployment type
            if (nullptr == keyslot->vrte_deploymentType())
            {
                LOG_ERROR << " Deployment Type not correct, hence skipping for keyslot : "
                          << keyslot_rulecontext;
                keyslotconfig.DeploymentProps.first = ksp::KeyDeploymentType::DEFAULT;
                continue;
            }

            // coverity[cert_exp34_c_violation:FALSE] -> False positive, keyslot->vrte_deploymentType() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, keyslot->vrte_deploymentType() null pointer case is handled above.
            const std::string deploymentType = keyslot->vrte_deploymentType()->c_str();
            if (kDeploymentConversionMap.find(deploymentType) == kDeploymentConversionMap.end())
            {
                LOG_ERROR << " Associated Key deployment type : " << deploymentType.c_str() <<  " is not supported, hence skipping .. ";
                continue;
            }
            keyslotconfig.DeploymentProps.first =
                kDeploymentConversionMap.at(deploymentType);

            // 12. deployment details
            if (nullptr == keyslot->vrte_deploymentDetails())
            {
                LOG_ERROR << " Deployment details not correct, hence skipping for keyslot : "
                          << keyslot_rulecontext;
                continue;
            }
            // coverity[cert_str51_cpp_violation] The use of c_str() in this context does not lead to any potential undefined behavior as long as the original std::string object remains in scope and unmodified
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, keyslot->vrte_deploymentDetails() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, keyslot->vrte_deploymentDetails() null pointer case is handled above.
            keyslotconfig.DeploymentProps.second = keyslot->vrte_deploymentDetails()->c_str();

            // 13 provider
            if (nullptr == keyslot->associatedProvider())
            {
                LOG_ERROR << " Associated provider not OK, hence skipping .. ";
                continue;
            }

            // coverity[cert_exp34_c_violation:FALSE] -> False positive, keyslot->associatedProvider() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive,  keyslot->associatedProvider() null pointer case is handled above.
            const std::string provider(keyslot->associatedProvider()->c_str());
            if (cryptoProviderConfiguration.find(provider) == cryptoProviderConfiguration.end())
            {
                LOG_ERROR << " Associated provider : " << provider.c_str()
                          << " is not supported, hence skipping .. ";

                continue;
            }

            keyslotconfig.AssociatedCryptoProvider =
                cryptoProviderConfiguration.at(provider).providerId;

            // 14 UIDs
            keyslotconfig.rw_uid = keyslot->rw_uid();

            if (!isNull(keyslot->ro_uids()))
            {
                for (auto uid: *keyslot->ro_uids())
                {
                    keyslotconfig.ro_uids.push_back(uid->ro_uid());
                }
            }

            auto ret = keySlotConfiguration.insert(
                std::make_pair(FlatCfgParser::pKeySlotARPathToIdMap.at(keyslot_rulecontext),
                               keyslotconfig));
            static_cast<void>(ret);
        }
    }

    for (auto mapping: *buffer->KeySlotISpecs())
    {
        if (nullptr == mapping->instanceSpecifier())
            continue;
        // coverity[cert_exp34_c_violation:FALSE] -> False positive, mapping->instanceSpecifier() null pointer case is handled above.
        // coverity[NULL_RETURNS:FALSE] -> False positive, mapping->instanceSpecifier() null pointer case is handled above.
        auto tmp {std::string(mapping->instanceSpecifier()->c_str())};
        auto iSpec {getInstanceSpecifierFromIref(tmp)};
        if (nullptr == mapping->keySlotARPath())
        {
            LOG_ERROR << " Invalid keyslot AR Path -  nullptr Skipping ";
            continue;
        }
        // coverity[cert_exp34_c_violation:FALSE] -> False positive, mapping->keySlotARPath() null pointer case is handled above.
        // coverity[NULL_RETURNS:FALSE] -> False positive, mapping->keySlotARPath() null pointer case is handled above.
        ispecToKeySlotIdMap.emplace(
            ara::core::InstanceSpecifier(iSpec),
            FlatCfgParser::pKeySlotARPathToIdMap.at(mapping->keySlotARPath()->c_str()));
    }

    return parseCryptoCertificate(buffer, cryptoProviderConfiguration);
}

FlatCfgParsingStatus FlatCfgParser::parseCryptoCertificate(
    // coverity[autosar_cpp14_a8_4_10_violation] parameters that can be NULL shall be passed by pointer
    const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration)
{
    if (nullptr == buffer->CryptoCertificate())
    {
        LOG_ERROR << "No CryptoCertSlots have been configured";
        return FlatCfgParsingStatus::kNoCertSlots;
    }
    else
    {
        // Parse Crypto Certslot
        if (0U == buffer->CryptoCertificate()->size())
        {
            LOG_ERROR << "No CryptoCertSlots have been configured";
            return FlatCfgParsingStatus::kNoCertSlots;
        }

        for (auto certslot: *buffer->CryptoCertificate())
        {
            if (isNull(certslot))
            {
                LOG_ERROR << " Invalid CertSlot -  nullptr Skipping ";
                continue;
            }
            if (nullptr == certslot->ruleContextKey())
            {
                LOG_ERROR << " Invalid CertSlot rule context -  nullptr Skipping ";
                continue;
            }

            LOG_INFO << "Parsing CertSlot: " << certslot->ruleContextKey()->c_str();
            
            if (certslot->shortName() == nullptr)
            {
                LOG_ERROR << "Skipping empty/incomplete configuration: "
                          << certslot->ruleContextKey()->c_str();
                continue;
            }

            //  DeploymentType dep;
            ara::core::InstanceSpecifier empty(
                "empty"); // cannot create empty instance specifier , exception is thrown
            config::CertConfigurationType::CertSlotConfiguration certslotconfig = {
                {empty},
                 {
                     false, // isPrivate
                     false   // mWriteAccess
                 },
                 {"", ""},
                 ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated
                                                                       // provider
            };

            // 1. Key Slot ID
            certstore::CertSlotId certslotnum =
                static_cast<certstore::CertSlotId>(certslot->vrte_CertSlotNum());

            if (pcertSlotConfiguration.end() != pcertSlotConfiguration.find(certslotnum))
            {
                LOG_ERROR << " duplicate CertSlot number for : "
                          << certslot->ruleContextKey()->c_str();
                continue;
            }

            // 2. Instance specifier

            if (nullptr == certslot->mappedInstanceSpecifier())
            {
                LOG_ERROR << " Mapped instance specifier not ok, skipping ";
                continue;
            }

            // coverity[cert_exp34_c_violation:FALSE] -> False positive, certslot->mappedInstanceSpecifier() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, certslot->mappedInstanceSpecifier() null pointer case is handled above.
            std::string str(certslot->mappedInstanceSpecifier()->c_str());
            certslotconfig.mCertSlotInstanceSpecifier = getInstanceSpecifierFromIref(str);
            
            // 3.isPrivate
            certslotconfig.mPrototypeProps.isPrivate = certslot->cryptoCertificateIsPrivate();
            // 4.WriteAccess
            certslotconfig.mPrototypeProps.writeAccess = certslot->cryptoCertificateHasWriteAccess();
            
            // 5.deployment type
            if (nullptr == certslot->vrte_deploymentType())
            {
                LOG_ERROR << " Deployment Type not correct, hence skipping for CertSlot : "
                          << certslot->ruleContextKey()->c_str();
                continue;
            }
            // coverity[cert_str51_cpp_violation] The use of c_str() in this context does not lead to any potential undefined behavior as long as the original std::string object remains in scope and unmodified
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, certslot->vrte_deploymentType() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, certslot->vrte_deploymentType() null pointer case is handled above.
            certslotconfig.mDeployment.mDeploymentType = certslot->vrte_deploymentType()->c_str();

            // 6.deployment details
            if (nullptr == certslot->vrte_deploymentDetails())
            {
                LOG_ERROR << " Deployment details not correct, hence skipping for CertSlot : "
                          << certslot->ruleContextKey()->c_str();
                continue;
            }
            // coverity[cert_str51_cpp_violation] The use of c_str() in this context does not lead to any potential undefined behavior as long as the original std::string object remains in scope and unmodified
            // coverity[cert_exp34_c_violation:FALSE] -> False positive, certslot->mappedInstanceSpecifier() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, certslot->mappedInstanceSpecifier() null pointer case is handled above.
            certslotconfig.mDeployment.mDeploymentDetails = certslot->vrte_deploymentDetails()->c_str();

            // 7.provider
            if (nullptr == certslot->associatedProvider())
            {
                LOG_ERROR << " Associated provider not OK, hence skipping .. ";
                continue;
            }

            // coverity[cert_exp34_c_violation:FALSE] -> False positive, certslot->associatedProvider() null pointer case is handled above.
            // coverity[NULL_RETURNS:FALSE] -> False positive, certslot->associatedProvider() null pointer case is handled above.
            const std::string provider (certslot->associatedProvider()->c_str());
            if (cryptoProviderConfiguration.find(provider) == cryptoProviderConfiguration.end())
            {
                LOG_ERROR << " Associated provider : " << provider.c_str()
                          << " is not supported, hence skipping .. ";

                continue;
            }

            certslotconfig.mAssociatedCryptoProvider =
                cryptoProviderConfiguration.at(provider).providerId;

            auto ret = pcertSlotConfiguration.insert(std::make_pair(certslotnum, certslotconfig));
            static_cast<void>(ret);
            
        }
    }
    return FlatCfgParsingStatus::kParseSuccess;
}

ara::core::InstanceSpecifier FlatCfgParser::getInstanceSpecifierFromIref(std::string& iref)
{
    // conversion from tool generated format to instance specifier
    std::replace(iref.begin(), iref.end(), '$', '/');
    // remove prefix and trailing forward slash "/" to make it valid instance specifier

    iref = iref.substr(1U, iref.length() - 2U);

    return ara::core::InstanceSpecifier(iref.c_str());
}

} // namespace config
} // namespace crypto
} // namespace svc
