#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPPOSINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPPOSINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmapposinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_msgtype.h"
#include "impl_type_adas_posn_age.h"
#include "impl_type_adas_posn_curlane.h"
#include "impl_type_adas_posn_cyccnt.h"
#include "impl_type_adas_posn_idx.h"
#include "impl_type_adas_posn_offset.h"
#include "impl_type_adas_posn_pathidx.h"
#include "impl_type_adas_posn_posconfdc.h"
#include "impl_type_adas_posn_posprobb.h"
#include "impl_type_adas_posn_rehead.h"
#include "impl_type_adas_posn_spd.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapPosInfo = struct Struct_NOA_SDMapPosInfo {
                                   ADAS_MsgType m_Posn_MsgType;
                                   ADAS_Posn_CycCnt m_Posn_CycCnt;
                                   ADAS_Posn_PathIdx m_Posn_PathIdx;
                                   ADAS_Posn_Offset m_Posn_Offset;
                                   ADAS_Posn_Idx m_Posn_Idx;
                                   ADAS_Posn_Age m_Posn_Age;
                                   ADAS_Posn_Spd m_Posn_Spd;
                                   ADAS_Posn_Rehead m_Posn_Rehead;
                                   ADAS_Posn_PosProbb m_Posn_PosProbb;
                                   ADAS_Posn_PosConfdc m_Posn_PosConfdc;
                                   ADAS_Posn_CurLane m_Posn_CurLane;
                                 };

#endif

