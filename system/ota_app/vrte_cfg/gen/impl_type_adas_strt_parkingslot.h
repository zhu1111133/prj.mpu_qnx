#ifndef IMPL_TYPE_ADAS_STRT_PARKINGSLOT_H
#define IMPL_TYPE_ADAS_STRT_PARKINGSLOT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_parkingslot.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_slotstatus.h"
#include "impl_type_adas_enum_slottype.h"
#include "impl_type_adas_val_slotid.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_adas_strt_slotpoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_ParkingSlot = struct ADAS_strt_ParkingSlot {
                                 ADAS_val_SlotID m_SlotID;
                                 ADAS_enum_SlotType m_SlotType;
                                 ADAS_enum_SlotStatus m_SlotStatus;
                                 ADAS_strt_SlotPoint m_SlotPointTop1;
                                 ADAS_strt_SlotPoint m_SlotPointTop2;
                                 ADAS_strt_SlotPoint m_SlotPointBottom1;
                                 ADAS_strt_SlotPoint m_SlotPointBottom2;
                                 Gen_val_ID m_SlotNum;
                               };

#endif

