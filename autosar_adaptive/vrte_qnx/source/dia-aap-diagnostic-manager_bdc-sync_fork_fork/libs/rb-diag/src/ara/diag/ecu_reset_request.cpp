//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/ecu_reset_request.h>
#include <ara/diag/internal/EcuResetRequestImpl.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

// default definition for destructor
EcuResetRequest::~EcuResetRequest() = default;

EcuResetRequest::EcuResetRequest( const ara::core::InstanceSpecifier& specifier )
   : m_impl( std::make_shared<Impl>( specifier, this ) )
{
}

/**
 * \brief This Offer will enable the DM to forward request messages to this handler
 * \return ara::core::Result
 */
ara::core::Result<void> EcuResetRequest::Offer() const
{
   return m_impl->offer();
}

/**
 * \brief This StopOffer will disable the forwarding of request messages from DM
 * \return None
 */
void EcuResetRequest::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace diag

} // namespace ara
