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

#include "EcuCfgKeyManagerConfig.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/InputStream.hpp"
#include "util/OutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

ara::core::Result<void> EcuCfgKeyManagerConfig::parse()
{
    for (std::uint16_t id = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED; 
         id < ara::crypto::ipc::crypto_providers::PROVIDER_END; id++)
    {
        const auto providerName = ara::crypto::ipc::crypto_providers::ServiceProviderToString(id);
        mCryptoProviderConfiguration[providerName] = FlatCfgParser::CryptoProviderConfiguration{id, {}};
    }
    // FIXME: temp workaround to support COM/SecOC usecases, KeySlot MyProvider() impl needed to remove this.
    // Feature planned in ID: 24179
    mCryptoProviderConfiguration.at(ara::crypto::ipc::crypto_providers::ServiceProviderToString(ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)).
            mappedInstanceSpecifiers.insert(std::make_pair("wolfssl", ""));

    return static_cast<ara::core::Result<void>>(FlatCfgParser::GetInstance().Parse("/opt/vrte/crypto_daemon/etc", keySlotConfiguration, mCryptoProviderConfiguration, mIspecToKeySlotIdMap));
}

ara::core::Result<ksp::KeySlotId>
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
EcuCfgKeyManagerConfig::getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec,
                                     uid_t subject_uid) const
{
    
    auto itr {mIspecToKeySlotIdMap.find(instanceSpec)};
    if (itr == mIspecToKeySlotIdMap.end())
    {
        LOG_ERROR << "Instance specifier requested by the application not configured! \n";
        return ara::core::Result<ksp::KeySlotId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    auto ro_uid_result {getROAccessUids(itr->second)};
    if(false == ro_uid_result.HasValue())
    {
        LOG_ERROR << "No UID mapped for the requested KeySlot ID\n";
        return ara::core::Result<ksp::KeySlotId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    auto ro_uids {ro_uid_result.Value()};
    auto rw_uid {getRWAccessUid(itr->second)};

    if(false == rw_uid.HasValue())
    {
        LOG_ERROR << "No UID mapped for the requested KeySlot ID\n";
        return ara::core::Result<ksp::KeySlotId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    
    if (0U == subject_uid)
    {
        return ara::core::Result<ksp::KeySlotId>::FromValue(itr->second);
    }

    else if (rw_uid.Value() == subject_uid)
    {
        return ara::core::Result<ksp::KeySlotId>::FromValue(itr->second);
    }

    /* Check if subject_uid is present in allowed ro_uids*/   
    else if(std::find(ro_uids.begin(),  ro_uids.end(), subject_uid) != ro_uids.end())
    {
        return ara::core::Result<ksp::KeySlotId>::FromValue(itr->second);
    }

    else
    {
        LOG_ERROR
            << " The configured user's UID for the Key does not match with the Application's UID "
            << subject_uid;
        return ara::core::Result<ksp::KeySlotId>::FromError(
            ara::crypto::CryptoErrc::kAccessViolation);
    }  
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgKeyManagerConfig::getAssociatedProviderHandle(ksp::KeySlotId keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);
    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<FlatCfgParser::CryptoProviderHandleType>::FromValue(
            foundKeySlotConfig->second.AssociatedCryptoProvider);
    }
    else
    {
        LOG_ERROR << "Error: Could not find  keyslot for providerhandle :  " <<
                   static_cast<int>(keyslotId);
        return ara::core::Result<FlatCfgParser::CryptoProviderHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
EcuCfgKeyManagerConfig::getPrototypeProps(ksp::KeySlotId keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);

    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue(
            foundKeySlotConfig->second.PrototypeProps);
    }
    else
    {
        LOG_ERROR << "Error: Could not find prototypeProps of keyslotId: " <<
                   static_cast<int>(keyslotId);
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<const ksp::KeyDeploymentProperties>
EcuCfgKeyManagerConfig::getKeyDeployment(const ksp::KeySlotId keyslotId) const
{
    auto foundKeySlotConfig = keySlotConfiguration.find(keyslotId);

    if (foundKeySlotConfig != keySlotConfiguration.end())
    {
        return ara::core::Result<const ksp::KeyDeploymentProperties>::FromValue(
            foundKeySlotConfig->second.DeploymentProps);
    }
    else
    {
        return ara::core::Result<const ksp::KeyDeploymentProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>
EcuCfgKeyManagerConfig::getAllKeySlotIds(FlatCfgParser::CryptoProviderHandleType HandleType)
{
    auto KeySlotReturn = ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>::FromError(
        ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_m3_4_1_violation:FALSE] used in multiple places
    IKeyManagerConfig::KeySlotIdVecType KeySlotVector;

    if (keySlotConfiguration.size() > static_cast<std::size_t>(0))
    {
        for (auto& iter: keySlotConfiguration)
        {
            if (iter.second.AssociatedCryptoProvider == HandleType)
            {
                KeySlotVector.push_back(iter.first);
            }
        }
        KeySlotReturn.EmplaceValue(KeySlotVector);
    }
    else
    {
        // non reachable loop
        KeySlotReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    return KeySlotReturn;
}

ara::core::Result<CryptoProviderConfigMapping>
EcuCfgKeyManagerConfig::GetCryptoProviderConfigMapping() const
{
    auto cryptoProviderConfigMapReturn = ara::core::Result<CryptoProviderConfigMapping>::FromError(
    ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_m3_4_1_violation:FALSE] used in multiple places
    CryptoProviderConfigMapping cryptoProviderConfigMapping;

    if (mCryptoProviderConfiguration.size() > static_cast<std::size_t>(0))
    {
        for (auto& iter: mCryptoProviderConfiguration)
        {
            if (iter.second.mappedInstanceSpecifiers.size() > static_cast<std::size_t>(0))
            {
                for (auto &ispec: iter.second.mappedInstanceSpecifiers)
                {
                    static_cast<void>(cryptoProviderConfigMapping.insert(std::make_pair(ispec.first.ToString().data(), iter.first)));
                }
            }
         }
        cryptoProviderConfigMapReturn.EmplaceValue(cryptoProviderConfigMapping);
    }
    else
    {
        // non reachable loop
        cryptoProviderConfigMapReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
    }
    return cryptoProviderConfigMapReturn;
}

ara::core::Result<CryptoProviderIdMapping>
EcuCfgKeyManagerConfig::GetCryptoProviderIdMapping() const
{
    auto cryptoProviderMapReturn = ara::core::Result<CryptoProviderIdMapping>::FromError(
        ara::crypto::CryptoErrc::kLogicFault);
    
    // coverity[autosar_cpp14_m3_4_1_violation:FALSE] used in multiple places
    CryptoProviderIdMapping cryptoProviderToIdMapping;

    if (mCryptoProviderConfiguration.size() > static_cast<std::size_t>(0))
    {
        for (auto& iter: mCryptoProviderConfiguration)
        {
            static_cast<void>(cryptoProviderToIdMapping.insert(std::make_pair(iter.first, iter.second.providerId)));
        }
        cryptoProviderMapReturn.EmplaceValue(cryptoProviderToIdMapping);
    }
    else
    {
        // non reachable loop
        cryptoProviderMapReturn.EmplaceError(ara::crypto::CryptoErrc::kEmptyContainer);
    }
    return cryptoProviderMapReturn;
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgKeyManagerConfig::GetCryptoProviderId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const
{
    // Will be implemented in future.
    static_cast<void>(uid);
    auto foundISpec = std::find_if(mCryptoProviderConfiguration.cbegin(),
                              mCryptoProviderConfiguration.cend(),
                              [&instanceSpec](const ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>::value_type& element) -> bool {
                                   return (element.second.mappedInstanceSpecifiers.find(instanceSpec) != element.second.mappedInstanceSpecifiers.end()) ;
                               });
    if (foundISpec != mCryptoProviderConfiguration.end())
    {
        return ara::core::Result<std::uint16_t>::FromValue(foundISpec->second.providerId);
    }
    else
    {
        return ara::core::Result<std::uint16_t>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<uid_t>
EcuCfgKeyManagerConfig::getRWAccessUid(const ksp::KeySlotId keyslotId) const
{
    auto foundKeySlotConfig {keySlotConfiguration.find(keyslotId)};

    if (foundKeySlotConfig == keySlotConfiguration.end())
    {
        return ara::core::Result<uid_t>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return foundKeySlotConfig->second.rw_uid;
}

ara::core::Result<ara::core::Vector<uid_t>>
EcuCfgKeyManagerConfig::getROAccessUids(const ksp::KeySlotId keyslotId) const
{
    auto foundKeySlotConfig {keySlotConfiguration.find(keyslotId)};

    if (foundKeySlotConfig == keySlotConfiguration.end())
    {
        return ara::core::Result<ara::core::Vector<uid_t>>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return foundKeySlotConfig->second.ro_uids;
}

} // namespace config
} // namespace crypto
} // namespace svc
