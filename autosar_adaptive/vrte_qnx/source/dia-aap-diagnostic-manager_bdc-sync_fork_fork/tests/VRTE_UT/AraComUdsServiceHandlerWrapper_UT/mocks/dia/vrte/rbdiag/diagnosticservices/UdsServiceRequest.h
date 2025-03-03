//! @copyright  (c) 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <dia_Message.h>
#include <ara/core/span.h>
#include "gmock/gmock.h"
#include <memory>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class UdsServiceRequest
{
public:
   UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, ara::core::Span<const std::uint8_t>, std::shared_ptr<dia::ukernel::Message> )
   {
   }

   MOCK_METHOD( ara::core::Span<const std::uint8_t>, getData, ( ) );
   MOCK_METHOD( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, getType, ( ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::Message>, getMessage, ( ) );
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED
