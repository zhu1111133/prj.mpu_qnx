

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
 * \\file  vcu_prndgearact_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VCU_PRNDGearAct
 *
 */
#ifndef RB_CAMERA_SERVICE_VCU_PRNDGEARACT_H_INCLUDED
#define RB_CAMERA_SERVICE_VCU_PRNDGEARACT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_vcuprndgearact.h"


namespace rb {
namespace camera {
namespace service {


class VCU_PRNDGearAct
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.VCU_PRNDGearAct")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
