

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
 * \\file  triggerinout_vmstate_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerInOut_VmState
 *
 */
#ifndef ARA_SM_TRIGGERINOUT_VMSTATE_H_INCLUDED
#define ARA_SM_TRIGGERINOUT_VMSTATE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "ara/sm/impl_type_vmclientreporttype.h"
#include "ara/sm/impl_type_vmstatetype.h"
#include "ara/sm/impl_type_vmservernotifydata.h"


namespace ara {
namespace sm {

/**
 * Definition of output structures for methods.
 */
/** Output structure for registVMClient. **/
using OutputregistVMClient = void;
/** Output structure for reportVMClientState. **/
using OutputreportVMClientState = void;
/** Output structure for getVMState. **/
using OutputgetVMState = struct OutputgetVMState {
	  ara::sm::VMStateType cur_vm_state{};
	};

class TriggerInOut_VmState
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.sm.TriggerInOut_VmState")};
        return identifier;
    }
};

} // namespace sm
} // namespace ara

#endif
