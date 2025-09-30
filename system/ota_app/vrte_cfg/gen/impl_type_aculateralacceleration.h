#ifndef IMPL_TYPE_ACULATERALACCELERATION_H
#define IMPL_TYPE_ACULATERALACCELERATION_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_aculateralacceleration.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_lateralacceleration.h"
#include "impl_type_signalvalid.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ACULateralAcceleration = struct ACULateralAcceleration {
                                  LateralAcceleration m_ACULateralAcceleration;
                                  SignalValid m_ACULateralAccelerationSigVD;
                                };

#endif

