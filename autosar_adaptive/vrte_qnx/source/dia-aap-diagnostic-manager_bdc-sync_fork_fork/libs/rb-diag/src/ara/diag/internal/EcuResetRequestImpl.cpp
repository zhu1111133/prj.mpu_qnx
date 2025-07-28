//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "EcuResetRequestImpl.h"

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>

#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;

namespace ara {

namespace diag {

#if 0 // Not yet supported in VRTE
static constexpr uint8_t ENABLE_RAPID_SHUTDOWN_OFFSET { 0U };
#endif

EcuResetRequest::Impl::Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, EcuResetRequest* f_interfaceObj )
   : EcuResetHandlerSkeleton( ara::core::InstanceSpecifier( ara::core::String( f_araDiagInstanceSpecifier.ToString() ) + "__pEcuResetHandler" ) ),
     m_interfaceObj_p( f_interfaceObj ),
     // We use a factor of 2 because the promise for the cancel notifier is moved inside the class member m_cancelNotifier, and then, on the second call of processReset(), the promise is allocated again.
     // This leads to a required memory space of 2 promises.
     m_safeMemoryResourceCancel( 2U * ara::core::pmr::get_storage_requirement_of_promise<void, 1>() ),
     m_safeMemoryResourceProcess( ara::core::pmr::get_storage_requirement_of_promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, 1>() ),
     m_safeMemoryResourceProcessContinuation( ara::core::pmr::get_storage_requirement_of_callable<decltype( &onResetOperationResultFutureReady )>() ),
     m_polymorphicAllocatorCancel( &m_safeMemoryResourceCancel ),
     m_polymorphicAllocatorProcess( &m_safeMemoryResourceProcess ),
     m_polymorphicAllocatorProcessContinuation( &m_safeMemoryResourceProcessContinuation )
{
}

ara::core::Result<void> EcuResetRequest::Impl::offer()
{
   if( m_isOffered )
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   }
   m_isOffered = true;
   ara::core::Result<void> result { OfferService() };

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << "EcuResetRequest::Impl::offer failed!";
   }

   return ara::core::Result<void>::FromValue();
}

void EcuResetRequest::Impl::stopOffer()
{
   if( !m_isOffered )
   {
      Logger::getLogger().LogInfo() << "EcuResetRequest::Impl::stopOffer called, but offer() was not called!";

      return;
   }
   m_isOffered = false;
   StopOfferService();
}

ResetRequestType EcuResetRequest::Impl::extractResetType( std::uint8_t f_resetType )
{
   ResetRequestType requestResetType;

   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-1", "PWI #49860" )
   static constexpr uint8_t SOFT_RESET { 3U };

   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-1", "PWI #49860" )
   static constexpr uint8_t KEYOFFON_RESET { 2U };

   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-1", "PWI #49860" )
   static constexpr uint8_t HARD_RESET { 1U };

   switch( f_resetType )
   {
      case HARD_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kHardReset;
         break;
      }

      case KEYOFFON_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kKeyOffOnReset;
         break;
      }

      case SOFT_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kSoftReset;
         break;
      }

      default:
      {
         requestResetType = ara::diag::ResetRequestType::kCustomReset;
         break;
      }
   }

   return requestResetType;
}

// RULECHECKER_comment(2, 1, check_max_parameters, "refactored with WI #43213", true);
COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-3", "PWI #55053" )
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> EcuResetRequest::Impl::processReset(
   uint32_t                                                                              f_requestId,
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType f_requestType,
   uint8_t                                                                               f_resetType,
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType          f_metaInfo

   )
{
   std::unique_lock<std::mutex> processLock { m_processMutex };

   if( !m_isOffered )
   {
      return createFutureWithResponse( UdsServiceNegativeResponseCode::kGeneralReject );
   }

   if( f_requestId == 0U ) //rb-dm restarted, initialize/reset request ID
   {
      m_cancelNotifier.initRequestId();
      f_requestId++;
   }

   ara::diag::internal::CancelNotifier cancelNotifier { f_requestId, m_polymorphicAllocatorCancel };

   CancellationHandler cancellationHandler { std::move( cancelNotifier.getCancellationHandler() ) };

   {
      std::unique_lock<std::mutex> cancelNotifierLock { m_cancelNotifierMutex };

      auto isRequestNewer { m_cancelNotifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( cancelNotifier ) ) };

      // if re-ordering is detected, reject the current process().
      if( !isRequestNewer )
      {
         Logger::getLogger().LogWarn() << "EcuResetRequest::Impl::process called re-ordering was detected";

         return createFutureWithResponse( UdsServiceNegativeResponseCode::kGeneralReject );
      }
   }

   if( UdsServiceRequestType::EcuResetRequest == static_cast<UdsServiceRequestType>( f_requestType ) )
   {
      auto resetType { extractResetType( f_resetType ) };

      ara::core::Optional<uint8_t> customResetId {};

      if( ara::diag::ResetRequestType::kCustomReset == resetType )
      {
         customResetId = f_resetType;
      }

      auto requestResetOutputFuture { m_interfaceObj_p->RequestReset( resetType, customResetId, ara::diag::MetaInfo{ f_metaInfo }, std::move( cancellationHandler ) ) };

      return requestResetOutputFuture.then( m_polymorphicAllocatorProcessContinuation, EcuResetRequest::Impl::onResetOperationResultFutureReady );
   }

   if( UdsServiceRequestType::ExecuteReset == static_cast<UdsServiceRequestType>( f_requestType ) )
   {
      m_interfaceObj_p->ExecuteReset( ara::diag::MetaInfo{ f_metaInfo } );

      return createFutureWithResponse( UdsServiceNegativeResponseCode::kPositiveResponse );
   }

#if 0 // Not yet supported in VRTE
   if( UdsServiceRequestType::EnableRapidShutdown == static_cast<UdsServiceRequestType>( f_requestType ) )
   {
      bool enable { false };

      if( f_requestData[ENABLE_RAPID_SHUTDOWN_OFFSET] == 1U )
      {
         enable = true;
      }
      auto enableRapidShutdownOutputFuture { m_interfaceObj_p->EnableRapidShutdown( enable, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return enableRapidShutdownOutputFuture.then( EcuResetRequestImpl::onEnableRapidShutdownResultFutureReady );
   }
#endif

   Logger::getLogger().LogError() << "EcuResetRequest::Impl::process: Invalid UdsServiceRequestType passed to method. " << static_cast<unsigned>( f_requestType );

   return createFutureWithResponse( UdsServiceNegativeResponseCode::kGeneralReject );
}

COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-3", "PWI #55053" )
void EcuResetRequest::Impl::cancelReset( const uint32_t f_requestId )
{
   if( m_isOffered )
   {
      std::unique_lock<std::mutex> cancelNotifierLock { m_cancelNotifierMutex };
      bool                         result { m_cancelNotifier.requestNotify( f_requestId ) };

      if( !result )
      {
         Logger::getLogger().LogWarn() << "EcuResetRequest::Impl::process called re-ordering was detected, so skip cancel notify";
      }
   }
}

///
// \brief Callback function called by the application after RequestReset()
//
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> EcuResetRequest::Impl::onResetOperationResultFutureReady( ara::core::Future<void> f_requestResetOutputFuture )
{
   const auto requestResetOperationResult { f_requestResetOutputFuture.GetResult() };

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset outputProcessReset {};

   if( requestResetOperationResult )
   {
      outputProcessReset.response_code = static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode>( UdsServiceNegativeResponseCode::kPositiveResponse );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset>::FromValue( outputProcessReset );
   }

   const core::ErrorCode error { requestResetOperationResult.Error() };

   if( error.Domain() != ara::diag::GetDiagDomain() )
   {
      // Return Error Code kGeneralReject if received error code is not from g_DiagUdsNrcErrorDomain
      outputProcessReset.response_code = static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode>( UdsServiceNegativeResponseCode::kGeneralReject );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset>::FromValue( outputProcessReset );
   }

   auto errorValue { static_cast<DiagErrc>( error.Value() ) };

   if( ( errorValue == DiagErrc::kRejected ) ||
       ( errorValue == DiagErrc::kRequestFailed ) ||
       ( errorValue == DiagErrc::kCustomResetTypeNotSupported ) ||
       ( errorValue == DiagErrc::kResetTypeNotSupported ) )
   {
      outputProcessReset.response_code = static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode>( UdsServiceNegativeResponseCode::kConditionsNotCorrect );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset>::FromValue( outputProcessReset );
   }

   outputProcessReset.response_code = static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode>( UdsServiceNegativeResponseCode::kGeneralReject );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset>::FromValue( outputProcessReset );
}

#if 0 // Not yet supported in VRTE
///
// \brief Callback function called by the application after EnableRapidShutdown()
//
ara::core::Result<ServiceResponse> EcuResetRequestImpl::onEnableRapidShutdownResultFutureReady( ara::core::Future<void> f_enableRapidShutdownOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> enableRapidShutdownOperationResult = f_enableRapidShutdownOutputFuture.GetResult();

   if( enableRapidShutdownOperationResult )
   {
      return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kPositiveResponse ) );
   }

   const core::ErrorCode error = enableRapidShutdownOperationResult.Error();

   if( error.Domain() != ara::diag::GetDiagDomain() )
   {
      // Return Error Code kGeneralReject if received error code is not from g_DiagUdsNrcErrorDomain
      return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );
   }

   auto errorValue { static_cast<DiagErrc>( error.Value() ) };

   if( ( errorValue == DiagErrc::kRejected ) ||
       ( errorValue == DiagErrc::kResetTypeNotSupported ) )
   {
      return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kConditionsNotCorrect ) );
   }

   return ara::core::Result<ServiceResponse>::FromValue( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );
}
#endif


ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> EcuResetRequest::Impl::createFutureWithResponse( UdsServiceNegativeResponseCode f_errorCode )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset outputProcessReset {};

   outputProcessReset.response_code = static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode>( f_errorCode );

   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> promise { std::allocator_arg, m_polymorphicAllocatorProcess };

   promise.set_value( outputProcessReset );

   return promise.get_future();
}

} // namespace diag

} // namespace ara
