#include "GenericDataElementImpl_mock.h"
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace bosch {

namespace vrte {

namespace dia {

GenericDataElement::Impl::Impl( const ara::core::InstanceSpecifier&, bosch::vrte::dia::GenericDataElement* interface_obj )
   : interfaceObj( interface_obj )
{
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataElement::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType,
   ara::core::Span<const std::uint8_t>,
   const ara::diag::MetaInfo&,
   ara::diag::CancellationHandler )
{
   return {};
}

} // namespace dia

} // namespace vrte

} // namespace bosch
