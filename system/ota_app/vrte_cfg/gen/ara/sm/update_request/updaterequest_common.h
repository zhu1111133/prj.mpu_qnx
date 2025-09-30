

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
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_updaterequestresult.h"


namespace ara {
namespace sm {
namespace update_request {

/**
 * Definition of output structures for methods.
 */
/** Output structure for StopUpdateSession. **/
using OutputStopUpdateSession = struct OutputStopUpdateSession {
	  updateRequestResult stmerror{};
	};
/** Output structure for StartUpdateSession. **/
using OutputStartUpdateSession = struct OutputStartUpdateSession {
	  updateRequestResult stmerror{};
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
