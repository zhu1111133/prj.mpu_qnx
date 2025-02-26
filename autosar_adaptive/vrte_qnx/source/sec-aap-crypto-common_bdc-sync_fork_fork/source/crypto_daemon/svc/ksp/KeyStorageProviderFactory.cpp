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
#include "KeyStorageProviderFactory.hpp"

#include <functional>

#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/DeploymentManager.hpp"
#include "ksp/KeySlotManager.hpp"
#include "ksp/KeyStorageProvider.hpp"
#include "ksp/RuntimeKeyContainer.hpp"

#include "config/ConfigFactory.hpp"

#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace ksp
{
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] Used by KeyStorageProviderFactory, see #47101
KeyStorageProviderFactory::KeyStorageProviderFactory()
{
}

IKeyStorageProvider&
KeyStorageProviderFactory::GetKeyStorageProvider()
{
    static IDeploymentManager::Sptr pDeploymentManager{std::make_shared<DeploymentManager>()};
    static IRuntimeKeyContainer::Sptr pruntimKeyContainer{
        std::make_shared<RuntimeKeyContainer>(pDeploymentManager)};
    static IKeySlotManager::Sptr pkeySlotManager{
        std::make_shared<KeySlotManager>(pDeploymentManager, pruntimKeyContainer)};

    static auto keyStorageProvider = std::make_unique<KeyStorageProvider>(pruntimKeyContainer,
                                                                pkeySlotManager,
                                                                config::GetInstance());
    
    return *keyStorageProvider;
    
}

} // namespace ksp
} // namespace crypto
} // namespace svc
