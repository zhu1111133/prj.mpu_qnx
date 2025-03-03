//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "CancelNotifier.h"
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

namespace {

static constexpr uint32_t INVALID_REQUEST_ID { 0U };

}

namespace internal {

CancelNotifier::~CancelNotifier() = default;

CancellationHandler CancelNotifier::getCancellationHandler( void )
{
   CancellationHandler cancellationHandler { m_promise.get_future(), s_privateApi };

   return cancellationHandler;
}

bool CancelNotifier::checkAndUpdateCancelNotifierIfRequestIsNewer( CancelNotifier&& f_notifier )
{
   if( !isValid() )
   {
      // cancel and daemon restart case, no request in progress
      *this = std::move( f_notifier );
   }
   else if( f_notifier.isValid() && isRequestIdNewer( f_notifier.m_requestId ) )
   {
      // two requests active in the same order as given by daemon, cancel of first request not yet called
      cancel(); // cancel first request
      *this = std::move( f_notifier );
   }
   else
   {
      // two requests active in wrong order, different as given by daemon, second (older) request is ignored
      // -> m_requestId not copied, promise not moved
      return false;
   }

   return true;
}

void CancelNotifier::initRequestId()
{
   cancel();
}

bool CancelNotifier::isRequestIdNewer( std::uint32_t f_requestId ) const
{
   static constexpr uint32_t divideInHalf { 2U };

   if( f_requestId >= m_requestId )
   {
      return ( f_requestId - m_requestId ) <= ( UINT32_MAX / divideInHalf );
   }
   else
   {
      // Either the request is older or the request ID wrapped
      return ( m_requestId - f_requestId ) > ( UINT32_MAX / divideInHalf );
   }
}

void CancelNotifier::cancel()
{
   if( isValid() )
   {
      m_promise.set_value();
      m_requestId = INVALID_REQUEST_ID;
   }
}

bool CancelNotifier::isValid( void ) const
{
   return( INVALID_REQUEST_ID != m_requestId );
}

bool CancelNotifier::requestNotify( uint32_t f_requestId )
{
   if( f_requestId == m_requestId )
   {
      cancel();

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
