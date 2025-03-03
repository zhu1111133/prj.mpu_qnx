//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file     KeyStorageProviderMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _KEYSTORAGEPROVIDERMOCK_HPP_
#define _KEYSTORAGEPROVIDERMOCK_HPP_

#include "ara/crypto/keys/key_storage_provider.h"

#include <gtest/gtest.h>	//This is a standard header file required to utilize gmock features.
#include <gmock/gmock.h>	//This is a standard header file required to utilize gtest features.

using namespace ara::crypto::keys;
namespace ara
{
namespace crypto
{
namespace keys
{

/// @cond INTERNAL

class KeyStorageProviderMock : public KeyStorageProvider
//class KeyStorageProviderMock
{
public:
	/*static KeyStorageProviderMock * mockKspPtr;
	KeyStorageProviderMock(){mockKspPtr =this;}
	~KeyStorageProviderMock(){mockKspPtr =nullptr;}*/

    MOCK_METHOD(core::Result<KeySlot::Uptr>, LoadKeySlot, (core::InstanceSpecifier&, FunctionalCluster), (noexcept, override));

	MOCK_METHOD(ara::core::Result<KeySlot::Uptr>, LoadKeySlot, (ara::core::InstanceSpecifier& iSpecify), (noexcept, override));

	ara::core::Result<TransactionId> BeginTransaction(const TransactionScope& targetSlots) noexcept
	{
		(void)targetSlots;
		return ara::core::Result<TransactionId>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> CommitTransaction(TransactionId id) noexcept
	{
		(void)id;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> RollbackTransaction(TransactionId id) noexcept
	{
		(void)id;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> UnsubscribeObserver(KeySlot& slot) noexcept
	{
		(void)slot;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	UpdatesObserver::Uptr RegisterObserver(UpdatesObserver::Uptr observer = nullptr) noexcept
	{
		(void)observer;
		return nullptr;
	}

	UpdatesObserver::Uptr GetRegisteredObserver() const noexcept
	{
		return nullptr;
	}
};

/*KeyStorageProviderMock * KeyStorageProviderMock::mockKspPtr = nullptr;

ara::core::Result<KeySlot::Uptr> LoadKeySlot(ara::core::InstanceSpecifier& iSpecify) noexcept
{
	return KeyStorageProviderMock::mockKspPtr->LoadKeySlot(iSpecify);
}
*/

/// @endcond

}
}
}
#endif /*_KEYSTORAGEPROVIDERMOCK_HPP_*/
