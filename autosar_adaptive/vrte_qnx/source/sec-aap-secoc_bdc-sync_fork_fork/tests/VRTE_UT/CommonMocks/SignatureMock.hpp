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
/// @file      MessageAuthenticationCodeCtxcMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _SIGNATUREMOCK_HPP_
#define _SIGNATUREMOCK_HPP_

#include "ara/crypto/cryp/cryobj/signature.h"


#include <gtest/gtest.h>	//This is a standard header file required to utilize gmock features.
#include <gmock/gmock.h>	//This is a standard header file required to utilize gtest features.

//using namespace ara::crypto::cryp;



using namespace ara::crypto::cryp;
using namespace ara::crypto;

/// @cond INTERNAL

class SignatureMock :  public Signature
{
public:

	CryptoPrimitiveId::AlgId GetHashAlgId() const noexcept
	{
		return kAlgIdAny;
	}

	std::size_t GetRequiredHashSize() const noexcept
	{
		return 0;
	}

	CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept
	{
		return nullptr;
	}

	bool IsSession() const noexcept
	{
		return false;
	}

	bool IsExportable() const noexcept
	{
		return false;
	}

	COIdentifier GetObjectId() const noexcept
	{
		return {};
	}

	COIdentifier HasDependence() const noexcept
	{
		return {};
	}

	std::size_t GetPayloadSize() const noexcept
	{
		return 0;
	}

	ara::core::Result<void> Save(IOInterface& container) const noexcept
	{
		(void)container;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<ara::core::Vector<ara::core::Byte>>
	ExportPublicly(FormatId formatId = kFormatDefault) const noexcept
	{
		(void)formatId;
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(CryptoErrc::kUnsupported);
	}


};

/// @endcond

#endif /*_SIGNATUREMOCK_HPP_*/
