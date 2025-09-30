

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
 * \\file  enh_trunlight_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_TrunLight
 *
 */
#ifndef RB_CAMERA_SERVICE_ENH_TRUNLIGHT_H_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TRUNLIGHT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_bcm_returncode_e.h"
#include "impl_type_cpdclosedwarning.h"
#include "impl_type_cpdenablestatus.h"
#include "impl_type_flowlampenablestatus.h"
#include "impl_type_lightfaults_e.h"
#include "impl_type_switchsts_e.h"
#include "impl_type_trunsrc_e.h"
#include "impl_type_turnlightreq_s.h"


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
/** Output structure for get_LHTrunLightSts. **/
using Outputget_LHTrunLightSts = struct Outputget_LHTrunLightSts {
	  SwitchSts_E ret{};
	};
/** Output structure for get_RHTrunLightSts. **/
using Outputget_RHTrunLightSts = struct Outputget_RHTrunLightSts {
	  SwitchSts_E ret{};
	};
/** Output structure for get_DirectionIndLeft. **/
using Outputget_DirectionIndLeft = struct Outputget_DirectionIndLeft {
	  SwitchSts_E ret{};
	};
/** Output structure for get_DirectionIndRight. **/
using Outputget_DirectionIndRight = struct Outputget_DirectionIndRight {
	  SwitchSts_E ret{};
	};
/** Output structure for setFlowLampEnable. **/
using OutputsetFlowLampEnable = struct OutputsetFlowLampEnable {
	  BCM_ReturnCode_E ret{};
	};
/** Output structure for getFlowLampEnableStatus. **/
using OutputgetFlowLampEnableStatus = struct OutputgetFlowLampEnableStatus {
	  FlowLampEnableStatus ret{};
	};
/** Output structure for get_TrunLightSrc. **/
using Outputget_TrunLightSrc = struct Outputget_TrunLightSrc {
	  TrunSrc_E ret{};
	};
/** Output structure for getTrunLightFaults. **/
using OutputgetTrunLightFaults = struct OutputgetTrunLightFaults {
	  LightFaults_E ret{};
	};
/** Output structure for getLHTurnLiDrvSts. **/
using OutputgetLHTurnLiDrvSts = struct OutputgetLHTurnLiDrvSts {
	  SwitchSts_E ret{};
	};
/** Output structure for getRHTurnLiDrvSts. **/
using OutputgetRHTurnLiDrvSts = struct OutputgetRHTurnLiDrvSts {
	  SwitchSts_E ret{};
	};
/** Output structure for getCPDEnableStatus. **/
using OutputgetCPDEnableStatus = struct OutputgetCPDEnableStatus {
	  CPDEnableStatus ret{};
	};

class Enh_TrunLight
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.Enh_TrunLight")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
