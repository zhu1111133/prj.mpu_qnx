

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
 * \\file  enh_highbeam_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_HighBeam
 *
 */
#ifndef RB_CAMERA_SERVICE_ENH_HIGHBEAM_H_INCLUDED
#define RB_CAMERA_SERVICE_ENH_HIGHBEAM_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_bcm_returncode_e.h"
#include "impl_type_hmaswsts_e.h"
#include "impl_type_lightfaults_e.h"
#include "impl_type_switchsts_e.h"
#include "impl_type_highbeamreq_s.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for RR_Req. **/
using OutputRR_Req = struct OutputRR_Req {
	  BCM_ReturnCode_E ret{};
	};
/** Output structure for get_HighBeamSts. **/
using Outputget_HighBeamSts = struct Outputget_HighBeamSts {
	  SwitchSts_E ret{};
	};
/** Output structure for getHighBeamFaults. **/
using OutputgetHighBeamFaults = struct OutputgetHighBeamFaults {
	  LightFaults_E ret{};
	};
/** Output structure for getHMASwSts. **/
using OutputgetHMASwSts = struct OutputgetHMASwSts {
	  HMASwSts_E ret{};
	};
/** Output structure for SetHMASwSts. **/
using OutputSetHMASwSts = struct OutputSetHMASwSts {
	  BCM_ReturnCode_E ret{};
	};

class Enh_HighBeam
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.Enh_HighBeam")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
