#ifndef IMPL_TYPE_ADAS_STRT_ACCINFO_H
#define IMPL_TYPE_ADAS_STRT_ACCINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_accinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_accholdsts.h"
#include "impl_type_adas_enum_accquitreason.h"
#include "impl_type_adas_enum_accsts.h"
#include "impl_type_adas_enum_acctextmessage.h"
#include "impl_type_adas_enum_autoresumenotifier.h"
#include "impl_type_adas_enum_cruiseacceleratests.h"
#include "impl_type_adas_enum_fdmst.h"
#include "impl_type_adas_enum_fsracruisespdmodfb.h"
#include "impl_type_adas_enum_fsracruisespdoffsetmodfb.h"
#include "impl_type_adas_enum_fsraspdsetmod.h"
#include "impl_type_adas_enum_gonotifier.h"
#include "impl_type_adas_enum_longitakeoverreq.h"
#include "impl_type_adas_enum_setspdunit.h"
#include "impl_type_adas_enum_timegapset.h"
#include "impl_type_adas_val_fsracruisespdoffsetpercentfb.h"
#include "impl_type_adas_val_fsracruisespdoffsetspdfb.h"
#include "impl_type_adas_val_setspd.h"
#include "impl_type_gen_val_unit8.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 20, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ACCInfo = struct ADAS_strt_ACCInfo {
                             ADAS_enum_ACCSts m_ACCSts;
                             ADAS_enum_AutoResumeNotifier m_AutoResumeNotifier;
                             ADAS_val_SetSpd m_SetSpeed;
                             ADAS_enum_SetSpdUnit m_SetSpeedUnit;
                             ADAS_enum_TimeGapSet m_TimeGapSet;
                             ADAS_enum_LongiTakeOverReq m_LongitudinalTakeOverRequest;
                             ADAS_enum_GoNotifier m_ACCGoNotifier;
                             ADAS_enum_ACCTextMessage m_ACCTextMessage;
                             ADAS_enum_ACCQuitReason m_ACCQuitReason;
                             ADAS_enum_FSRACruiseSpdModFb m_FSRACruiseSpdModFb;
                             ADAS_enum_FSRACruiseSpdOffsetModFb m_FSRACruiseSpdOffsetModFb;
                             ADAS_val_FSRACruiseSpdOffsetSpdFb m_SetACCSetSpdOffset;
                             ADAS_val_FSRACruiseSpdOffsetPercentFb m_SetACCSetSpdPercOffset;
                             ADAS_enum_ACCholdSts m_ACCholdSts;
                             ADAS_enum_FSRASpdSetMod m_FSRASpdSetMod;
                             ADAS_enum_FDMSt m_FDMSt;
                             Gen_val_unit8 m_FDMDist;
                             ADAS_enum_CruiseAccelerateSts m_CruiseAccelerateSts;
                           };

#endif

