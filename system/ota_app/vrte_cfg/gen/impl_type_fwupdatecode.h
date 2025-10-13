#ifndef IMPL_TYPE_FWUPDATECODE_H
#define IMPL_TYPE_FWUPDATECODE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_fwupdatecode.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using FwUpdateCode = enum class FwUpdateCode:uint8_t {
                        NORMAL = 0U, 
                        IN_PROGRESS, 
                        COMPLETE_WAIT_FOR_REBOOT, 
                        FW_FILE_NOT_FOUND, 
                        FW_FILE_OPERATION_ERROR, 
                        FW_FILE_READ_ERROR, 
                        FW_FILE_SIZE_ERROR, 
                        GENERIC_ERROR
                      };

#endif

