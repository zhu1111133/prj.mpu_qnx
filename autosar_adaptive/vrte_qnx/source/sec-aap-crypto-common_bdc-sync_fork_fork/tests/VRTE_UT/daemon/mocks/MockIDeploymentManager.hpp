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

#ifndef DAEMON_MOCKS_MOCKDeploymentMANAGER_HPP
#define DAEMON_MOCKS_MOCKDeploymentMANAGER_HPP

#include <gmock/gmock.h>

#include "ksp/IDeploymentManager.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"
#include "AraCoreResultHelper.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace test
{
using namespace ::testing;

class MockIDeploymentManager : public ksp::IDeploymentManager
{
public:
	using Sptr = std::shared_ptr<IDeploymentManager>;
	uint8_t *retVal = new uint8_t();
	MockIDeploymentManager()
    {
        // set default return values
		ON_CALL(*this, GetPersistentKeyDeploymentManager).WillByDefault(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
		ON_CALL(*this, GetRuntimeKeyDeploymentManager).WillByDefault(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
		/*
		ON_CALL(*this, CheckCryptoDeploymentCompatibility(A<ksp::KeySlotId>, _)).
		WillByDefault(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
		ON_CALL(*this, CheckCryptoDeploymentCompatibility(ksp::IKeyStorageProvider::CryptoObjectContainerProps , ksp::KeySlotId)).
		WillByDefault(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
		ON_CALL(*this, CheckCryptoDeploymentCompatibility(ksp::IKeyStorageProvider::CryptoObjectContainerProps , ksp::IKeyStorageProvider::CryptoObjectContainerProps)).
		WillByDefault(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported)); */
    }

	virtual ~MockIDeploymentManager();
	
    MOCK_METHOD(ara::core::Result<deployment::IPersistantKeyManager::Sptr>,
    			GetPersistentKeyDeploymentManager, (ksp::KeySlotId keyslotId), (const));

    MOCK_METHOD(ara::core::Result<deployment::IRuntimeObject::Sptr>,
                GetRuntimeKeyDeploymentManager,
                (const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialProps),
                (const));

    MOCK_METHOD(ara::core::Result<bool>,
                CheckCryptoDeploymentCompatibility,
                (ksp::KeySlotId fromKeyslotId,
                 const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps),
                (const));

    MOCK_METHOD(ara::core::Result<bool>,
                CheckCryptoDeploymentCompatibility,
                (const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                 ksp::KeySlotId toKeyslotId),
                (const));

    MOCK_METHOD(ara::core::Result<bool>,
                CheckCryptoDeploymentCompatibility,
                (const ksp::IKeyStorageProvider::CryptoObjectContainerProps& fromProps,
                 const ksp::IKeyStorageProvider::CryptoObjectContainerProps& toProps),
                (const));
};

MockIDeploymentManager::~MockIDeploymentManager()
{
	delete retVal;
}

} // namespace test
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif //end of DAEMON_MOCKS_MOCKDeploymentMANAGER_HPP
