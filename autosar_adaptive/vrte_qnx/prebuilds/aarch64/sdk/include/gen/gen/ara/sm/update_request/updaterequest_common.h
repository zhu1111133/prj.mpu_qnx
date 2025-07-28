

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
 * \\file  updaterequest_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for UpdateRequest
 *
 */
#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_H_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "ara/sm/impl_type_stmstatemanagementerrortype.h"
#include "ara/sm/impl_type_functiongrouplist.h"

// Include directories for known error domains
#include "ara/sm/statemanagementerrors_error_domain.hpp"

namespace ara {
namespace sm {
namespace update_request {

/**
 * Definition of output structures for methods.
 */
/** Output structure for ResetMachine. **/
using OutputResetMachine = struct OutputResetMachine {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};
/** Output structure for StopUpdateSession. **/
using OutputStopUpdateSession = struct OutputStopUpdateSession {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};
/** Output structure for RequestUpdateSession. **/
using OutputRequestUpdateSession = struct OutputRequestUpdateSession {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};
/** Output structure for PrepareUpdate. **/
using OutputPrepareUpdate = struct OutputPrepareUpdate {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};
/** Output structure for VerifyUpdate. **/
using OutputVerifyUpdate = struct OutputVerifyUpdate {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};
/** Output structure for PrepareRollback. **/
using OutputPrepareRollback = struct OutputPrepareRollback {
	  ara::sm::stmStateManagementErrorType stmerror{};
	};

class UpdateRequest
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.sm.update_request.UpdateRequest")};
        return identifier;
    }
};

} // namespace update_request
} // namespace sm
} // namespace ara

#endif
