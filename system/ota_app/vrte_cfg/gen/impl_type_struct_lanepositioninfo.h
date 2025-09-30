#ifndef IMPL_TYPE_STRUCT_LANEPOSITIONINFO_H
#define IMPL_TYPE_STRUCT_LANEPOSITIONINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_lanepositioninfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_lanepositioninfo_heading.h"
#include "impl_type_lanepositioninfo_length.h"
#include "impl_type_lanepositioninfo_offset.h"
#include "impl_type_lanepositioninfo_offset_lateral.h"
#include "impl_type_datauint32.h"
#include "impl_type_datauint64.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_LanePositionInfo = struct Struct_LanePositionInfo {
                                   DataUint64 m_linkId;
                                   DataUint64 m_laneGroupId;
                                   LanePositionInfo_length m_length;
                                   LanePositionInfo_offset m_offset;
                                   LanePositionInfo_offset_Lateral m_offset_Lateral;
                                   LanePositionInfo_heading m_heading;
                                   DataUint32 m_laneNo;
                                 };

#endif

