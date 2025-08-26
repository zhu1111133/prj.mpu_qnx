// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

/// @file
/// @brief Adaptive Autosar Crypto Stack. Cryptographic API. CryptoObject interface definition.

#ifndef ARA_COM_SECOC_FVM_H_
#define ARA_COM_SECOC_FVM_H_

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/

#include <cstdint>
#include <cstddef>
#include <cstring>

#include "ara/core/span.h"
#include "ara/core/vector.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/result.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"
#include "ara/com/secoc/fvm_error_domain.h"

#include "secoc/secoc.h"

// AUTOSAR Adaptive Platform namespace.
namespace ara
{
// COM namespace
namespace com
{
// SecOC namespace    
namespace secoc
{


/// @struct FVContainer
///
/// @brief A freshness value container to hold the length of freshness value in bits
/// and the freshness value itself as an ara::core::Vector
/// @traceid{SWS_CM_11286}@tracestatus{draft}
/// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  
struct FVContainer
{
    /// @brief length in bits of the freshness value passed in FVContainer
	/// @traceid{SWS_CM_11344}@tracestatus{draft}
	/// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  

    std::uint64_t   length;
    /// @brief vector of bytes containing the freshness value
    /// @note depends if the container is used as an input or returning value by the method
    /// it will contain either the full freshness or truncated values
	/// @traceid{SWS_CM_11345}@tracestatus{draft}
	/// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  

	ara::core::Vector<std::uint8_t> value;
};


//- @interface FVM
///
/// @brief A freshness value management interface to be implmented by the OEM/stack vendor 
/// @note To be used by the freshness value management library implementer either OEM or 
///       stack vendor. The class will have a single instance in the CM.
/// @traceid{SWS_CM_11287}@tracestatus{draft}
/// @uptrace{RS_SEC_04001, RS_SEC_04002, RS_SEC_04003, RS_SEC_04004}  
class FVM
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
};

}  // namespace secoc
}  // namespace com
}  // namespace ara

#endif  // ARA_COM_SECOC_FVM_H_
