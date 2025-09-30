#ifndef IMPL_TYPE_ADAS_STRT_HPAENDPOS_H
#define IMPL_TYPE_ADAS_STRT_HPAENDPOS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hpaendpos.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_strt_slotpoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HpaEndPos = struct ADAS_strt_HpaEndPos {
                               ADAS_strt_SlotPoint m_EndPosCenterPoint;
                               ADAS_strt_SlotPoint m_EndSlotPoint0Top1;
                               ADAS_strt_SlotPoint m_EndSlotPoint1Top2;
                               ADAS_strt_SlotPoint m_EndSlotPoint2Bottom1;
                               ADAS_strt_SlotPoint m_EndSlotPoint3Bottom2;
                             };

#endif

