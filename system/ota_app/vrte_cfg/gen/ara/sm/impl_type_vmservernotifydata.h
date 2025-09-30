#ifndef IMPL_TYPE_ARA_SM_VMSERVERNOTIFYDATA_H
#define IMPL_TYPE_ARA_SM_VMSERVERNOTIFYDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_vmservernotifydata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "ara/sm/impl_type_vmstatetype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        /**********************************************
         * vm server notify type definition
         */
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using VMServerNotifyData = struct VMServerNotifyData {
                                      ara::sm::VMStateType notify_vm_state;
                                    };
    }
}

#endif

