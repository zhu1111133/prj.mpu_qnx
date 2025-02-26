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
#ifndef _MEASSAGEAUTHNCODECTXCMOCK_HPP_
#define _MEASSAGEAUTHNCODECTXCMOCK_HPP_

#include "ara/crypto/cryp/message_authn_code_ctx.h"
#include "ara/crypto/common/base_id_types.h"

#include <gtest/gtest.h>	//This is a standard header file required to utilize gmock features.
#include <gmock/gmock.h>	//This is a standard header file required to utilize gtest features.


using namespace ara::crypto::cryp;
using namespace ara::crypto;

/// @cond INTERNAL

class MessageAuthnCodeCtxMock :  public MessageAuthnCodeCtx
{
	private :
	bool override__digestRet = false;

public:
	MOCK_METHOD2(SetKeyMock,ara::core::Result<void>(const ara::crypto::cryp::SymmetricKey& key,ara::crypto::CryptoTransform transform ));
	MOCK_METHOD1(StartMock,ara::core::Result<void>(ReadOnlyMemRegion iv));
	MOCK_METHOD1(UpdateMock,ara::core::Result<void> (ReadOnlyMemRegion in));
	MOCK_METHOD1(FinishMock,ara::core::Result<Signature::Uptrc> (bool makeSignatureObject));
	MOCK_CONST_METHOD1(GetDigestMock,ara::core::Result<ara::core::Vector<ara::core::Byte>>(std::size_t offset)) ;
	MOCK_CONST_METHOD0(MyProviderMock,ara::crypto::cryp::CryptoProvider& ()) ;

    MOCK_METHOD(ara::core::Result<std::size_t>,
                Generate,
                (ReadOnlyMemRegion dataIn,
                 std::size_t truncationLength,
                 ReadWriteMemRegion out,
                 ara::core::Optional<ReadOnlyMemRegion> iv),
                (noexcept, override));

    MOCK_METHOD(ara::core::Result<bool>,
                Verify,
                (ReadOnlyMemRegion dataIn,
                 std::size_t truncationLength,
                 ReadOnlyMemRegion expectedMAC,
                 ara::core::Optional<ReadOnlyMemRegion> iv),
                (noexcept, override));

    ara::core::Result<void> SetKey(const ara::crypto::cryp::SymmetricKey& key,
			ara::crypto::CryptoTransform transform = ara::crypto::CryptoTransform::kMacGenerate) noexcept
	{
		return SetKeyMock(key,transform);
	}

	/*Below functions defined with dummy implementation to avoid error while creating object of MessageAuthnCodeCtxMock -
	 * invalid new-expression of abstract class type 'bosch::vrte::sec::secoc::MessageAuthnCodeCtxMock'
	 * dummy returns given to avoid compiler warnings
	 * */
	ara::crypto::cryp::CryptoProvider& MyProvider() const noexcept
	{
		return MyProviderMock();
	}

	DigestService::Uptr GetDigestService() const noexcept
	{
		return nullptr;
	}

	ara::core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept
	{
		return StartMock(iv);
	}
	ara::core::Result<void> Start(const SecretSeed& iv) noexcept
	{
		(void)iv;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> Update(const RestrictedUseObject& in) noexcept
	{
		(void)in;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> Update(ReadOnlyMemRegion in) noexcept
	{
		return UpdateMock(in);
	}

	ara::core::Result<void> Update(std::uint8_t in) noexcept
	{
		(void)in;
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}
	ara::core::Result<Signature::Uptrc> Finish(bool makeSignatureObject = false) noexcept
	{
		return  FinishMock(makeSignatureObject);
	}

    ara::core::Result<ara::core::Vector<ara::core::Byte>> GetDigest(std::size_t offset = 0) const noexcept
        {
          if (!override__digestRet)
          {
            return GetDigestMock(offset);
          }
          else
          {
            (void)GetDigestMock(offset);
            return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(ara::crypto::CryptoErrc::kProcessingNotFinished);
          }
    }
        ara::core::Result<bool> Check(const Signature& expected) const noexcept
	{
		(void)expected;
		return ara::core::Result<bool>::FromError(CryptoErrc::kUnsupported);
	}

	ara::core::Result<void> Reset() noexcept
	{
		return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
	}

	CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept
	{
		return nullptr;
	}

	bool IsInitialized() const noexcept
	{
		return false;
	}

       void SetDigestReturn()
        {
			override__digestRet = true;

        }
};

/// @endcond

#endif /*_MEASSAGEAUTHNCODECTXCMOCK_HPP_*/
