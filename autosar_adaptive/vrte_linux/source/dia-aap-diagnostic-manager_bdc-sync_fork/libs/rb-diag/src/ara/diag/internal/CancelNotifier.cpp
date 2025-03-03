//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "CancelNotifier.h"
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

namespace internal {

CancelNotifier::CancelNotifier( uint32_t f_requestId )
   : m_requestId{ f_requestId },
     m_promise{ ara::core::Promise<void> {} }
{
}

CancelNotifier::~CancelNotifier() = default;

CancellationHandler CancelNotifier::getCancellationHandler( void )
{
   CancellationHandler cancellationHandler { m_promise.get_future(), s_privateApi };

   return cancellationHandler;
}

void CancelNotifier::updateCancelNotifierIfRequestIsNewer( CancelNotifier&& f_notifier )
{
   if( !isValid() )
   {
      // normal case, no request in progress
      *this = std::move( f_notifier );
   }
   else if( f_notifier.isValid() && isRequestIdNewer( f_notifier.m_requestId ) )
   {
      // two requests active in the same order as given by daemon, cancel of first request not yet called
      cancel(); // cancel first request
      *this = std::move( f_notifier );
   }
   else // to resolve SCA issue
   {
      // two requests active in wrong order, different as given by daemon, second (older) request is ignored
      // -> m_requestId not copied, promise not moved
   }
}

bool CancelNotifier::isRequestIdNewer( std::uint32_t f_requestId ) const
{
   return ( f_requestId - m_requestId ) <= ( UINT32_MAX / 2U ); // works also if UINT32_MAX boundary is reached
}

void CancelNotifier::cancel()
{
   m_promise.set_value();
}

uint32_t CancelNotifier::getRequestId( void ) const
{
   return m_requestId;
}

bool CancelNotifier::isValid( void ) const
{
   return( 0U != m_requestId );
}

bool CancelNotifier::requestNotify( uint32_t f_requestId )
{
   if( f_requestId == m_requestId )
   {
      cancel();

      // Reinitialize promise so that set_value() will not throw an exception the next time cancel() is called.
      m_requestId = 0U;
      m_promise   = ara::core::Promise<void> {};

      return true;
   }
   else
   {
      return false;
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
