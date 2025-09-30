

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
 * \\file  pdcameraitf_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PdCameraItf
 *
 */
#ifndef COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAITF_H_INCLUDED
#define COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAITF_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"
#include "impl_type_pd_camera_id.h"
#include "impl_type_pd_camera_result.h"
#include "impl_type_pd_camera_gpio_result.h"
#include "impl_type_pd_camera_power_status.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace pdcamera {

/**
 * Definition of output structures for methods.
 */
/** Output structure for DumpCameraYuv. **/
using OutputDumpCameraYuv = struct OutputDumpCameraYuv {
	  PD_CAMERA_RESULT result{};
	  string path{};
	};
/** Output structure for DeleteCameraYuv. **/
using OutputDeleteCameraYuv = struct OutputDeleteCameraYuv {
	  PD_CAMERA_RESULT result{};
	};
/** Output structure for QueryDumpResult. **/
using OutputQueryDumpResult = struct OutputQueryDumpResult {
	  PD_CAMERA_RESULT result{};
	};
/** Output structure for QueryPocStatus. **/
using OutputQueryPocStatus = struct OutputQueryPocStatus {
	  PD_CAMERA_POWER_STATUS poc{};
	};
/** Output structure for QueryGPIOStatus. **/
using OutputQueryGPIOStatus = struct OutputQueryGPIOStatus {
	  PD_CAMERA_GPIO_RESULT result{};
	};

class PdCameraItf
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.pdcamera.PdCameraItf")};
        return identifier;
    }
};

} // namespace pdcamera
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
