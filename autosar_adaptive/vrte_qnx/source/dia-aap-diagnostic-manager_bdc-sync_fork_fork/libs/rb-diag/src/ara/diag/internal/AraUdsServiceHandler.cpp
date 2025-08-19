//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "AraUdsServiceHandler.h"
#include <ara/core/promise.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/code_annotation.h>  // for CTC annotation
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

namespace internal {

AraUdsServiceHandler::AraUdsServiceHandler( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier )
   : IUdsServiceHandler{},
     m_ara_diag_instance_specifier{ f_ara_diag_instance_specifier }
{
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A8-4-11", "PWI #51869" )
void AraUdsServiceHandler::registerHandler( std::shared_ptr<AraUdsServiceHandler> f_handler )
{
   if( this != f_handler.get() )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "registerHandler() must be called with the argument being a shared_ptr to the service handler itself." );
   }

   implRegisterHandler( static_cast<std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>>( f_handler ) );
}

ara::core::Result<void> AraUdsServiceHandler::offer()
{
   if( m_isOffered == true )
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   }
   m_isOffered = true;
   implOffer();

   return ara::core::Result<void>::FromValue();
}

void AraUdsServiceHandler::stopOffer()
{
   if( m_isOffered == false )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << "AraUdsServiceHandler::stopOffer called but offer() was not called";
   }
   m_isOffered = false;
   implStopOffer();
}

// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> AraUdsServiceHandler::process(
   std::uint32_t f_requestId,
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo )
{
   if( !m_isOffered )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                                           serviceResponse { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject };
      ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode> promise {};
      promise.set_value( serviceResponse );

      return promise.get_future();
   }

   CancelNotifier      cancelNotifier { f_requestId };
   CancellationHandler cancellationHandler { std::move( cancelNotifier.getCancellationHandler() ) };

   // UdsServiceRequestType::Confirmation may be called multiple times at the same time, so we don't controlled by request id
   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation != f_requestType )
   {
      std::unique_lock<std::mutex> cancelNotifierLock { m_cancelNotifierMutex };

      auto isRequestNewer { m_cancelNotifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( cancelNotifier ) ) };

      // if re-ordering is detected, reject the current process().
      if( !isRequestNewer )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << "AraUdsServiceHandler::process called re-ordering was detected";

         bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                                           serviceResponse { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject };
         ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode> promise {};
         promise.set_value( serviceResponse );

         return promise.get_future();
      }
   }

   std::unique_lock<std::mutex> implProcessLock { m_implProcessMutex };

   return implProcess( f_requestType, f_requestData, f_metaInfo, std::move( cancellationHandler ) );
}

void AraUdsServiceHandler::cancel( std::uint32_t f_requestId )
{
   if( m_isOffered )
   {
      {
         std::unique_lock<std::mutex> cancelNotifierLock { m_cancelNotifierMutex };
         bool                         result { m_cancelNotifier.requestNotify( f_requestId ) };

         if( !result )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << "AraUdsServiceHandler::cancel called re-ordering was detected, so skip cancel notify";
         }
      }
   }
}

void AraUdsServiceHandler::initRequestId()
{
   // @TODO: replace with cancel.
   m_cancelNotifier.initRequestId();
}

} // namespace internal

} // namespace diag

} // namespace ara
