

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
 * \\file  triggerin_diag_reset_request_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerIn_Diag_Reset_Request
 *
 */
#ifndef ARA_SM_TRIGGERIN_DIAG_RESET_REQUEST_H_INCLUDED
#define ARA_SM_TRIGGERIN_DIAG_RESET_REQUEST_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "ara/sm/impl_type_diagresettype.h"
#include "ara/sm/impl_type_retvaluetype.h"


namespace ara {
namespace sm {

/**
 * Definition of output structures for methods.
 */
/** Output structure for DiagResetRequest. **/
using OutputDiagResetRequest = struct OutputDiagResetRequest {
	  ara::sm::retValuetype retVal{};
	};

class TriggerIn_Diag_Reset_Request
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.sm.TriggerIn_Diag_Reset_Request")};
        return identifier;
    }
};

} // namespace sm
} // namespace ara

#endif
