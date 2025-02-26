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

#ifndef KSP_IDEPLOYMENTFACTORY_HPP
#define KSP_IDEPLOYMENTFACTORY_HPP

#include "ara/core/result.h"

#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"
#include "ksp/deployment/IRuntimeObject.hpp"


namespace svc
{
namespace crypto
{
namespace ksp
{
class IDeploymentManager
{
public:
    using Sptr = std::shared_ptr<IDeploymentManager>;
    
    virtual ~IDeploymentManager() = default;

    /**
     * @brief Get the Persistant Key Deployment Manager object.
     * This API returns the persistant storage handler of the 
     * keyslot according the Deployment config in the provider 
     * configuration
     * 
     * @param keyslotId 
     * @return ara::core::Result<deployment::IPersistantKeyManager::Sptr> 
     */
    virtual ara::core::Result<deployment::IPersistantKeyManager::Sptr>
    GetPersistentKeyDeploymentManager(ksp::KeySlotId keyslotId) const = 0;

    /**
     * @brief Get the Runtime Key Deployment Manager object. This
     *  API return the runtime handler for the given deployment
     * as defined in the Deployment config in the provider 
     * configuration
     * 
     * @param materialProps 
     * @return ara::core::Result<deployment::IRuntimeObject::Sptr> 
     */
    virtual ara::core::Result<deployment::IRuntimeObject::Sptr>
    GetRuntimeKeyDeploymentManager(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialProps) const = 0;


    /**
     * @brief Compaitibility Checking APIs between object in keyslot
     * to the target crypto props
     * 
     * @param fromKeyslotId 
     * @param toProps 
     * @return ara::core::Result<bool> 
     */
    virtual ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(ksp::KeySlotId fromKeyslotId, 
                                   const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const = 0;
    
    /**
     * @brief Compaitibility Checking APIs between crypto object 
     * to the object in target keyslot
     * 
     * @param fromProps 
     * @param toKeyslotId 
     * @return ara::core::Result<bool> 
     */
    virtual ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                                   ksp::KeySlotId toKeyslotId) const = 0;
    /**
     * @brief Compaitibility Checking APIs between crypto objects
     * 
     * @param fromProps 
     * @param toProps 
     * @return ara::core::Result<bool> 
     */
    virtual ara::core::Result<bool>
    CheckCryptoDeploymentCompatibility(const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                                   const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps) const = 0;

    //Conversion APIs to be created later

};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
