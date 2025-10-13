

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
 * \\file  calibration_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Calibration
 *
 */
#ifndef RB_ARADIAGGW_CALIBRATION_H_INCLUDED
#define RB_ARADIAGGW_CALIBRATION_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "rb/aradiaggw/impl_type_dignoserequest.h"
#include "rb/aradiaggw/impl_type_dignoseresponse.h"


namespace rb {
namespace aradiaggw {

/**
 * Definition of output structures for methods.
 */
/** Output structure for calibration. **/
using Outputcalibration = struct Outputcalibration {
	  rb::aradiaggw::DignoseResponse ret{};
	};

class Calibration
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.aradiaggw.Calibration")};
        return identifier;
    }
};

} // namespace aradiaggw
} // namespace rb

#endif
