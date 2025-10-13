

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
 * \\file  cameratestitf_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for CameraTestItf
 *
 */
#ifndef COM_BOSCH_WAVE3_CAMERATEST_CAMERATESTITF_H_INCLUDED
#define COM_BOSCH_WAVE3_CAMERATEST_CAMERATESTITF_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"
#include "impl_type_camera_test_id.h"
#include "impl_type_camera_test_result.h"
#include "impl_type_vector_result.h"
#include "impl_type_vector_test_result.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace cameratest {

/**
 * Definition of output structures for methods.
 */
/** Output structure for DumpCameraYuv. **/
using OutputDumpCameraYuv = struct OutputDumpCameraYuv {
	  CAMERA_TEST_RESULT result{};
	  string path{};
	};
/** Output structure for GetSerDesPinstatus. **/
using OutputGetSerDesPinstatus = struct OutputGetSerDesPinstatus {
	  vector_result result{};
	};
/** Output structure for GetFrameLostInfo. **/
using OutputGetFrameLostInfo = struct OutputGetFrameLostInfo {
	  vector_test_result result{};
	};
/** Output structure for GetFrameRateInfo. **/
using OutputGetFrameRateInfo = struct OutputGetFrameRateInfo {
	  vector_test_result result{};
	};

class CameraTestItf
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.cameratest.CameraTestItf")};
        return identifier;
    }
};

} // namespace cameratest
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
