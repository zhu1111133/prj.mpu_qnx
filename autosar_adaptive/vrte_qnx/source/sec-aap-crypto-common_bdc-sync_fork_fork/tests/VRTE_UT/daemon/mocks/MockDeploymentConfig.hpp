//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/DeploymentConfig.hpp"
#include <iostream>

using namespace ::testing;

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
using namespace svc::crypto;
using namespace ::testing;

class MockDeploymentConfig : public providers::DeploymentConfig  {
public:

    static MockDeploymentConfig* s_pMockDeploymentConfig;
    MockDeploymentConfig()
    {
        s_pMockDeploymentConfig = this;
    };
    virtual ~MockDeploymentConfig()
    {
        s_pMockDeploymentConfig = nullptr;
    };

    MOCK_METHOD(ksp::deployment::IPersistantKeyManager::Sptr,
                GetPersistantKeyStorageHandler,
                (ksp::KeyDeploymentType deploymentType),
                (const));

    MOCK_METHOD(bool,
                GetDeploymentCompatibility,
                (ksp::IKeyStorageProvider::CryptoObjectContainerProps fromItem,
                 ksp::IKeyStorageProvider::CryptoObjectContainerProps toItem),
                (const));

    MOCK_METHOD(ksp::deployment::IRuntimeObject::Sptr,
                GetRuntimeKeyStorageHandler,
                (ksp::KeyDeploymentType deploymentType),
                (const));
};

} // namespace test
} // namespace providers
} // namespace crypto
} // namespace svc
