#ifndef IMPL_TYPE_ADAS_STRT_INTELLIGENTEVASIONINFO_H
#define IMPL_TYPE_ADAS_STRT_INTELLIGENTEVASIONINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_intelligentevasioninfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_iloaactdirection.h"
#include "impl_type_adas_enum_iloasts.h"
#include "impl_type_adas_enum_iloatextinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_IntelligentEvasionInfo = struct ADAS_strt_IntelligentEvasionInfo {
                                            ADAS_enum_iLOASts m_iLOASts;
                                            ADAS_enum_iLOAActdirection m_iLOAActdirection;
                                            ADAS_enum_iLOATextInfo m_iLOATextInfo;
                                          };

#endif

