#ifndef IMPL_TYPE_ARA_SM_VMSTATETYPE_H
#define IMPL_TYPE_ARA_SM_VMSTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_vmstatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        /**********************************************
         * vm state type definition
         */
        using VMStateType = enum class VMStateType:uint8_t {
                               NVDVMS_INIT = 1U, 
                               NVDVMS_INIT_DONE = 2U, 
                               NVDVMS_OPERATIONAL_START = 3U, 
                               NVDVMS_OPERATIONAL = 4U, 
                               NVDVMS_SUSPEND_START = 5U, 
                               NVDVMS_SUSPEND = 6U, 
                               NVDVMS_RESUME_START = 7U, 
                               NVDVMS_RESUME = 8U, 
                               NVDVMS_RESUME_DONE = 9U, 
                               NVDVMS_DEINIT_PREPARE = 10U, 
                               NVDVMS_DEINIT_START = 11U, 
                               NVDVMS_DEINIT = 12U, 
                               NVDVMS_DEINIT_REBOOT = 13U, 
                               NVDVMS_MAX = 14U
                             };
    }
}

#endif

