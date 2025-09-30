#ifndef IMPL_TYPE_ADAS_STRT_ISLIINFO_H
#define IMPL_TYPE_ADAS_STRT_ISLIINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_isliinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_islioverspeedwarn.h"
#include "impl_type_adas_enum_islispdlimtype.h"
#include "impl_type_adas_enum_islispeedlimitsign.h"
#include "impl_type_adas_enum_islispeedlimitunit.h"
#include "impl_type_adas_enum_islist.h"
#include "impl_type_adas_enum_isliwarningmod.h"
#include "impl_type_adas_val_spdlimitabsoffset.h"
#include "impl_type_adas_val_spdlimitreloffset.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ISLIInfo = struct ADAS_strt_ISLIInfo {
                              ADAS_enum_ISLISt m_ISLISt;
                              ADAS_enum_ISLISpeedLimitSign m_ISLISpeedLimitSign;
                              ADAS_enum_ISLISpeedLimitUnit m_ISLISpeedLimitUnit;
                              ADAS_enum_ISLIOverSpeedWarn m_ISLIOverSpeedWarn;
                              ADAS_enum_ISLIWarningMod m_ISLIWarningModFb;
                              ADAS_enum_ISLISpdLimType m_ISLISpdLimType;
                              ADAS_val_SpdLimitAbsOffset m_ISLICruiseSpdAbsOffsetFb;
                              ADAS_val_SpdLimitRelOffset m_ISLICruiseSpdRelOffsetFb;
                            };

#endif

