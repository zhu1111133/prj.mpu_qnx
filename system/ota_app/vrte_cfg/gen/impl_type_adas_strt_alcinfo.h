#ifndef IMPL_TYPE_ADAS_STRT_ALCINFO_H
#define IMPL_TYPE_ADAS_STRT_ALCINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_alcinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_alcabortreason.h"
#include "impl_type_adas_enum_alcdirindicator.h"
#include "impl_type_adas_enum_alcsoundwarn.h"
#include "impl_type_adas_enum_alcsts.h"
#include "impl_type_adas_enum_alctakeoverrequest.h"
#include "impl_type_adas_enum_alctextinfo.h"
#include "impl_type_adas_enum_lcpermitst.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ALCInfo = struct ADAS_strt_ALCInfo {
                             ADAS_enum_ALCSts m_ALCStatus;
                             ADAS_enum_ALCDirIndicator m_ALCDirIndicator;
                             ADAS_enum_ALCAbortReason m_ALCAbortReason;
                             ADAS_enum_ALCSoundWarn m_ALCSoundWarn;
                             ADAS_enum_ALCTextInfo m_ALCTextInfomation;
                             ADAS_enum_ALCTakeOverRequest m_ALCTakeOverRequest;
                             ADAS_enum_LCPermitSt m_ALCPermitSt;
                           };

#endif

