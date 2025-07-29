/*!
 * \file
 *
 * \brief      DTCInformation Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "DTCInformationImpl.h"
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

namespace ara {

namespace diag {

namespace internal {

constexpr auto DTC_INFORMATION_FUTURE_TIMEOUT = std::chrono::milliseconds( 500 );
// Temporary timeout until AUTOSAR solution is provided.
constexpr auto   DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT = std::chrono::seconds( 5 );
constexpr size_t DTC_INFORMATION_MAX_SAMPLE_COUNT { 3UL };

using DTCStatusChangedType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType;
using Common               = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
DTCInformationImpl::DTCInformationImpl( const ara::core::InstanceSpecifier&                           f_specifier,
                                        std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   : m_dtcInformationPtr( getDTCInformationPtrFromFlatbuffer( f_flatBufferPtr, f_specifier ) )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": specifier = " << f_specifier.ToString();

   initDTCInformationProxy();
}

DTCInformationImpl::~DTCInformationImpl() = default;

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> DTCInformationImpl::getDTCInformationPtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> retDTCInformationPtr { nullptr };

   if( ( nullptr == f_flatBufferPtr ) || ( nullptr == f_flatBufferPtr->dtcInformations() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": configuration error!";

      return nullptr;
   }

   for( const auto& dtcInformation : *f_flatBufferPtr->dtcInformations() )
   {
      if( ( nullptr != dtcInformation->dtcInformationInstanceSpecifier() ) &&
          ( ara::core::StringView( dtcInformation->dtcInformationInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         retDTCInformationPtr = std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation>( f_flatBufferPtr, dtcInformation );
         break;
      }
   }

   return retDTCInformationPtr;
}

void DTCInformationImpl::initDTCInformationProxy()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == m_dtcInformationPtr ) || ( nullptr == m_dtcInformationPtr->memoryId() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": DTCInformation configuration mismatch";

      return;
   }

   ara::core::String instanceIdentifierString = m_dtcInformationPtr->memoryId()->str();

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug()
      << __func__ << ": instanceIdentifierString = " << instanceIdentifierString;

   ara::com::InstanceIdentifier instance_identifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instanceIdentifierString ) );

   //
   // Create proxy
   //
   auto dtcInfoHandleFuture = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactory::getProxyHandleAsync( instance_identifier );

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   (void) dtcInfoHandleFuture.then( [this](auto f_dtcInfoHandleFuture) -> void
            {
               this->onDTCInformationHandleFutureReady( std::forward<decltype( f_dtcInfoHandleFuture )>( f_dtcInfoHandleFuture ) );
            } );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void DTCInformationImpl::onDTCInformationHandleFutureReady( ara::core::Future<DTCInformationProxy::HandleType> f_dtcInfoHandleFuture )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "DTCInformationImpl::onDTCInformationHandleFutureReady()";

   auto handle = f_dtcInfoHandleFuture.get();

   m_proxy = std::make_unique<DTCInformationProxy>( handle );

   subscribeAtProxyForDtcStatusChanges();
}

/// @brief Function may be called twice, resulting in duplicate Subscribe(). Second call ignored per ARA COM SWS_CM_00141.
void DTCInformationImpl::subscribeAtProxyForDtcStatusChanges() const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_notifier )
   {
      auto result = m_proxy->m_dtcStatusChanged.SetReceiveHandler( [this]()
               {
                  DtcStatusChangedNotifierCallback();
               } );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "DTCInformationImpl::subscribeAtProxyForDtcStatusChanges: SetReceiveHandler failed!";

         return;
      }

      result = m_proxy->m_dtcStatusChanged.Subscribe( DTC_INFORMATION_MAX_SAMPLE_COUNT );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "DTCInformationImpl::subscribeAtProxyForDtcStatusChanges: Subscribe failed!";

         return;
      }

      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "Subscribed to service";
   }
}

ara::core::Result<void> DTCInformationImpl::implClear( std::uint32_t f_dtcGroup )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_isClearInProgress.load() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": another clear already in progress";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kBusy );
   }

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": invalid proxy";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kFailed );
   }

   m_isClearInProgress.store( true );

   auto futureClear = m_proxy->Clear( f_dtcGroup );
   auto status      = futureClear.wait_for( DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT );

   m_isClearInProgress.store( false );

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << __func__ << ": future.wait_for " << DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT.count() << "[s] timeout";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result = futureClear.GetResult();

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kFailed );
   }

   if( result.Value().f_applicationErrorSet == Common::kNoError )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Successfully clear DTCGroup";

      return ara::core::Result<void>();
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Unsuccessfully clear DTCGroup";

      return ara::core::Result<void>::FromError( static_cast<ara::diag::DiagErrc>( result.Value().f_applicationErrorSet ) );
   }
}

ara::core::Result<UdsDtcStatusByteType> DTCInformationImpl::implGetCurrentStatus( std::uint32_t dtc ) const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   auto return_result = ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kGenericError );

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": invalid proxy";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   auto future = m_proxy->GetCurrentStatus( dtc );
   auto status = future.wait_for( DTC_INFORMATION_FUTURE_TIMEOUT );

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << __func__ << ": future.wait_for" << DTC_INFORMATION_FUTURE_TIMEOUT.count() << "[ms] timeout";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result = future.GetResult();

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   if( result.Value().f_applicationErrorSet == Common::kGenericError )
   {
      return_result = ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kGenericError );
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result GenericError";

      return return_result;
   }
   else if( result.Value().f_applicationErrorSet == Common::kNoSuchDTC )
   {
      return_result = ara::core::Result<UdsDtcStatusByteType>::FromError( ara::diag::DiagErrc::kNoSuchDTC );
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result NoSuchDTC";

      return return_result;
   }
   else
   {
      return_result = ara::core::Result<UdsDtcStatusByteType>::FromValue( result.Value().f_udsDTCStatusByte );
   }

   return return_result;
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> DTCInformationImpl::implSetDTCStatusChangedNotifier( DTCInformationImpl::notifierFuncType notifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   this->m_notifier = notifier;

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": proxy not available";

      return ara::core::Result<void>::FromValue();
   }

   if( !notifier )
   {
      m_proxy->m_dtcStatusChanged.Unsubscribe();

      return ara::core::Result<void>::FromValue();
   }

   subscribeAtProxyForDtcStatusChanges();

   return ara::core::Result<void>::FromValue();
}

void DTCInformationImpl::DtcStatusChangedNotifierCallback( void ) const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid proxy";

      return;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<size_t> result = m_proxy->m_dtcStatusChanged.GetNewSamples( [this]( ara::com::SamplePtr<DTCStatusChangedType> samplePtr )
            {
               if( !samplePtr )
               {
                  bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid SamplePtr";

                  return;
               }
               auto tempNotifier = m_notifier;

               if( !tempNotifier )
               {
                  bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid notifier";

                  return;
               }
               auto dtcStatusChanged = *samplePtr;
               tempNotifier( dtcStatusChanged.m_dtc, UdsDtcStatusByteType( dtcStatusChanged.m_udsDTCStatusByteOld ),
                             UdsDtcStatusByteType( dtcStatusChanged.m_udsDTCStatusByteNew ) );
            } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": GetNewSample fail";
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
