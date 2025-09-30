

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
 * \\file  shadowmodelogtransfer_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for shadowmodelogtransfer
 *
 */
#ifndef SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_H_INCLUDED
#define SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"


namespace shadow {
namespace mode {
namespace log {

/**
 * Definition of output structures for methods.
 */
/** Output structure for getShadowLogInfo. **/
using OutputgetShadowLogInfo = struct OutputgetShadowLogInfo {
	  string data{};
	};

class Shadowmodelogtransfer
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("shadow.mode.log.shadowmodelogtransfer")};
        return identifier;
    }
};

} // namespace log
} // namespace mode
} // namespace shadow

#endif
