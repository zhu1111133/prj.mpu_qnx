//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_BYTEMATCHOPERATIONTYPE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_BYTEMATCHOPERATIONTYPE_H_INCLUDED
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace authentication {

using ByteMatchOperationType = enum class ByteMatchOperationType:uint8_t
{
   enMatch   = 0x00U,
   enIgnore  = 0x01U,
   enInvalid = 0x02U
};

}

}

}

}

}

}
#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_BYTEMATCHOPERATIONTYPE_H_INCLUDED
