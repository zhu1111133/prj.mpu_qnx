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
 * \\file  triggerinout_sysmoderequest_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerInOut_SysModeRequest
 *
 */
#ifndef ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_H_INCLUDED
#define ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "ara/sm/impl_type_sysmodetype.h"
#include "ara/sm/impl_type_sysmodeinfo.h"




namespace ara {
namespace sm {
namespace sysmode_request {


class TriggerInOut_SysModeRequest
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/sm/sysmode_request/TriggerInOut_SysModeRequest");
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "0.0";
        return version;
    }        

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 0;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace sysmode_request
} // namespace sm
} // namespace ara

#endif
