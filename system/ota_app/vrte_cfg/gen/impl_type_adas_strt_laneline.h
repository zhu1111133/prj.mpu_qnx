#ifndef IMPL_TYPE_ADAS_STRT_LANELINE_H
#define IMPL_TYPE_ADAS_STRT_LANELINE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_laneline.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_lineequation_c0.h"
#include "impl_type_adas_val_lineequation_c1.h"
#include "impl_type_adas_val_lineequation_c2.h"
#include "impl_type_adas_val_lineequation_c3.h"
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_float32.h"
#include "impl_type_adas_enum_linecolor.h"
#include "impl_type_adas_enum_linepositionindex.h"
#include "impl_type_adas_enum_linetype.h"
#include "impl_type_gen_val_id.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_LaneLine = struct ADAS_strt_LaneLine {
                              ADAS_enum_LinePositionIndex m_lineIndex;
                              Gen_val_ID m_lineId;
                              ADAS_enum_LineColor m_lineColor;
                              ADAS_enum_LineType m_lineType;
                              ADAS_val_LineEquation_C0 m_lineEquation_C0;
                              ADAS_val_LineEquation_C1 m_lineEquation_C1;
                              ADAS_val_LineEquation_C2 m_lineEquation_C2;
                              ADAS_val_LineEquation_C3 m_lineEquation_C3;
                              Gen_val_float32 m_laneLineWidth;
                              Gen_val_Coordinate_X m_lineStart_X;
                              Gen_val_Coordinate_Y m_lineStart_Y;
                              Gen_val_Coordinate_X m_lineEnd_X;
                              Gen_val_Coordinate_Y m_lineEnd_Y;
                            };

#endif

