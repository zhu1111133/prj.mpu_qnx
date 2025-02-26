#include "GenericDataIdentifierImpl_mock.h"
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

GenericDataIdentifier::Impl::Impl( const ara::core::InstanceSpecifier&, GenericDataIdentifier* interface_obj )
   : interfaceObj( interface_obj )
{
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType,
   ara::core::Span<const std::uint8_t>,
   const ara::diag::MetaInfo&,
   ara::diag::CancellationHandler )
{
   return {};
}

} //namespace diag

} //namespace ara
