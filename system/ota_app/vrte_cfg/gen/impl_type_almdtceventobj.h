#ifndef IMPL_TYPE_ALMDTCEVENTOBJ_H
#define IMPL_TYPE_ALMDTCEVENTOBJ_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_almdtceventobj.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_almdtchighbyte.h"
#include "impl_type_almdtclowbyte.h"
#include "impl_type_almdtcmiddlebyte.h"
#include "impl_type_almdtcstatus.h"
#include "impl_type_almunitid.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using AlmDtcEventObj = struct AlmDtcEventObj {
                          AlmUnitId m_almUnitId;
                          AlmDtcHighByte m_almDtcHighByte;
                          AlmDtcMiddleByte m_almDtcMiddleByte;
                          AlmDtcLowByte m_almDtcLowByte;
                          AlmDtcStatus m_almDtcStatus;
                        };

#endif

