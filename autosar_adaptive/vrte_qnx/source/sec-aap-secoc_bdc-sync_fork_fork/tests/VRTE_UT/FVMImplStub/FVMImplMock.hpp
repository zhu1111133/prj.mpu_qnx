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
/// @file      FVMImplMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///

#ifndef _FVMIMPLMOCK_HPP_
#define _FVMIMPLMOCK_HPP_

#include <gmock/gmock.h>
#include "fvm/FVMImpl.hpp"

using namespace ara::com::secoc;

namespace ara
{
namespace com
{
namespace secoc
{

/// @cond INTERNAL

class FVMImplMock
{
public:
	static FVMImplMock* s_pFvmImplMock;
	using Uptr = std::unique_ptr<FVMImpl>;

	FVMImplMock()
	  {
	      s_pFvmImplMock = this;
	  }
	 virtual ~FVMImplMock() {
	      s_pFvmImplMock = nullptr;
	  }

	  MOCK_CONST_METHOD0(Initialize, ara::core::Result<void>());
	  MOCK_CONST_METHOD1(GetTxFreshness, ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc>(std::uint16_t freshnessValueId));
	  MOCK_CONST_METHOD3(GetRxFreshness, ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc>(std::uint16_t freshnessValueId, const ara::com::secoc::FVContainer& txFreshnessValue, std::uint16_t authVerifyAttempts));
	  MOCK_CONST_METHOD2(SetVerificationStatus, ara::core::Result<void>(std::uint16_t freshnessValueId, bosch::vrte::sec::secoc::SecOcStatusResult SecOCVerificationStatusResult));
};

/// @endcond

}
}
}
#endif /* End of _FVMIMPLMOCK_HPP_ */
