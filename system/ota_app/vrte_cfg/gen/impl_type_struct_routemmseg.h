#ifndef IMPL_TYPE_STRUCT_ROUTEMMSEG_H
#define IMPL_TYPE_STRUCT_ROUTEMMSEG_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_routemmseg.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_datauint32.h"
#include "impl_type_struct_geopos2d.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_RouteMMSeg = struct Struct_RouteMMSeg {
                             DataUint32 m_startMatchedLinkIdx;
                             DataUint32 m_startShapePointIdx;
                             Struct_GeoPos2D m_startMatchedPoint;
                             DataUint32 m_endMatchedLinkIdx;
                             DataUint32 m_endShapePointIdx;
                             Struct_GeoPos2D m_endMatchedPoint;
                             DataUint32 m_segLength;
                           };

#endif

