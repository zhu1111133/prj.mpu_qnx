#ifndef IMPL_TYPE_STRUCT_ROUTEMATCHINGRESULT_H
#define IMPL_TYPE_STRUCT_ROUTEMATCHINGRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_routematchingresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_dataint8.h"
#include "impl_type_datauint16.h"
#include "impl_type_enum_routemmerror.h"
#include "impl_type_enum_routemmstatus.h"
#include "impl_type_array_routemmseg.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_RouteMatchingResult = struct Struct_RouteMatchingResult {
                                      DataUint16 m_sdRtHandle;
                                      DataUint16 m_hdRtHandle;
                                      Enum_RouteMMStatus m_routeMMStatus;
                                      Enum_RouteMMError m_routeMMError;
                                      DataInt8 m_routeMMErrorValid;
                                      Array_RouteMMSeg m_routeMatchSegs;
                                    };

#endif

