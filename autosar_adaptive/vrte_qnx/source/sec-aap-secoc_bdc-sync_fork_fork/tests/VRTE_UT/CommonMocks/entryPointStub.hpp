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
/// @file     entryPointStub.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#include "ara/crypto/common/entry_point.h"

#include <gtest/gtest.h>	//This is a standard header file required to utilize gmock features.
#include <gmock/gmock.h>	//This is a standard header file required to utilize gtest features.

#include "KeyStorageProviderMock.hpp"
#include "CryptoProviderMock.hpp"


namespace ara
{

namespace crypto
{

/// @cond INTERNAL

class LoadCryptoProviderMock
{
public:

	static LoadCryptoProviderMock * mockPtr;
	LoadCryptoProviderMock(){mockPtr = this;}
	~LoadCryptoProviderMock(){mockPtr = nullptr;}
	MOCK_METHOD1(LoadCryptoProvider,ara::crypto::cryp::CryptoProvider::Uptr (const core::InstanceSpecifier& iSpecify));
};

LoadCryptoProviderMock * LoadCryptoProviderMock::mockPtr =nullptr;
cryp::CryptoProvider::Uptr LoadCryptoProvider(const core::InstanceSpecifier& iSpecify) noexcept
{

	return std::move(LoadCryptoProviderMock::mockPtr->LoadCryptoProvider(iSpecify));
	//return std::unique_ptr<CryptoProviderMock>(new CryptoProviderMock());
}

/******************************************/

class LoadKeyStorageProviderMock
{
public:

	static LoadKeyStorageProviderMock * mockKSPPtr;
	LoadKeyStorageProviderMock(){mockKSPPtr = this;}
	~LoadKeyStorageProviderMock(){mockKSPPtr = nullptr;}
	MOCK_METHOD0(LoadKeyStorageProvider,keys::KeyStorageProvider::Uptr ());
};

LoadKeyStorageProviderMock * LoadKeyStorageProviderMock::mockKSPPtr =nullptr;


keys::KeyStorageProvider::Uptr LoadKeyStorageProvider() noexcept
{

   return std::move(LoadKeyStorageProviderMock::mockKSPPtr->LoadKeyStorageProvider());
	//keys::KeyStorageProvider::Uptr keyPtr = std::make_unique<KeyStorageProviderMock>();
	//return keyPtr;
	// return std::unique_ptr<KeyStorageProviderMock>(new KeyStorageProviderMock());
}

/// @endcond

} // namespace crypto
} // namespace ara
