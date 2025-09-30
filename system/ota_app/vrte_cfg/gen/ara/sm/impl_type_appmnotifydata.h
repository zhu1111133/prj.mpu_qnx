#ifndef IMPL_TYPE_ARA_SM_APPMNOTIFYDATA_H
#define IMPL_TYPE_ARA_SM_APPMNOTIFYDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_appmnotifydata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "ara/sm/impl_type_appmstatetype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using AppMNotifyData = struct AppMNotifyData {
                                  ara::sm::AppMStateType notify_appm_state;
                                };
    }
}

#endif

