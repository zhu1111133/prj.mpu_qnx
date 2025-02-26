//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "DeploymentManager.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
DeploymentManager::DeploymentManager():
    m_keyMConfig(config::GetInstance()),
    m_deploymentConfig(providers::DeploymentConfig())
{
}

ara::core::Result<deployment::IPersistantKeyManager::Sptr>
DeploymentManager::GetPersistentKeyDeploymentManager(ksp::KeySlotId keyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getPersistentMgr = ara::core::Result<deployment::IPersistantKeyManager::Sptr>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto& deployment = m_keyMConfig.getKeyDeployment(keyslotId);

    if (!deployment.HasValue())
    {
        LOG_ERROR << "No deployment found for keyslot with keyslotId : " << keyslotId;
        return getPersistentMgr;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getHandler = m_deploymentConfig.GetPersistantKeyStorageHandler(deployment.Value().first);
    if (getHandler == nullptr)
    {
        LOG_ERROR << "No persistant deployment handler found for deployment selected : "
                  << static_cast<unsigned int>(deployment.Value().first);
    }
    else
    {
        getPersistentMgr.EmplaceValue(getHandler);
    }

    return getPersistentMgr;
}

ara::core::Result<deployment::IRuntimeObject::Sptr>
DeploymentManager::GetRuntimeKeyDeploymentManager(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialProps) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getRuntimeMgr = ara::core::Result<deployment::IRuntimeObject::Sptr>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getHandler = m_deploymentConfig.GetRuntimeKeyStorageHandler(materialProps.DeploymentType);

    if (getHandler == nullptr)
    {
        LOG_ERROR << "No runtime deployment handler found for given content";
        return getRuntimeMgr;
    }

    getRuntimeMgr.EmplaceValue(getHandler);
    return getRuntimeMgr;
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    ksp::KeySlotId fromKeyslotId,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getCompatibilityRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto& deployment = m_keyMConfig.getKeyDeployment(fromKeyslotId);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto provider = m_keyMConfig.getAssociatedProviderHandle(fromKeyslotId);

    if (deployment.HasValue() && provider.HasValue())
    {
        ksp::IKeyStorageProvider::CryptoObjectContainerProps FromType{};
        FromType.DeploymentType = deployment.Value().first;
        FromType.TargetProvider = provider.Value();
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto result = m_deploymentConfig.GetDeploymentCompatibility(FromType, toProps);
        getCompatibilityRet.EmplaceValue(result);
        LOG_INFO << "Compatibility Check Result = " << (int)result;
    }
    else
    {
        LOG_ERROR << "No deployment or Associated Provider info found for keyslot with keyslotId : "
                  << fromKeyslotId;
        getCompatibilityRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    return getCompatibilityRet;
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
    ksp::KeySlotId toKeyslotId) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getCompatibilityRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto& deployment = m_keyMConfig.getKeyDeployment(toKeyslotId);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto provider = m_keyMConfig.getAssociatedProviderHandle(toKeyslotId);

    if (deployment.HasValue() && provider.HasValue())
    {
        ksp::IKeyStorageProvider::CryptoObjectContainerProps ToInfo{};
        ToInfo.DeploymentType = deployment.Value().first;
        ToInfo.TargetProvider = provider.Value();
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto result = m_deploymentConfig.GetDeploymentCompatibility(fromProps, ToInfo);
        getCompatibilityRet.EmplaceValue(result);
        LOG_INFO << "Compatibility Check Result = " << (int)result;
    }
    else
    {
        LOG_ERROR << "No deployment or Associated Provider info found for keyslot with keyslotId : "
                  << toKeyslotId;
        getCompatibilityRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    return getCompatibilityRet;
}

ara::core::Result<bool> DeploymentManager::CheckCryptoDeploymentCompatibility(
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
    const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getCompatibilityRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = m_deploymentConfig.GetDeploymentCompatibility(fromProps, toProps);
    getCompatibilityRet.EmplaceValue(result);

    LOG_INFO << "Compatibility Check Result = " << (int)result;
    return getCompatibilityRet;
}

} // namespace ksp
} // namespace crypto
} // namespace svc
