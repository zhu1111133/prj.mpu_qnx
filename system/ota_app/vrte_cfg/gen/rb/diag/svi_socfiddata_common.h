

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
 * \\file  svi_socfiddata_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_SocFidData
 *
 */
#ifndef RB_DIAG_SVI_SOCFIDDATA_H_INCLUDED
#define RB_DIAG_SVI_SOCFIDDATA_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_eplstatus_type.h"
#include "impl_type_retvaluetype.h"
#include "impl_type_reactionidlistitem.h"


namespace rb {
namespace diag {

/**
 * Definition of output structures for methods.
 */
/** Output structure for setEplStatus. **/
using OutputsetEplStatus = struct OutputsetEplStatus {
	  retValuetype ret{};
	};

class Svi_SocFidData
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.diag.Svi_SocFidData")};
        return identifier;
    }
};

} // namespace diag
} // namespace rb

#endif
