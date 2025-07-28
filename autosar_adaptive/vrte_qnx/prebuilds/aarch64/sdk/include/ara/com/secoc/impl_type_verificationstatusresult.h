#ifndef IMPL_TYPE_ARA_COM_SECOC_VERIFICATIONSTATUSRESULT_H
#define IMPL_TYPE_ARA_COM_SECOC_VERIFICATIONSTATUSRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/com/secoc/impl_type_verificationstatusresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace com {
        namespace secoc {
            using VerificationStatusResult = enum class VerificationStatusResult:uint8_t {
                                                kSecOcVerificationSuccess = 0x00U, 
                                                kSecOcVerificationFailure = 0x01U, 
                                                kSecOcFreshnessFailure = 0x02U, 
                                                kSecOcAuthenticationBuildFailure = 0x03U, 
                                                kSecOcNoVerification = 0x04U, 
                                                kSecOcVerificationFailureOverwritten = 0x05U
                                              };
        }
    }
}

#endif

