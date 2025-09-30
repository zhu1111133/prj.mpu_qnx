#ifndef IMPL_TYPE_ICC_STRT_VPASELECTZONEINFO_H
#define IMPL_TYPE_ICC_STRT_VPASELECTZONEINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_vpaselectzoneinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_float_selectzonepos_x.h"
#include "impl_type_icc_float_selectzonepos_y.h"
#include "impl_type_icc_enum_selectzonefloor.h"
#include "impl_type_icc_enum_selectzonetype.h"
#include "impl_type_icc_uint32_selectzoneid.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_VpaSelectZoneInfo = struct ICC_strt_VpaSelectZoneInfo {
                                      ICC_uint32_SelectZoneID m_SelectZoneID;
                                      ICC_enum_SelectZoneType m_SelectZoneType;
                                      ICC_enum_SelectZoneFloor m_SelectZoneFloor;
                                      ICC_float_SelectZonePos_X m_SelectZonePos_X;
                                      ICC_float_SelectZonePos_Y m_SelectZonePos_Y;
                                    };

#endif

