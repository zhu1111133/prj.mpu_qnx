#ifndef IMPL_TYPE_ADAS_STRT_HPAPATHDETAIL_H
#define IMPL_TYPE_ADAS_STRT_HPAPATHDETAIL_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hpapathdetail.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_enum_pathlabel.h"
#include "impl_type_adas_enum_pathmatchsts.h"
#include "impl_type_adas_enum_pathstate.h"
#include "impl_type_adas_val_pathsaveprogress.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_adas_string_pathname.h"
#include "impl_type_adas_arr_pathpoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HPAPathDetail = struct ADAS_strt_HPAPathDetail {
                                   Gen_val_ID m_HpaPathID;
                                   ADAS_enum_PathState m_PathState;
                                   ADAS_string_PathName m_PathName;
                                   ADAS_val_PathSaveProgress m_PathSaveProgress;
                                   ADAS_val_ParkingDist m_PathLength;
                                   ADAS_arr_PathPoint m_LinePoint;
                                   ADAS_enum_PathMatchSts m_PathMatchSts;
                                   ADAS_enum_PathLabel m_PathLabel;
                                 };

#endif

