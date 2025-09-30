#ifndef IMPL_TYPE_ADAS_STRT_SDMAPINFO_INTERNATIONAL_H
#define IMPL_TYPE_ADAS_STRT_SDMAPINFO_INTERNATIONAL_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_sdmapinfo_international.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_datauint16.h"
#include "impl_type_gen_val_unit8.h"
#include "impl_type_icc_enum_navcountrycodeinfo.h"
#include "impl_type_icc_enum_navcurrroadtype.h"
#include "impl_type_icc_enum_navistimespeedlimit.h"
#include "impl_type_icc_enum_navrampinfo.h"
#include "impl_type_icc_enum_navspeedlimit.h"
#include "impl_type_icc_enum_navspeedlimitstatus.h"
#include "impl_type_icc_enum_navspeedlimittype.h"
#include "impl_type_icc_enum_navspeedlimitunits.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 19, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_SDmapInfo_international = struct ADAS_strt_SDmapInfo_international {
                                             ICC_enum_NavSpeedLimitStatus m_NavSpeedLimitStatus;
                                             ICC_enum_NavCountryCodeInfo m_NavCountryCodeInfo;
                                             ICC_enum_NavCurrRoadType m_NavCurrRoadType;
                                             ICC_enum_NavSpeedLimit m_NavSpeedLimit;
                                             ICC_enum_NavSpeedLimitUnits m_NavSpeedLimitUnits;
                                             ICC_enum_NavSpeedLimitType m_NavSpeedLimitType;
                                             ICC_enum_NavRampInfo m_NavRampInfo;
                                             Gen_val_unit8 m_NavRampDistance;
                                             Gen_val_unit8 m_NavRoundabouts;
                                             Gen_val_unit8 m_NavJunctions;
                                             DataUint16 m_NavWinding;
                                             Gen_val_unit8 m_NavTrafficlights;
                                             Gen_val_unit8 m_NavRainSpeedLimit;
                                             Gen_val_unit8 m_NavSnowSpeedLimit;
                                             Gen_val_unit8 m_NavFogSpeedLimit;
                                             ICC_enum_NavIsTimeSpeedLimit m_NavIsTimeSpeedLimit;
                                             Gen_val_unit8 m_NavTimeSpeedLimit;
                                           };

#endif

