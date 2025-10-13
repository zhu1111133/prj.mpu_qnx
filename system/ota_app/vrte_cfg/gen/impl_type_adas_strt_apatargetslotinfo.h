#ifndef IMPL_TYPE_ADAS_STRT_APATARGETSLOTINFO_H
#define IMPL_TYPE_ADAS_STRT_APATARGETSLOTINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_apatargetslotinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_slottype.h"
#include "impl_type_adas_enum_targetslotavailableparkintype.h"
#include "impl_type_adas_strt_slotpoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ApaTargetSlotInfo = struct ADAS_strt_ApaTargetSlotInfo {
                                       ADAS_strt_SlotPoint m_TargetSlotPoint0Top1;
                                       ADAS_strt_SlotPoint m_TargetSlotPoint1Top2;
                                       ADAS_strt_SlotPoint m_TargetSlotPoint2Bottom1;
                                       ADAS_strt_SlotPoint m_TargetSlotPoint3Bottom2;
                                       ADAS_enum_SlotType m_TargetSlotType;
                                       ADAS_enum_TargetSlotAvailableParkInType m_TargetSlotAvailableParkInType;
                                     };

#endif

