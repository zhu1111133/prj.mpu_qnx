//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/cancellation_handler.h"
#include <bosch/vrte/dia/code_annotation.h>

namespace ara {

namespace diag {

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
CancellationHandler::CancellationHandler( ara::core::Future<void> f_future, const ara::diag::internal::PrivateApi& )
   : m_future( std::move( f_future ) )
{
}

bool CancellationHandler::IsCanceled() const
{
   bool isCanceled { false };

   if( m_future.valid() )
   {
      auto futureStatus { m_future.wait_for( std::chrono::milliseconds( 0 ) ) };

      if( ara::core::future_status::kReady == futureStatus )
      {
         isCanceled = true;
      }
   }
   else
   {
      // If the future is not even valid any more we should also return true
      // because the promise was destroyed for some reason.
      isCanceled = true;
   }

   return isCanceled;
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void CancellationHandler::SetNotifier( std::function<void (void)> notifier )
{
   if( m_future.valid() )
   {
      // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
      m_future = m_future.then( [notifier](ara::core::Future<void>)
            {
               notifier();
            } );
   }
}

} // namespace diag

} // namespace ara
