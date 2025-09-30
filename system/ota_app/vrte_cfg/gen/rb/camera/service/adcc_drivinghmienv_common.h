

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
 * \\file  adcc_drivinghmienv_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_DrivingHmiEnv
 *
 */
#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_H_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_adas_strt_egofusionpose.h"
#include "impl_type_adas_arr_dynamicobjects.h"
#include "impl_type_adas_arr_lanelinedata.h"
#include "impl_type_adas_arr_staticobjects.h"


namespace rb {
namespace camera {
namespace service {


class ADCC_DrivingHmiEnv
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ADCC_DrivingHmiEnv")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
