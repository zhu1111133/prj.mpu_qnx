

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
 * \\file  drivemode_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for DriveMode
 *
 */
#ifndef RB_CAMERA_SERVICE_DRIVEMODE_H_INCLUDED
#define RB_CAMERA_SERVICE_DRIVEMODE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_airconditionmode.h"
#include "impl_type_brakepedalfeel.h"
#include "impl_type_drivemode_u8.h"
#include "impl_type_espmode.h"
#include "impl_type_failureremind.h"
#include "impl_type_propulsionmode.h"
#include "impl_type_steeringmode.h"
#include "impl_type_suspensiondamping.h"
#include "impl_type_suspensionheight.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for getDriveModetStatus. **/
using OutputgetDriveModetStatus = struct OutputgetDriveModetStatus {
	  DriveMode_u8 ret{};
	};
/** Output structure for getFailureRemind. **/
using OutputgetFailureRemind = struct OutputgetFailureRemind {
	  FailureRemind ret{};
	};
/** Output structure for getPropulsionMode. **/
using OutputgetPropulsionMode = struct OutputgetPropulsionMode {
	  PropulsionMode ret{};
	};
/** Output structure for getSteeringModeMode. **/
using OutputgetSteeringModeMode = struct OutputgetSteeringModeMode {
	  SteeringMode ret{};
	};
/** Output structure for getSuspensionDamping. **/
using OutputgetSuspensionDamping = struct OutputgetSuspensionDamping {
	  SuspensionDamping ret{};
	};
/** Output structure for getSuspensionHeight. **/
using OutputgetSuspensionHeight = struct OutputgetSuspensionHeight {
	  SuspensionHeight ret{};
	};
/** Output structure for getESPMode. **/
using OutputgetESPMode = struct OutputgetESPMode {
	  ESPMode ret{};
	};
/** Output structure for getAirconditionMode. **/
using OutputgetAirconditionMode = struct OutputgetAirconditionMode {
	  AirconditionMode ret{};
	};
/** Output structure for getBrakePedalFeelMode. **/
using OutputgetBrakePedalFeelMode = struct OutputgetBrakePedalFeelMode {
	  BrakePedalFeel ret{};
	};

class DriveMode
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.DriveMode")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
