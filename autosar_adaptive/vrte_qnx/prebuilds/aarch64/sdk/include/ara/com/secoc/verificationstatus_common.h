

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  verificationstatus_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VerificationStatus
 *
 */
#ifndef ARA_COM_SECOC_VERIFICATIONSTATUS_H_INCLUDED
#define ARA_COM_SECOC_VERIFICATIONSTATUS_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "ara/com/secoc/impl_type_verificationstatuscontainer.h"


namespace ara {
namespace com {
namespace secoc {


class VerificationStatus
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.com.secoc.VerificationStatus")};
        return identifier;
    }
};

} // namespace secoc
} // namespace com
} // namespace ara

#endif
