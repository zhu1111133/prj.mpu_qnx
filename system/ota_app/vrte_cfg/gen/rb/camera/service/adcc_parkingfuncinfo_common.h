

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
 * \\file  adcc_parkingfuncinfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_ParkingFuncInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_H_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_adas_enum_maasts.h"
#include "impl_type_adas_enum_mebsts.h"
#include "impl_type_adas_strt_parkinggenaralinfo.h"
#include "impl_type_adas_strt_vpaselfbuildmapdate.h"
#include "impl_type_adas_strt_advanceparkinginfo.h"
#include "impl_type_adas_strt_aparpainfo.h"
#include "impl_type_adas_strt_mrainfo.h"
#include "impl_type_adas_arr_hpapathdetail.h"
#include "impl_type_adas_strt_hparepalypathinfo.h"
#include "impl_type_adas_strt_hpatrainingpathinfo.h"


namespace rb {
namespace camera {
namespace service {


class ADCC_ParkingFuncInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ADCC_ParkingFuncInfo")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
