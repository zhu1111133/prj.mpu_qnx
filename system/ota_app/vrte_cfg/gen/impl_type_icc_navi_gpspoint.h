#ifndef IMPL_TYPE_ICC_NAVI_GPSPOINT_H
#define IMPL_TYPE_ICC_NAVI_GPSPOINT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_navi_gpspoint.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_navi_latitude.h"
#include "impl_type_icc_navi_longitude.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_Navi_GpsPoint = struct ICC_Navi_GpsPoint {
                             ICC_Navi_Longitude m_Longitude;
                             ICC_Navi_Latitude m_Latitude;
                           };

#endif

