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
/// @file      SecOCUtilsMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///

#ifndef TESTS_VRTE_UT_COMMONMOCKS_SECOCUTILSMOCK
#define TESTS_VRTE_UT_COMMONMOCKS_SECOCUTILSMOCK

#include "secoc/ISecOCUtils.hpp"
#include "secoc/SecOC.hpp"
#include "secoc/secoc.h"
#include <gmock/gmock.h> //This is a standard header file required to utilize gmock features.
#include <unordered_map>
namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

/// @cond INTERNAL

class SecocUtilsMock : public ISecOCUtils
{
public:
  SecocUtilsMock()
  {
    // set default return values
    ON_CALL(*this, CheckMsgDataId)
        .WillByDefault(testing::Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));

    ON_CALL(*this, freshnessLengthInMsg).WillByDefault(testing::Return(uint16_t(0)));

    ON_CALL(*this, SearchId)
        .WillByDefault(testing::Return(ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess));

    ON_CALL(*this, authenticationLengthInMsg).WillByDefault(testing::Return(uint16_t(0)));
  }
  ~SecocUtilsMock(){};
  MOCK_METHOD2(CheckMsgDataId,
               ara::com::secoc::VerificationStatusResult(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap,
                                                         uint16_t                                             dataID));
  MOCK_METHOD2(freshnessLengthInMsg,
               uint16_t(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap, uint16_t dataID));
  MOCK_METHOD2(SearchId,
               ara::com::secoc::VerificationStatusResult(uint16_t                                             dataID,
                                                         std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap));
  MOCK_METHOD2(authenticationLengthInMsg,
               uint16_t(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap, uint16_t dataID));
};

/// @endcond

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /* TESTS_VRTE_UT_COMMONMOCKS_SECOCUTILSMOCK */
