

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
 * \\file  vehegymng_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehEgyMng
 *
 */
#ifndef RB_CAMERA_SERVICE_VEHEGYMNG_H_INCLUDED
#define RB_CAMERA_SERVICE_VEHEGYMNG_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_vehegymng_milgcalcn.h"


namespace rb {
namespace camera {
namespace service {


class VehEgyMng
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.VehEgyMng")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
