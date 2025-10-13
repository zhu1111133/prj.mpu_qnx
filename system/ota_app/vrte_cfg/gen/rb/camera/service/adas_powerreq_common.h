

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
 * \\file  adas_powerreq_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADAS_PowerReq
 *
 */
#ifndef RB_CAMERA_SERVICE_ADAS_POWERREQ_H_INCLUDED
#define RB_CAMERA_SERVICE_ADAS_POWERREQ_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_adas_highbeamreq.h"
#include "impl_type_adas_rearviewreq.h"
#include "impl_type_adas_turnlightreq.h"
#include "impl_type_adasrpapoweroffreq.h"
#include "impl_type_adas_strt_parkinggenaralinfo.h"


namespace rb {
namespace camera {
namespace service {


class ADAS_PowerReq
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ADAS_PowerReq")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
