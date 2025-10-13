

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
 * \\file  ems_lvbatt_1_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EMS_LVBatt_1
 *
 */
#ifndef RB_CAMERA_SERVICE_EMS_LVBATT_1_H_INCLUDED
#define RB_CAMERA_SERVICE_EMS_LVBATT_1_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_ems_lvvoltage.h"
#include "impl_type_ems_percent.h"
#include "impl_type_ems_returncode.h"
#include "impl_type_ems_wh.h"
#include "impl_type_ems_lvbattaccustat.h"
#include "impl_type_ems_lvbattalarmevent.h"
#include "impl_type_ems_rrinppara.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for getSOC. **/
using OutputgetSOC = struct OutputgetSOC {
	  EMS_Percent ret{};
	};
/** Output structure for getSOE. **/
using OutputgetSOE = struct OutputgetSOE {
	  EMS_Wh ret{};
	};
/** Output structure for getSOH. **/
using OutputgetSOH = struct OutputgetSOH {
	  EMS_Percent ret{};
	};
/** Output structure for setLowSocThrd. **/
using OutputsetLowSocThrd = struct OutputsetLowSocThrd {
	  EMS_ReturnCode ret{};
	};
/** Output structure for getAccuStat. **/
using OutputgetAccuStat = struct OutputgetAccuStat {
	  EMS_LvBattAccuStat ret{};
	};
/** Output structure for getVolt. **/
using OutputgetVolt = struct OutputgetVolt {
	  EMS_LvVoltage ret{};
	};

class EMS_LVBatt_1
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.EMS_LVBatt_1")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
