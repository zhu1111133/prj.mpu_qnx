#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPSTUBINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPSTUBINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmapstubinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_msgtype.h"
#include "impl_type_adas_stub_cmplxinsct.h"
#include "impl_type_adas_stub_cyccnt.h"
#include "impl_type_adas_stub_formofway.h"
#include "impl_type_adas_stub_funcroadclass.h"
#include "impl_type_adas_stub_laststub.h"
#include "impl_type_adas_stub_numoflanedrvdir.h"
#include "impl_type_adas_stub_numoflaneoppdir.h"
#include "impl_type_adas_stub_offset.h"
#include "impl_type_adas_stub_partofcalcroute.h"
#include "impl_type_adas_stub_pathidx.h"
#include "impl_type_adas_stub_relprobb.h"
#include "impl_type_adas_stub_subpathidx.h"
#include "impl_type_adas_stub_turnangl.h"
#include "impl_type_adas_stub_update.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 17, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapStubInfo = struct Struct_NOA_SDMapStubInfo {
                                    ADAS_MsgType m_Stub_MsgType;
                                    ADAS_Stub_CycCnt m_Stub_CycCnt;
                                    ADAS_Stub_PathIdx m_Stub_PathIdx;
                                    ADAS_Stub_Offset m_Stub_Offset;
                                    ADAS_Stub_Update m_Stub_Update;
                                    ADAS_Stub_SubPathIdx m_Stub_SubPathIdx;
                                    ADAS_Stub_TurnAngl m_Stub_TurnAngl;
                                    ADAS_Stub_RelProbb m_Stub_RelProbb;
                                    ADAS_Stub_FuncRoadClass m_Stub_FuncRoadClass;
                                    ADAS_Stub_FormOfWay m_Stub_FormOfWay;
                                    ADAS_Stub_NumOfLaneDrvDir m_Stub_NumOfLaneDrvDir;
                                    ADAS_Stub_NumOfLaneOppDir m_Stub_NumOfLaneOppDir;
                                    ADAS_Stub_CmplxInsct m_Stub_CmplxInsct;
                                    ADAS_Stub_PartOfCalcRoute m_Stub_PartOfCalcRoute;
                                    ADAS_Stub_LastStub m_Stub_LastStub;
                                  };

#endif

