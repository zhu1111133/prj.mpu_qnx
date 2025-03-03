//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "EventImpl.h"

#include <ara/core/abort.h>
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

namespace ara {

namespace diag {

namespace internal {

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactory;

constexpr std::size_t               MAX_SAMPLE_COUNT_EVENT_STATUS { 3U };
constexpr std::chrono::milliseconds EVENT_SERVICES_TIMEOUT_IN_MS { 500 };

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
EventImpl::EventImpl( const ara::core::InstanceSpecifier& f_instanceSpecifier, std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   : m_eventCfg( getEventPtrFromFlatbuffer( f_flatBufferPtr, f_instanceSpecifier ) ),
     m_eventProxy( getEventProxyHandle( m_eventCfg ) )
{
   Logger::getLogger().LogDebug() << __func__ << ": InstanceSpecifier = " << f_instanceSpecifier.ToString();
}

EventImpl::~EventImpl() = default;

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent> EventImpl::getEventPtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   if( ( nullptr == f_flatBufferPtr ) || ( nullptr == f_flatBufferPtr->events() ) )
   {
      Logger::getLogger().LogError() << __func__ << ": Configuration error!";

      return nullptr;
   }

   for( const auto& event : *f_flatBufferPtr->events() )
   {
      if( ( nullptr != event->eventInstanceSpecifier() ) && ( ara::core::StringView( event->eventInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         return std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent>( f_flatBufferPtr, event );
      }
   }

   return nullptr;
}

CRbDiagEventProxy::HandleType EventImpl::getEventProxyHandle( std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent> f_eventCfg )
{
   Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == f_eventCfg ) ||
       ( nullptr == f_eventCfg->monitorProcessIdentifier() ) ||
       ( nullptr == f_eventCfg->monitorInstanceSpecifier() ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Configuration mismatch" );
   }

   auto monitor_instance_identifier_string = ara::core::String( f_eventCfg->monitorProcessIdentifier()->str() + u8"$" + f_eventCfg->monitorInstanceSpecifier()->str() );

   Logger::getLogger().LogDebug() << __func__ << ": monitor_instance_identifier_string = " << monitor_instance_identifier_string;

   auto monitorInstanceIdentifier = ara::com::InstanceIdentifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( monitor_instance_identifier_string ) );

   return CAraComProxyFactory::getProxyHandle( monitorInstanceIdentifier );
}

ara::core::Result<ara::diag::Event::EventStatusByte> EventImpl::GetEventStatus()
{
   // TODO ASIL-B: Check with ara::com, if here is still dynamic memory allocation.
   // @dynmalloc
   auto eventStatusFuture = m_eventProxy.EventStatus.Get();

   // This is not ASIL-B, due to blocking for EVENT_SERVICES_TIMEOUT_IN_MS ms.
   auto status = eventStatusFuture.wait_for( EVENT_SERVICES_TIMEOUT_IN_MS );

   if( ara::core::future_status::kReady != status )
   {
      Logger::getLogger().LogError() << __func__ << ": Error m_eventProxy.EventStatus.Get()!";

      return ara::core::Result<ara::diag::Event::EventStatusByte>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   auto futureResult = eventStatusFuture.GetResult();

   if( !futureResult.HasValue() )
   {
      Logger::getLogger().LogError() << __func__ << ": Error eventStatusFuture.GetResult().HasValue()!";

      return ara::core::Result<ara::diag::Event::EventStatusByte>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   ara::diag::Event::EventStatusByte eventStatusByte;

   eventStatusByte.eventStatus = futureResult.Value();

   return ara::core::Result<ara::diag::Event::EventStatusByte>::FromValue( eventStatusByte );
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172 of VRTE Infrastructure Project", false);
ara::core::Result<void> EventImpl::SetEventStatusChangedNotifier( std::function<void (ara::diag::Event::EventStatusByte)> f_notifier )
{
   // Applications can reset / stop getting notified by handing over a nullptr.
   if( ( nullptr == f_notifier ) && ( nullptr == m_eventStatusChangedNotifier ) )
   {
      return ara::core::Result<void>::FromValue();
   }

   // Always call SetReceiveHandler to reduce cyclomatic complexity.
   // Probably the method is only called once at start up, so there is not really any harm or overhead.
   // There is also no need to ever unset the handler as it does not change.
   auto result = m_eventProxy.EventStatus.SetReceiveHandler( [this]()
            {
               return this->onEventStatus();
            } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Error, m_eventProxy.EventStatus.SetReceiveHandler()!";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   m_eventStatusChangedNotifier = f_notifier;

   if( nullptr == f_notifier )
   {
      m_eventProxy.EventStatus.Unsubscribe();
   }
   else
   {
      // @dynmalloc - Subscribe reserves the buffer in ara::com via dynamic memory allocation.
      result = m_eventProxy.EventStatus.Subscribe( MAX_SAMPLE_COUNT_EVENT_STATUS );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Error, m_eventProxy.EventStatus.Subscribe()!";

         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      }
   }

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<std::uint32_t> EventImpl::GetDTCNumber( ara::diag::DTCFormatType f_dtcFormat ) const
{
   Logger::getLogger().LogDebug() << __func__;

   if( ara::diag::DTCFormatType::kDTCFormatUDS != f_dtcFormat )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, DTCFormatType is not kDTCFormatUDS!";

      return ara::core::Result<std::uint32_t>::FromError( ara::diag::DiagErrc::kInvalidArgument );
   }

   if( nullptr == m_eventCfg )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, configuration mismatch!";

      return ara::core::Result<std::uint32_t>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   uint32_t dtcNumber = m_eventCfg->udsDtcValue();

   if( 0U == dtcNumber )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, dtcNumber is 0!";

      return ara::core::Result<std::uint32_t>::FromError( ara::diag::DiagErrc::kGenericError );
   }
   else
   {
      return ara::core::Result<std::uint32_t>::FromValue( dtcNumber );
   }
}

ara::core::Result<ara::diag::Event::DebouncingState> EventImpl::GetDebouncingStatus()
{
   // @dynmalloc - see method GetFaultDetectionCounter()
   auto result = GetFaultDetectionCounter();

   if( !result.HasValue() )
   {
      return ara::core::Result<ara::diag::Event::DebouncingState>::FromError( result.Error() );
   }

   auto fdc             = result.Value();
   auto debouncingState = ara::diag::Event::DebouncingState::kNeutral;

   if( fdc == 0 )
   {
      debouncingState = ara::diag::Event::DebouncingState::kNeutral;
   }
   else if( fdc == 127 )
   {
      debouncingState = ara::diag::Event::DebouncingState::kFinallyDefective;
   }
   else if( fdc == -128 )
   {
      debouncingState = ara::diag::Event::DebouncingState::kFinallyHealed;
   }
   else if( fdc > 0 )
   {
      debouncingState = ara::diag::Event::DebouncingState::kTemporarilyDefective;
   }
   else // fdc < 0
   {
      debouncingState = ara::diag::Event::DebouncingState::kTemporarilyHealed;
   }

   return ara::core::Result<ara::diag::Event::DebouncingState>::FromValue( debouncingState );
}

ara::core::Result<bool> EventImpl::GetTestComplete()
{
   // @dynmalloc - see method GetEventStatus()
   auto result = GetEventStatus();

   if( !result.HasValue() )
   {
      return ara::core::Result<bool>::FromError( result.Error() );
   }

   auto eventStatusByte = result.Value();

   auto isTestComplete = eventStatusByte.IsNotSet( ara::diag::EventStatusBit::kTestNotCompletedThisOperationCycle );

   return ara::core::Result<bool>::FromValue( isTestComplete );
}

ara::core::Result<ara::diag::sint8_t> EventImpl::GetFaultDetectionCounter()
{
   // TODO ASIL-B: Check with ara::com, if here is still dynamic memory allocation.
   // @dynmalloc
   auto faultDetectionCounterFuture = m_eventProxy.FaultDetectionCounter.Get();

   // This is not ASIL-B, due to blocking for EVENT_SERVICES_TIMEOUT_IN_MS ms.
   auto status = faultDetectionCounterFuture.wait_for( EVENT_SERVICES_TIMEOUT_IN_MS );

   if( ara::core::future_status::kReady != status )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, m_eventProxy.FaultDetectionCounter.Get()!";

      return ara::core::Result<ara::diag::sint8_t>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   auto futureResult = faultDetectionCounterFuture.GetResult();

   if( !futureResult.HasValue() )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, faultDetectionCounterFuture.GetResult().HasValue()!";

      return ara::core::Result<ara::diag::sint8_t>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   return ara::core::Result<ara::diag::sint8_t>::FromValue( futureResult.Value() );
}

void EventImpl::onEventStatus()
{
   auto eventStatusChangedNotifier = m_eventStatusChangedNotifier;

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result = m_eventProxy.EventStatus.GetNewSamples( [eventStatusChangedNotifier]( ara::com::SamplePtr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> samplePtr )
            {
               // following check can not be put outside of the lambda, because the samples must be collected
               if( nullptr == eventStatusChangedNotifier )
               {
                  return;
               }

               ara::diag::Event::EventStatusByte eventStatusByte;
               // No nullptr check needed because ara::com guarantees that the sample is present
               eventStatusByte.eventStatus = *samplePtr;
               eventStatusChangedNotifier( eventStatusByte );
            } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Error m_eventProxy.EventStatus.GetNewSamples()!";

      return;
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
