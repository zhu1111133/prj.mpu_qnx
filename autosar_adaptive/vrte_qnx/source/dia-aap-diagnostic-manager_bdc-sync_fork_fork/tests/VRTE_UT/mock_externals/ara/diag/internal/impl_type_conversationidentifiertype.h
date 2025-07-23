#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_IMPL_TYPE_CONVERSATIONIDENTIFIERTYPE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_IMPL_TYPE_CONVERSATIONIDENTIFIERTYPE_H_INCLUDED

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/diag/internal/impl_type_conversationidentifiertype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "impl_type_string.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {

namespace diag {

namespace internal {

struct ConversationIdentifierType
{
   string   diagnosticProtocolKind;
   uint16_t diagnosticServerAddress;
   uint16_t testerAddress;
};

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_IMPL_TYPE_CONVERSATIONIDENTIFIERTYPE_H_INCLUDED
