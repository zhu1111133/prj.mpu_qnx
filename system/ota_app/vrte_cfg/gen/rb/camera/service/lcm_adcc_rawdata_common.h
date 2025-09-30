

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
 * \\file  lcm_adcc_rawdata_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for LCM_ADCC_RawData
 *
 */
#ifndef RB_CAMERA_SERVICE_LCM_ADCC_RAWDATA_H_INCLUDED
#define RB_CAMERA_SERVICE_LCM_ADCC_RAWDATA_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_lcm_array_gnssdata.h"


namespace rb {
namespace camera {
namespace service {


class LCM_ADCC_RawData
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.LCM_ADCC_RawData")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
