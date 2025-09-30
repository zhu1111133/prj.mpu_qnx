#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPLONGINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPLONGINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmaplonginfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_msgtype.h"
#include "impl_type_adas_proflong_ctrlpoint.h"
#include "impl_type_adas_proflong_cyccnt.h"
#include "impl_type_adas_proflong_offset.h"
#include "impl_type_adas_proflong_pathidx.h"
#include "impl_type_adas_proflong_proftype.h"
#include "impl_type_adas_proflong_update.h"
#include "impl_type_adas_proflong_value.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapLongInfo = struct Struct_NOA_SDMapLongInfo {
                                    ADAS_MsgType m_ProfLong_MsgType;
                                    ADAS_ProfLong_CycCnt m_ProfLong_CycCnt;
                                    ADAS_ProfLong_PathIdx m_ProfLong_PathIdx;
                                    ADAS_ProfLong_Offset m_ProfLong_Offset;
                                    ADAS_ProfLong_Update m_ProfLong_Update;
                                    ADAS_ProfLong_ProfType m_ProfLong_ProfType;
                                    ADAS_ProfLong_CtrlPoint m_ProfLong_CtrlPoint;
                                    ADAS_ProfLong_Value m_ProfLong_Value;
                                  };

#endif

