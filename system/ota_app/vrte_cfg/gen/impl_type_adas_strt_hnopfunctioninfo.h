#ifndef IMPL_TYPE_ADAS_STRT_HNOPFUNCTIONINFO_H
#define IMPL_TYPE_ADAS_STRT_HNOPFUNCTIONINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hnopfunctioninfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_confidencelevel.h"
#include "impl_type_adas_enum_degradereminder.h"
#include "impl_type_adas_enum_hnopscenariosreminder.h"
#include "impl_type_adas_enum_hnopsts.h"
#include "impl_type_adas_enum_lcpermitst.h"
#include "impl_type_adas_enum_leavefastlanests.h"
#include "impl_type_adas_enum_nopalcreqdriverconf.h"
#include "impl_type_adas_enum_noplanechangeinfo.h"
#include "impl_type_adas_enum_noplanechangemod.h"
#include "impl_type_adas_enum_noplanechangereason.h"
#include "impl_type_adas_enum_noplanechangestyle.h"
#include "impl_type_adas_enum_noplanechangewarntype.h"
#include "impl_type_adas_enum_nopquitreason.h"
#include "impl_type_adas_enum_nopstreminder.h"
#include "impl_type_adas_enum_safestopreminder.h"
#include "impl_type_adas_arr_trajectorypoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 18, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HNOPfunctionInfo = struct ADAS_strt_HNOPfunctionInfo {
                                      ADAS_enum_HNOPSts m_HNOPSts;
                                      ADAS_enum_NOPLaneChangeMod m_NOPLaneChangeMod;
                                      ADAS_enum_NOPLaneChangeStyle m_NOPLaneChangeStyle;
                                      ADAS_enum_NOPLaneChangeInfo m_NOPLaneChangeInfo;
                                      ADAS_enum_SafeStopReminder m_SafeStopReminder;
                                      ADAS_enum_NOPQuitReason m_NOPQuitReason;
                                      ADAS_enum_NOPALCReqDriverConf m_NOPALCReqDriverConf;
                                      ADAS_enum_DegradeReminder m_NOPDegradeReminder;
                                      ADAS_enum_NOPStReminder m_NOPStReminder;
                                      ADAS_enum_NOPLaneChangeReason m_NOPLaneChangeReason;
                                      ADAS_enum_HNOPScenariosReminder m_HNOPScenariosReminder;
                                      ADAS_enum_Confidencelevel m_Confidencelevel;
                                      ADAS_arr_TrajectoryPoint m_TrajectoryPoint;
                                      ADAS_enum_LeaveFastLaneSts m_LeaveFastLaneSts;
                                      ADAS_enum_NOPLaneChangeWarnType m_NOPLaneChangeWarnTypeFb;
                                      ADAS_enum_LCPermitSt m_NOPLCPermitSt;
                                    };

#endif

