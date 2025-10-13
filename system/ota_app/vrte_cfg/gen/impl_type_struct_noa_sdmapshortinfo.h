#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPSHORTINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPSHORTINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmapshortinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_msgtype.h"
#include "impl_type_adas_profshort_accurclass.h"
#include "impl_type_adas_profshort_ctrlpoint.h"
#include "impl_type_adas_profshort_cyccnt.h"
#include "impl_type_adas_profshort_dist1.h"
#include "impl_type_adas_profshort_offset.h"
#include "impl_type_adas_profshort_pathidx.h"
#include "impl_type_adas_profshort_proftype.h"
#include "impl_type_adas_profshort_update.h"
#include "impl_type_adas_profshort_value0.h"
#include "impl_type_adas_profshort_value1.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapShortInfo = struct Struct_NOA_SDMapShortInfo {
                                     ADAS_MsgType m_ProfShort_MsgType;
                                     ADAS_ProfShort_CycCnt m_ProfShort_CycCnt;
                                     ADAS_ProfShort_PathIdx m_ProfShort_PathIdx;
                                     ADAS_ProfShort_Offset m_ProfShort_Offset;
                                     ADAS_ProfShort_Update m_ProfShort_Update;
                                     ADAS_ProfShort_ProfType m_ProfShort_ProfType;
                                     ADAS_ProfShort_CtrlPoint m_ProfShort_CtrlPoint;
                                     ADAS_ProfShort_Value0 m_ProfShort_Value0;
                                     ADAS_ProfShort_Dist1 m_ProfShort_Dist1;
                                     ADAS_ProfShort_Value1 m_ProfShort_Value1;
                                     ADAS_ProfShort_AccurClass m_ProfShort_AccurClass;
                                   };

#endif

