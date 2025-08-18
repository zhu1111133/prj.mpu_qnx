#ifndef IMPL_TYPE_ARA_UCM_TRANSFERIDTYPE_H
#define IMPL_TYPE_ARA_UCM_TRANSFERIDTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/ucm/impl_type_transferidtype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace ucm {
        using TransferIdType = ara::core::Array<uint8_t, 16>;
    }
}

#endif

