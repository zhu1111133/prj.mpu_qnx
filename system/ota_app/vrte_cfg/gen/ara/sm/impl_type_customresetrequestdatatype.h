#ifndef IMPL_TYPE_ARA_SM_CUSTOMRESETREQUESTDATATYPE_H
#define IMPL_TYPE_ARA_SM_CUSTOMRESETREQUESTDATATYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_customresetrequestdatatype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "ara/sm/impl_type_customresetrequesttype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        // RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using CustomResetRequestDataType = struct CustomResetRequestDataType {
                                              ara::sm::CustomResetRequestType reset_type;
                                              uint32_t reset_deley_time;
                                            };
    }
}

#endif

