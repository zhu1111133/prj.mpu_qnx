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

#ifndef KSP_DEPLOYMENTFACTORY_HPP
#define KSP_DEPLOYMENTFACTORY_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"

#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "IpcCommonTypes.hpp"
#include "config/ConfigFactory.hpp"
#include "IDeploymentManager.hpp"
#include "providers/DeploymentConfig.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
class DeploymentManager : public IDeploymentManager
{
public:

    DeploymentManager();
    virtual ~DeploymentManager() = default;

    DeploymentManager(const DeploymentManager&) = delete;
    DeploymentManager& operator=(const DeploymentManager&) = delete;
    DeploymentManager(DeploymentManager&&) = delete;
    DeploymentManager& operator=(DeploymentManager&&) = delete;

    ara::core::Result<deployment::IPersistantKeyManager::Sptr>
    GetPersistentKeyDeploymentManager(ksp::KeySlotId keyslotId) const override;

    ara::core::Result<deployment::IRuntimeObject::Sptr>
    GetRuntimeKeyDeploymentManager(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialProps) const override;

    /* CheckCryptoDeploymentCompatibility is overloaded to support three different use cases */
    ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(ksp::KeySlotId fromKeyslotId, 
                                   const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const override;
    ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                                   ksp::KeySlotId toKeyslotId) const override;
    ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                                   const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const override;

private:

    config::IKeyManagerConfig& m_keyMConfig;
    providers::DeploymentConfig m_deploymentConfig;

};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
