#ifndef IMPL_TYPE_ADAS_STRT_ICAINFO_H
#define IMPL_TYPE_ADAS_STRT_ICAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_icainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_icaquitreason.h"
#include "impl_type_adas_enum_icasenarioreminder.h"
#include "impl_type_adas_enum_icasts.h"
#include "impl_type_adas_enum_icatextinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ICAInfo = struct ADAS_strt_ICAInfo {
                             ADAS_enum_ICASts m_ICASts;
                             ADAS_enum_ICATextInfo m_ICATextInfo;
                             ADAS_enum_ICAQuitReason m_ICAQuitReason;
                             ADAS_enum_ICASenarioReminder m_ICASenarioReminder;
                           };

#endif

