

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
 * \\file  icc_sdmapinfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ICC_SDmapInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_ICC_SDMAPINFO_H_INCLUDED
#define RB_CAMERA_SERVICE_ICC_SDMAPINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_adas_strt_sdmapinfo_international.h"
#include "impl_type_struct_noa_sdmaplonginfo.h"
#include "impl_type_struct_noa_sdmapmetainfo.h"
#include "impl_type_struct_noa_sdmapposinfo.h"
#include "impl_type_struct_noa_sdmapsegmentinfo.h"
#include "impl_type_struct_noa_sdmapshortinfo.h"
#include "impl_type_struct_noa_sdmapstubinfo.h"
#include "impl_type_icc_strt_sdmaplaneinfo.h"
#include "impl_type_adas_strt_sdmapinfo.h"


namespace rb {
namespace camera {
namespace service {


class ICC_SDmapInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ICC_SDmapInfo")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
