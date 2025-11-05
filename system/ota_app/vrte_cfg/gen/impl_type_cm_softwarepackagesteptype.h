#ifndef IMPL_TYPE_CM_SOFTWAREPACKAGESTEPTYPE_H
#define IMPL_TYPE_CM_SOFTWAREPACKAGESTEPTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_cm_softwarepackagesteptype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using CM_SoftwarePackageStepType = enum class CM_SoftwarePackageStepType:uint8_t {
                                      kTransfer = 0x00U, 
                                      kProcess = 0x01U, 
                                      kPreActivate = 0x02U, 
                                      kVerify = 0x03U
                                    };

#endif

