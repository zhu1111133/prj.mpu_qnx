//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <ara/diag/authentication.h>
#include <ara/diag/internal/AuthenticationImpl.h>


namespace ara {

namespace diag {

// default definition for destructor
Authentication::~Authentication() = default;

Authentication::Authentication( const ara::core::InstanceSpecifier& specifier,
                                ReentrancyType                      reentrancyType )
   : m_impl( std::make_shared<Impl>( specifier, this ) )
{
   m_impl->registerHandler( m_impl );

   static_cast<void>( reentrancyType );
}

ara::core::Result<void> Authentication::Offer() const
{
   return m_impl->offer();
}

void Authentication::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace diag

} // namespace ara
