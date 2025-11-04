#ifndef IMPL_TYPE_TRANSFERSTATETYPE_H
#define IMPL_TYPE_TRANSFERSTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_transferstatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using TransferStateType = enum class TransferStateType:uint8_t {
                             kIdle = 0x00U, 
                             kSyncing = 0x01U, 
                             kTransferring = 0x02U, 
                             kUpdating = 0x03U, 
                             kCancelling = 0x04U
                           };

#endif

