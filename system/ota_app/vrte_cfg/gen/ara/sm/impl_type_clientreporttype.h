#ifndef IMPL_TYPE_ARA_SM_CLIENTREPORTTYPE_H
#define IMPL_TYPE_ARA_SM_CLIENTREPORTTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_clientreporttype.h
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
        using ClientReportType = enum class ClientReportType:uint8_t {
                                    APP_INIT_DONE = 1U, 
                                    APP_DEINIT_DONE = 8U, 
                                    APP_MAX = 9U
                                  };
    }
}

#endif

