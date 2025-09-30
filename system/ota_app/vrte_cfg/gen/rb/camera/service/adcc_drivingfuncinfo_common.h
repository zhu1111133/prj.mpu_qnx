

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
 * \\file  adcc_drivingfuncinfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_DrivingFuncInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_H_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_adas_strt_accinfo.h"
#include "impl_type_adas_strt_alcinfo.h"
#include "impl_type_adas_strt_daiinfo.h"
#include "impl_type_adas_strt_essinfo.h"
#include "impl_type_adas_strt_hoddmsinfo.h"
#include "impl_type_adas_strt_icainfo.h"
#include "impl_type_adas_strt_intelligentevasioninfo.h"
#include "impl_type_adas_strt_isliinfo.h"
#include "impl_type_adas_strt_lssinfo.h"
#include "impl_type_adas_strt_trafficsign.h"
#include "impl_type_adas_strt_hnopfunctioninfo.h"
#include "impl_type_adas_struct_nrainfo.h"
#include "impl_type_adas_strt_unopfunctioninfo.h"


namespace rb {
namespace camera {
namespace service {


class ADCC_DrivingFuncInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ADCC_DrivingFuncInfo")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
