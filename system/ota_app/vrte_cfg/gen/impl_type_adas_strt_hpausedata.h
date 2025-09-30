#ifndef IMPL_TYPE_ADAS_STRT_HPAUSEDATA_H
#define IMPL_TYPE_ADAS_STRT_HPAUSEDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hpausedata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_val_hpavpagivewaypedtimes.h"
#include "impl_type_adas_val_hpavpagivewayvehtimes.h"
#include "impl_type_adas_val_parkingprocesstaketime.h"
#include "impl_type_gen_val_unit8.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HpaUseData = struct ADAS_strt_HpaUseData {
                                ADAS_val_ParkingDist m_HpaCruiseDist;
                                ADAS_val_ParkingProcessTakeTime m_HpaCruiseTime;
                                ADAS_val_HPAVPAGiveWayPedTimes m_HPAVPAGiveWayPedTimes;
                                ADAS_val_HPAVPAGiveWayVehTimes m_HPAVPAGiveWayVehTimes;
                                Gen_val_unit8 m_HPASpeedBumpNum;
                              };

#endif

