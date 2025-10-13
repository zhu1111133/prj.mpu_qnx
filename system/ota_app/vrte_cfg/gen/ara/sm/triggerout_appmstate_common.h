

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
 * \\file  triggerout_appmstate_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerOut_AppMState
 *
 */
#ifndef ARA_SM_TRIGGEROUT_APPMSTATE_H_INCLUDED
#define ARA_SM_TRIGGEROUT_APPMSTATE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"
#include "ara/sm/impl_type_appmstatetype.h"
#include "ara/sm/impl_type_clientreporttype.h"
#include "ara/sm/impl_type_appmnotifydata.h"


namespace ara {
namespace sm {

/**
 * Definition of output structures for methods.
 */
/** Output structure for reportClientState. **/
using OutputreportClientState = void;
/** Output structure for getAppMState. **/
using OutputgetAppMState = struct OutputgetAppMState {
	  ara::sm::AppMStateType appm_state{};
	};

class TriggerOut_AppMState
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.sm.TriggerOut_AppMState")};
        return identifier;
    }
};

} // namespace sm
} // namespace ara

#endif
