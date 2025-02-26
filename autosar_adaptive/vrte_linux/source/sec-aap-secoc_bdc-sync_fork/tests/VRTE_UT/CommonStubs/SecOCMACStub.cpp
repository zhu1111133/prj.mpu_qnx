//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      SecOCMACStub.cpp
/// @brief	   Stub file for SecOCMAC class
/// @author    VRTE security team
/// @copyright 2021
///

#include "SecOCMACMock.hpp"
#include "secoc/ISecOCUtils.hpp"
#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.
#include <memory>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

SecOCMacMock* SecOCMacMock::s_pSecOCMacMock = nullptr; // required

SecOCMac::SecOCMac(SecOCCryptoCfg& secocCryptoCfg, std::shared_ptr<ISecOCUtils> utilptr):
    mLogger{sec::logging::SecOCLogger::GetLogger(ara::log::LogLevel::kDebug)}
{
}

ara::com::secoc::VerificationStatusResult
SecOCMac::SecOCVerifyMAC(ara::core::Span<uint8_t> pAuthExpected,
                         ara::core::Span<uint8_t> pDataToAuthenticator)
{
    return SecOCMacMock::s_pSecOCMacMock->SecOCVerifyMAC(pAuthExpected, pDataToAuthenticator);
}

ara::com::secoc::VerificationStatusResult
SecOCMac::SecOCGenerateMAC(ara::core::Span<uint8_t> authenticMsg,
                           ara::core::Span<uint8_t> securedMsg)
{
    return SecOCMacMock::s_pSecOCMacMock->SecOCGenerateMAC(authenticMsg, securedMsg);
}

SecOCMac::operator bool() const
{
    return SecOCMacMock::s_pSecOCMacMock->GetMockedBoolOperator();
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
