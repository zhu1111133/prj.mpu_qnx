

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  verificationstatusconfigurationbyfreshnessid_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VerificationStatusConfigurationByFreshnessId
 *
 */
#ifndef ARA_COM_SECOC_VERIFICATIONSTATUSCONFIGURATIONBYFRESHNESSID_H_INCLUDED
#define ARA_COM_SECOC_VERIFICATIONSTATUSCONFIGURATIONBYFRESHNESSID_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "ara/com/secoc/impl_type_overridestatus.h"


namespace ara {
namespace com {
namespace secoc {

/**
 * Definition of output structures for methods.
 */
/** Output structure for VerifyStatusOverride. **/
using OutputVerifyStatusOverride = void;

class VerificationStatusConfigurationByFreshnessId
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.com.secoc.VerificationStatusConfigurationByFreshnessId")};
        return identifier;
    }
};

} // namespace secoc
} // namespace com
} // namespace ara

#endif
