#ifndef IMPL_TYPE_STRUCT_NOA_SDMAPMETAINFO_H
#define IMPL_TYPE_STRUCT_NOA_SDMAPMETAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_noa_sdmapmetainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_meta_countrycode.h"
#include "impl_type_adas_meta_cyccnt.h"
#include "impl_type_adas_meta_drvside.h"
#include "impl_type_adas_meta_hwver.h"
#include "impl_type_adas_meta_mapprovider.h"
#include "impl_type_adas_meta_mapverqtr.h"
#include "impl_type_adas_meta_mapveryear.h"
#include "impl_type_adas_meta_protver_major.h"
#include "impl_type_adas_meta_protver_minor.h"
#include "impl_type_adas_meta_protver_minorsub.h"
#include "impl_type_adas_meta_regioncode.h"
#include "impl_type_adas_meta_spdunits.h"
#include "impl_type_adas_msgtype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NOA_SDMapMetaInfo = struct Struct_NOA_SDMapMetaInfo {
                                    ADAS_MsgType m_Meta_MsgType;
                                    ADAS_Meta_CycCnt m_Meta_CycCnt;
                                    ADAS_Meta_CountryCode m_Meta_CountryCode;
                                    ADAS_Meta_RegionCode m_Meta_RegionCode;
                                    ADAS_Meta_DrvSide m_Meta_DrvSide;
                                    ADAS_Meta_SpdUnits m_Meta_SpdUnits;
                                    ADAS_Meta_ProtVer_Major m_Meta_ProtVer_Major;
                                    ADAS_Meta_ProtVer_Minor m_Meta_ProtVer_Minor;
                                    ADAS_Meta_ProtVer_MinorSub m_Meta_ProtVer_MinorSub;
                                    ADAS_Meta_HwVer m_Meta_HwVer;
                                    ADAS_Meta_MapProvider m_Meta_MapProvider;
                                    ADAS_Meta_MapVerYear m_Meta_MapVerYear;
                                    ADAS_Meta_MapVerQtr m_Meta_MapVerQtr;
                                  };

#endif

