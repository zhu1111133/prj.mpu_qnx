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
/// @file      SecOCMACMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _SECOCMACMOCK_HPP_
#define _SECOCMACMOCK_HPP_

#include <secoc/SecOC.hpp>
#include <secoc/secoc.h>

#include <gmock/gmock.h> //This is a standard header file required to utilize gmock features.
#include <secoc/ISecOCMAC.hpp>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

/// @cond INTERNAL

class SecOCMacMock : public ISecOCMac
{
public:
  static SecOCMacMock* s_pSecOCMacMock;

  SecOCMacMock()
  {
    s_pSecOCMacMock = this;
    mocked_boolval = true;
  };
  ~SecOCMacMock()
  {
    s_pSecOCMacMock = nullptr;
  };
  MOCK_METHOD2(SecOCVerifyMAC,
               ara::com::secoc::VerificationStatusResult(ara::core::Span<uint8_t> pAuthExpected,
                                                         ara::core::Span<uint8_t> pDataToAuthenticator));

  MOCK_METHOD2(SecOCGenerateMAC,
               ara::com::secoc::VerificationStatusResult(ara::core::Span<uint8_t> authenticMsg,
                                                         ara::core::Span<uint8_t> securedMsg));

  
  operator bool() const override
  {
    return mocked_boolval;
  }

  void SetMockedBoolOperator(bool setval)
  {
    mocked_boolval = setval;
  }
  bool GetMockedBoolOperator()
  {
    return mocked_boolval;
  }

private:
  bool mocked_boolval = true;
};

/// @endcond

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
#endif /* _SECOCMACMOCK_HPP_ */
