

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
 * \\file  dvdiagcmd_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for DvDiagCmd
 *
 */
#ifndef COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_H_INCLUDED
#define COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_gnssacceleinfo.h"
#include "impl_type_gnssgyroinfo.h"
#include "impl_type_string.h"
#include "impl_type_camera_group_id.h"
#include "impl_type_camera_id.h"
#include "impl_type_color.h"
#include "impl_type_display_id.h"
#include "impl_type_dump_result.h"
#include "impl_type_gnsspinresult.h"
#include "impl_type_led_id.h"
#include "impl_type_load_level.h"
#include "impl_type_pocstatus.h"
#include "impl_type_result.h"
#include "impl_type_state_of_led.h"
#include "impl_type_tp_state.h"
#include "impl_type_loadvector.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace dvdiag {

/**
 * Definition of output structures for methods.
 */
/** Output structure for SetLedState. **/
using OutputSetLedState = struct OutputSetLedState {
	  RESULT result{};
	};
/** Output structure for GetLedState. **/
using OutputGetLedState = struct OutputGetLedState {
	  STATE_OF_LED led_state{};
	};
/** Output structure for SlayCamera. **/
using OutputSlayCamera = struct OutputSlayCamera {
	  RESULT result{};
	};
/** Output structure for SetCameraTestPattern. **/
using OutputSetCameraTestPattern = struct OutputSetCameraTestPattern {
	  RESULT result{};
	};
/** Output structure for ShowCameraOnDisplay. **/
using OutputShowCameraOnDisplay = struct OutputShowCameraOnDisplay {
	  RESULT result{};
	};
/** Output structure for DumpCameraYuv. **/
using OutputDumpCameraYuv = struct OutputDumpCameraYuv {
	  RESULT result{};
	};
/** Output structure for PullCameraYuv. **/
using OutputPullCameraYuv = struct OutputPullCameraYuv {
	  RESULT result{};
	};
/** Output structure for DeleteCameraYuv. **/
using OutputDeleteCameraYuv = struct OutputDeleteCameraYuv {
	  RESULT result{};
	};
/** Output structure for CombineAllCamerasToDisplay. **/
using OutputCombineAllCamerasToDisplay = struct OutputCombineAllCamerasToDisplay {
	  RESULT result{};
	};
/** Output structure for CombineCameraGroupToDisplay. **/
using OutputCombineCameraGroupToDisplay = struct OutputCombineCameraGroupToDisplay {
	  RESULT result{};
	};
/** Output structure for StopCameraPreview. **/
using OutputStopCameraPreview = struct OutputStopCameraPreview {
	  RESULT result{};
	};
/** Output structure for RequestDumpResult. **/
using OutputRequestDumpResult = struct OutputRequestDumpResult {
	  DUMP_RESULT result{};
	};
/** Output structure for SetDisplayTestPattern. **/
using OutputSetDisplayTestPattern = struct OutputSetDisplayTestPattern {
	  RESULT result{};
	};
/** Output structure for GnssPpsinStatus. **/
using OutputGnssPpsinStatus = struct OutputGnssPpsinStatus {
	  GnssPinResult gnssPin{};
	};
/** Output structure for GnssAvailableSatellites. **/
using OutputGnssAvailableSatellites = struct OutputGnssAvailableSatellites {
	  uint32_t quantities{};
	};
/** Output structure for GnssBand. **/
using OutputGnssBand = struct OutputGnssBand {
	  uint32_t band{};
	};
/** Output structure for GnssPositionInfo. **/
using OutputGnssPositionInfo = struct OutputGnssPositionInfo {
	  string info{};
	};
/** Output structure for GnssGyro. **/
using OutputGnssGyro = struct OutputGnssGyro {
	  GnssGyroInfo gyro{};
	};
/** Output structure for GnssAccele. **/
using OutputGnssAccele = struct OutputGnssAccele {
	  GnssAcceleInfo accele{};
	};
/** Output structure for HsmStatus. **/
using OutputHsmStatus = struct OutputHsmStatus {
	  uint8_t status{};
	};
/** Output structure for SetVlan69Ip. **/
using OutputSetVlan69Ip = struct OutputSetVlan69Ip {
	  RESULT result{};
	};
/** Output structure for GetPocStatus. **/
using OutputGetPocStatus = struct OutputGetPocStatus {
	  PocStatus poc{};
	};
/** Output structure for SetCpuLoad. **/
using OutputSetCpuLoad = struct OutputSetCpuLoad {
	  RESULT result{};
	};
/** Output structure for StopCpuLoad. **/
using OutputStopCpuLoad = struct OutputStopCpuLoad {
	  RESULT result{};
	};
/** Output structure for SetGpuLoad. **/
using OutputSetGpuLoad = struct OutputSetGpuLoad {
	  RESULT result{};
	};
/** Output structure for StopGpuLoad. **/
using OutputStopGpuLoad = struct OutputStopGpuLoad {
	  RESULT result{};
	};
/** Output structure for SetBpuLoad. **/
using OutputSetBpuLoad = struct OutputSetBpuLoad {
	  RESULT result{};
	};
/** Output structure for StopBpuLoad. **/
using OutputStopBpuLoad = struct OutputStopBpuLoad {
	  RESULT result{};
	};

class DvDiagCmd
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.dvdiag.DvDiagCmd")};
        return identifier;
    }
};

} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
