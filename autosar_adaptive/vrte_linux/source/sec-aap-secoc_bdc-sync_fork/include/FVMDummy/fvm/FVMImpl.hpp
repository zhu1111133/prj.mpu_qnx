/// @file FVMImpl.hpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef BOSCH_FVM_DUMMY_IMPL_HPP
#define BOSCH_FVM_DUMMY_IMPL_HPP

#include <ara/com/secoc/fvm.h>
#include "logging/SecOCLogger.hpp"

namespace ara
{
namespace com
{
namespace secoc
{

using SecOCLogger = bosch::vrte::sec::logging::SecOCLogger;

class FVMImpl
{
public:   
  /// @brief This method is used by the SecOC to obtain the current freshness value. 
  ///
  /// @param SecOCFreshnessValueID the identifier of the freshness value.
  /// @param SecOCTruncatedFreshnessValue the freshness value container with the values from the 
  ///        received Secured I-PDU/ message
  /// @param SecOCAuthVerifyAttempts the number of authentication verify attempts of this I-PDU/message 
  ///        since the last reception. The value is 0 for the first attempt and incremented on every 
  ///        unsuccessful verification attempt.
  ///
  /// @return freshness value container that holds the freshness value to be used for the calculation 
  ///         of the the authenticator by the SecOC or recoverable error.
  ////
  /// @note synchronous, reentrant
  ///
  /// @traceid{SWS_CM_11288}@tracestatus{draft}
  /// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  
  ara::core::Result<FVContainer, SecOcFvmErrc>  GetRxFreshness(std::uint16_t SecOCFreshnessValueID, 
                                              const FVContainer& SecOCTruncatedFreshnessValue, 
                                              std::uint16_t SecOCAuthVerifyAttempts) noexcept;
        
  /// @brief This method is used by the SecOC to obtain the current freshness value 
  ///
  /// @param SecOCFreshnessValueID the identifier of the freshness value.
  ///
  /// @return freshness value container that holds the freshness value to be used for the calculation 
  ///         of the authenticator by the SecOC or recoverable error.
  ////
  /// @note synchronous, reentrant
  ///
  /// @traceid{SWS_CM_11289}@tracestatus{draft}
  /// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  
  ara::core::Result<FVContainer, SecOcFvmErrc> GetTxFreshness(std::uint16_t SecOCFreshnessValueID) noexcept; 	

  /// @brief This method initializes FVM plugin implementation. 
  ///
  /// @param No parameters
  ///
  /// @return  no return value in case of success, kFVInitializeFailed otherwise.
  /// 
  /// @note synchronous, non-reentrant
  ///
  /// @traceid{SWS_CM_11290}@tracestatus{draft}
  /// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004} 
  ara::core::Result<void> Initialize() noexcept;

  // Deviation from AR: Added required API
  ara::core::Result<void> SetVerificationStatus(
      std::uint16_t SecOCFreshnessValueID, 
      VerificationStatusResult SecOCVerificationStatusResult) noexcept;


private:
  uint8_t mAttempts = 0U;
  SecOCLogger& mLogger = SecOCLogger::GetLogger();
};

} // namespace secoc
} // namespace com
} // namespace ara

#endif
