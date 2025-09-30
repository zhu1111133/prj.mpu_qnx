#ifndef IMPL_TYPE_ICC_STRT_APAFREESLOTINFO_H
#define IMPL_TYPE_ICC_STRT_APAFREESLOTINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_apafreeslotinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_freeslottype.h"
#include "impl_type_icc_strt_slotpoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_ApaFreeSlotInfo = struct ICC_strt_ApaFreeSlotInfo {
                                    ICC_enum_FreeSlotType m_FreeSlotType;
                                    ICC_strt_SlotPoint m_FreeSlotPoint0Top1;
                                    ICC_strt_SlotPoint m_FreeSlotPoint1Top2;
                                    ICC_strt_SlotPoint m_FreeSlotPoint2Bottom1;
                                    ICC_strt_SlotPoint m_FreeSlotPoint3Bottom2;
                                  };

#endif

