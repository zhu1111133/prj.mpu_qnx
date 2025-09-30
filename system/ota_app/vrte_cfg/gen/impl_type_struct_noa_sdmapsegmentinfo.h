#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPSEGMENTINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPSEGMENTINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmapsegmentinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_msgtype.h"
#include "impl_type_adas_seg_bridge.h"
#include "impl_type_adas_seg_builduparea.h"
#include "impl_type_adas_seg_cmplxinsct.h"
#include "impl_type_adas_seg_cyccnt.h"
#include "impl_type_adas_seg_dividedroad.h"
#include "impl_type_adas_seg_effspdlmt.h"
#include "impl_type_adas_seg_effspdlmttype.h"
#include "impl_type_adas_seg_formofway.h"
#include "impl_type_adas_seg_funcroadclass.h"
#include "impl_type_adas_seg_numoflanedrvdir.h"
#include "impl_type_adas_seg_numoflaneoppdir.h"
#include "impl_type_adas_seg_offset.h"
#include "impl_type_adas_seg_partofcalcroute.h"
#include "impl_type_adas_seg_pathidx.h"
#include "impl_type_adas_seg_relprobb.h"
#include "impl_type_adas_seg_tunnel.h"
#include "impl_type_adas_seg_update.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 20, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapSegmentInfo = struct Struct_NOA_SDMapSegmentInfo {
                                       ADAS_MsgType m_Seg_MsgType;
                                       ADAS_Seg_CycCnt m_Seg_CycCnt;
                                       ADAS_Seg_PathIdx m_Seg_PathIdx;
                                       ADAS_Seg_Offset m_Seg_Offset;
                                       ADAS_Seg_Update m_Seg_Update;
                                       ADAS_Seg_FuncRoadClass m_Seg_FuncRoadClass;
                                       ADAS_Seg_FormOfWay m_Seg_FormOfWay;
                                       ADAS_Seg_EffSpdLmt m_Seg_EffSpdLmt;
                                       ADAS_Seg_EffSpdLmtType m_Seg_EffSpdLmtType;
                                       ADAS_Seg_NumOfLaneDrvDir m_Seg_NumOfLaneDrvDir;
                                       ADAS_Seg_NumOfLaneOppDir m_Seg_NumOfLaneOppDir;
                                       ADAS_Seg_Tunnel m_Seg_Tunnel;
                                       ADAS_Seg_Bridge m_Seg_Bridge;
                                       ADAS_Seg_DividedRoad m_Seg_DividedRoad;
                                       ADAS_Seg_BuildUpArea m_Seg_BuildUpArea;
                                       ADAS_Seg_CmplxInsct m_Seg_CmplxInsct;
                                       ADAS_Seg_RelProbb m_Seg_RelProbb;
                                       ADAS_Seg_PartOfCalcRoute m_Seg_PartOfCalcRoute;
                                     };

#endif

