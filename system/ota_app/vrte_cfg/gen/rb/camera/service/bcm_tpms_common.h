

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
 * \\file  bcm_tpms_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for BCM_TPMS
 *
 */
#ifndef RB_CAMERA_SERVICE_BCM_TPMS_H_INCLUDED
#define RB_CAMERA_SERVICE_BCM_TPMS_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_tpms_preval.h"
#include "impl_type_tpms_syserr.h"
#include "impl_type_tpms_temval.h"
#include "impl_type_tpms_testmodests.h"
#include "impl_type_tpms_warncan_e.h"
#include "impl_type_tpms_warnlampsts.h"
#include "impl_type_tpms_warn_s.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for getSysErr. **/
using OutputgetSysErr = struct OutputgetSysErr {
	  TPMS_SysErr ret{};
	};
/** Output structure for getWarnLampSts. **/
using OutputgetWarnLampSts = struct OutputgetWarnLampSts {
	  TPMS_WarnLampSts ret{};
	};
/** Output structure for getFLWarnStuc. **/
using OutputgetFLWarnStuc = struct OutputgetFLWarnStuc {
	  TPMS_Warn_S ret{};
	};
/** Output structure for getFRWarnStuc. **/
using OutputgetFRWarnStuc = struct OutputgetFRWarnStuc {
	  TPMS_Warn_S ret{};
	};
/** Output structure for getRLWarnStuc. **/
using OutputgetRLWarnStuc = struct OutputgetRLWarnStuc {
	  TPMS_Warn_S ret{};
	};
/** Output structure for getRRWarnStuc. **/
using OutputgetRRWarnStuc = struct OutputgetRRWarnStuc {
	  TPMS_Warn_S ret{};
	};
/** Output structure for getFLWarnCANEnum. **/
using OutputgetFLWarnCANEnum = struct OutputgetFLWarnCANEnum {
	  TPMS_WarnCAN_E ret{};
	};
/** Output structure for getFRWarnCANEnum. **/
using OutputgetFRWarnCANEnum = struct OutputgetFRWarnCANEnum {
	  TPMS_WarnCAN_E ret{};
	};
/** Output structure for getRLWarnCANEnum. **/
using OutputgetRLWarnCANEnum = struct OutputgetRLWarnCANEnum {
	  TPMS_WarnCAN_E ret{};
	};
/** Output structure for getRRWarnCANEnum. **/
using OutputgetRRWarnCANEnum = struct OutputgetRRWarnCANEnum {
	  TPMS_WarnCAN_E ret{};
	};
/** Output structure for getFLTempCANCelcius. **/
using OutputgetFLTempCANCelcius = struct OutputgetFLTempCANCelcius {
	  TPMS_TemVal ret{};
	};
/** Output structure for getFRTempCANCelcius. **/
using OutputgetFRTempCANCelcius = struct OutputgetFRTempCANCelcius {
	  TPMS_TemVal ret{};
	};
/** Output structure for getRLTempCANCelcius. **/
using OutputgetRLTempCANCelcius = struct OutputgetRLTempCANCelcius {
	  TPMS_TemVal ret{};
	};
/** Output structure for getRRTempCANCelcius. **/
using OutputgetRRTempCANCelcius = struct OutputgetRRTempCANCelcius {
	  TPMS_TemVal ret{};
	};
/** Output structure for getFLPresCANKPa. **/
using OutputgetFLPresCANKPa = struct OutputgetFLPresCANKPa {
	  TPMS_PreVal ret{};
	};
/** Output structure for getFRPresCANKPa. **/
using OutputgetFRPresCANKPa = struct OutputgetFRPresCANKPa {
	  TPMS_PreVal ret{};
	};
/** Output structure for getRLPresCANKPa. **/
using OutputgetRLPresCANKPa = struct OutputgetRLPresCANKPa {
	  TPMS_PreVal ret{};
	};
/** Output structure for getRRPresCANKPa. **/
using OutputgetRRPresCANKPa = struct OutputgetRRPresCANKPa {
	  TPMS_PreVal ret{};
	};

class BCM_TPMS
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.BCM_TPMS")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
