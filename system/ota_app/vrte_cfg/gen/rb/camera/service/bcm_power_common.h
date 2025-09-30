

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
 * \\file  bcm_power_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for BCM_Power
 *
 */
#ifndef RB_CAMERA_SERVICE_BCM_POWER_H_INCLUDED
#define RB_CAMERA_SERVICE_BCM_POWER_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_faultstatus.h"
#include "impl_type_powerenable.h"
#include "impl_type_powermode.h"
#include "impl_type_powerstatus.h"
#include "impl_type_returncode.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for setEna. **/
using OutputsetEna = struct OutputsetEna {
	  ReturnCode ret{};
	};
/** Output structure for getFltSt. **/
using OutputgetFltSt = struct OutputgetFltSt {
	  Faultstatus ret{};
	};
/** Output structure for getPwrSts. **/
using OutputgetPwrSts = struct OutputgetPwrSts {
	  PowerStatus ret{};
	};
/** Output structure for setPowerMode. **/
using OutputsetPowerMode = struct OutputsetPowerMode {
	  ReturnCode ret{};
	};
/** Output structure for getPowerMode. **/
using OutputgetPowerMode = struct OutputgetPowerMode {
	  PowerMode ret{};
	};

class BCM_Power
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.BCM_Power")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
