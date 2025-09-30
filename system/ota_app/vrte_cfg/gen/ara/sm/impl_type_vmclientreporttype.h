#ifndef IMPL_TYPE_ARA_SM_VMCLIENTREPORTTYPE_H
#define IMPL_TYPE_ARA_SM_VMCLIENTREPORTTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_vmclientreporttype.h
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
        using VMClientReportType = enum class VMClientReportType:uint8_t {
                                      NVDVMS_INIT_DONE = 1U, 
                                      NVDVMS_SUSPEND_DONE = 2U, 
                                      NVDVMS_RESUME_DONE = 4U, 
                                      NVDVMS_DEINIT_DONE = 8U, 
                                      NVDVMS_MAX = 9U
                                    };
    }
}

#endif

