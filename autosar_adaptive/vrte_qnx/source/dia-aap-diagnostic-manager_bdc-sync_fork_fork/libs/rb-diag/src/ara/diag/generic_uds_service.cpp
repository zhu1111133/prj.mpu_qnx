/*!
 * \file
 *
 * \brief     GenericUDSService class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/diag/generic_uds_service.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/GenericUdsServiceImpl.h>

namespace ara {

namespace diag {

// default definition for destructor
GenericUDSService::~GenericUDSService() = default;

GenericUDSService::GenericUDSService( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ReentrancyType reentrancy_type )
   :   m_impl( std::make_shared<Impl>( ara_diag_instance_specifier, this ) )
{
   static_cast<void>( reentrancy_type );
   // register service
   m_impl->registerHandler( m_impl );
}

ara::core::Result<void> GenericUDSService::Offer() const
{
   return m_impl->offer();
}

void GenericUDSService::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace diag

} // namespace ara
