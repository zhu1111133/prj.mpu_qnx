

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
 * \\file  tms_temp_amb_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TMS_Temp_Amb
 *
 */
#ifndef RB_CAMERA_SERVICE_TMS_TEMP_AMB_H_INCLUDED
#define RB_CAMERA_SERVICE_TMS_TEMP_AMB_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_sensorerror.h"
#include "impl_type_tms_rawtemp.h"
#include "impl_type_tms_temp.h"
#include "impl_type_tms_tempf.h"


namespace rb {
namespace camera {
namespace service {


class TMS_Temp_Amb
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.TMS_Temp_Amb")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
