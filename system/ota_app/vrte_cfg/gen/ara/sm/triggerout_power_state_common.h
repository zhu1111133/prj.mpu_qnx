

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
 * \\file  triggerout_power_state_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerOut_Power_State
 *
 */
#ifndef ARA_SM_TRIGGEROUT_POWER_STATE_H_INCLUDED
#define ARA_SM_TRIGGEROUT_POWER_STATE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "ara/sm/impl_type_powerstatetype.h"


namespace ara {
namespace sm {


class TriggerOut_Power_State
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.sm.TriggerOut_Power_State")};
        return identifier;
    }
};

} // namespace sm
} // namespace ara

#endif
