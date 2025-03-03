#include <bosch/vrte/dia/generic_data_element.h>
#include <bosch/vrte/dia/rb_diag_udsservices/internal/GenericDataElementImpl.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace bosch {

namespace vrte {

namespace dia {

// RULECHECKER_comment(1,1, check_parameter_name_match, "reentrancyType is not used here, see PWI #27098", false);
GenericDataElement::GenericDataElement( const ara::core::InstanceSpecifier& specifier, ara::diag::ReentrancyType )
   : m_impl( std::make_shared<Impl>( specifier, this ) )
{
   // register service
   m_impl->registerHandler( m_impl );
}

ara::core::Result<void> GenericDataElement::Offer() const
{
   return m_impl->offer();
}

void GenericDataElement::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace dia

} // namespace vrte

} // namespace bosch
