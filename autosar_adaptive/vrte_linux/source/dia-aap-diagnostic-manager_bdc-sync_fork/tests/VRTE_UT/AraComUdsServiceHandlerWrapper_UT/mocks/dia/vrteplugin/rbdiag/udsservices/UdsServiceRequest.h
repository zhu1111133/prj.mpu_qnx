//! @copyright  (c) 2023 ETAS GmbH. All rights reserved.

#ifndef VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED
#define VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <dia_Message.h>
#include <ara/core/span.h>
#include "gmock/gmock.h"
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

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

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
