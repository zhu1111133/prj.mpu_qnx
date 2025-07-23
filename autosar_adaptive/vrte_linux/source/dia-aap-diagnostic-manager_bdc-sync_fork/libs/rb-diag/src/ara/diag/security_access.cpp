/*
 * security_acess.cpp
 *
 *  Created on: 25.11.2020
 *      Author: HEX6LR
 */

#include <ara/diag/security_access.h>
#include <ara/diag/internal/SecurityAccessImpl.h>

namespace ara {

namespace diag {

// default definition for destructor
SecurityAccess::~SecurityAccess() = default;

// RULECHECKER_comment(1, 1, check_parameter_name_match, "see PWI #27098", false);
SecurityAccess::SecurityAccess( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ReentrancyType )
   : m_impl( std::make_shared<Impl>( ara_diag_instance_specifier, this ) )
{
   // register service
   m_impl->registerHandler( m_impl );
}

ara::core::Result<void> SecurityAccess::Offer() const
{
   return m_impl->offer();
}

void SecurityAccess::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace diag

} // namespace ara
