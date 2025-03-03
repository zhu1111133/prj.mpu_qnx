//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_AUTHENTICATIONSTATE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_AUTHENTICATIONSTATE_H_INCLUDED

#include <cstdint>
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_diagnosticauthstate.h"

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

using AuthenticationState = struct AuthenticationState
{
   uint16_t                                                                            clientAddress;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState state;
};

}

}

}

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_AUTHENTICATIONSTATE_H_INCLUDED
