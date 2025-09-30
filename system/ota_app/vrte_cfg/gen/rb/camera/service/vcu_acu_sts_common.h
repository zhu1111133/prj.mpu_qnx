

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
 * \\file  vcu_acu_sts_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VCU_ACU_Sts
 *
 */
#ifndef RB_CAMERA_SERVICE_VCU_ACU_STS_H_INCLUDED
#define RB_CAMERA_SERVICE_VCU_ACU_STS_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_acucrashoutputsts.h"
#include "impl_type_aculateralacceleration.h"
#include "impl_type_aculongitudinalacceleration.h"
#include "impl_type_acuyawrate.h"


namespace rb {
namespace camera {
namespace service {


class VCU_ACU_Sts
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.VCU_ACU_Sts")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
