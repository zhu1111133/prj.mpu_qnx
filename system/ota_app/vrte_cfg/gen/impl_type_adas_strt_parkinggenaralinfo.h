#ifndef IMPL_TYPE_ADAS_STRT_PARKINGGENARALINFO_H
#define IMPL_TYPE_ADAS_STRT_PARKINGGENARALINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_parkinggenaralinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_parkingactivesubfuncst.h"
#include "impl_type_adas_enum_parkingdrioperateind.h"
#include "impl_type_adas_enum_parkingfailurereasonind.h"
#include "impl_type_adas_enum_parkingpauseind.h"
#include "impl_type_adas_enum_parkingquitind.h"
#include "impl_type_adas_enum_parkingvoiceremind.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ParkingGenaralInfo = struct ADAS_strt_ParkingGenaralInfo {
                                        ADAS_enum_ParkingActiveSubFuncSt m_ParkingActiveSubFuncSt;
                                        ADAS_enum_ParkingQuitInd m_ParkingQuitInd;
                                        ADAS_enum_ParkingDriOperateInd m_ParkingDriOperateInd;
                                        ADAS_enum_ParkingPauseInd m_ParkingPauseInd;
                                        ADAS_enum_ParkingFailureReasonInd m_ParkingFailureReasonInd;
                                        ADAS_enum_ParkingVoiceRemind m_ParkingVoiceRemind;
                                      };

#endif

