//! @copyright 2021-2023 ETAS GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h"

#include <ara/com/types.h>
#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/code_annotation.h>  // for CTC annotation

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_common::StringHasher;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactory;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;

CAraComRbDiagMonitorSkeleton::CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier&                           f_specifier,
                                                            const ara::core::String&                                      f_process_identifier,
                                                            // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
                                                            std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   :   IRbDiagMonitorSkeleton(),
       event::skeleton::CRbDiagEventSkeleton( ara::com::InstanceIdentifier( StringHasher::hash( f_process_identifier + u8"$" + ara::core::String( f_specifier.ToString() ) ) ) ),
       monitor::skeleton::CRbDiagMonitorSkeleton( ara::com::InstanceIdentifier( StringHasher::hash( f_process_identifier + u8"$" + ara::core::String( f_specifier.ToString() ) ) ) ),
       m_monitorSkeletonCallback_p( nullptr ),
       m_monitorCfg( getMonitorPtrFromFlatbuffer( f_flatBufferPtr, f_specifier ) ),
       m_operationCycleProxy( getOperationCycleProxyHandle( m_monitorCfg ) ),
       m_isDTCControlEnabled( true ),
       m_enableConditionsState( true ),
       m_enableConditionsProxyManager( std::make_unique<CEnableConditionsProxyManager>( m_monitorCfg, [this] (bool f_newEnableConditionsState)
               {
                  this->handleEnableConditionsStateChanged( f_newEnableConditionsState );
               } ) )
{
   Logger::getLogger().LogDebug() << __func__ << ": process_instance_specifier is " << f_process_identifier + u8"$" + ara::core::String( f_specifier.ToString() );

   registerForOperationCycleStateChanges();
}

void CAraComRbDiagMonitorSkeleton::registerForOperationCycleStateChanges()
{
   auto result = m_operationCycleProxy.m_state.SetReceiveHandler( [this]()
                  {
                     this->onOperationCycleUpdate();
                  } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Error, m_operationCycleProxy.m_state.SetReceiveHandler()!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ara::com SetReceiveHandler error" );
   }

   // @dynmalloc - Subscribe reserves the buffer in ara::com via dynamic memory allocation.
   result = m_operationCycleProxy.m_state.Subscribe( OPERATION_CYCLE_SUBSCRIBE_BUFFER_SIZE );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Error, m_operationCycleProxy.m_state.Subscribe()!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ara::com Subscribe error" );
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor> CAraComRbDiagMonitorSkeleton::getMonitorPtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   if( ( nullptr == f_flatBufferPtr ) || ( nullptr == f_flatBufferPtr->monitors() ) )
   {
      Logger::getLogger().LogError() << __func__ << ": Configuration error (nullptr or no monitors)!";

      return nullptr;
   }

   for( const auto& monitor : *f_flatBufferPtr->monitors() )
   {
      if( ( nullptr != monitor->monitorInstanceSpecifier() ) && ( ara::core::StringView( monitor->monitorInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         return std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor>( f_flatBufferPtr, monitor );
      }
   }

   Logger::getLogger().LogError() << __func__ << ": Configuration error (no monitor instance specifiers)!";

   return nullptr;
}

CRbDiagOperationCycleProxy::HandleType CAraComRbDiagMonitorSkeleton::getOperationCycleProxyHandle( std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor> f_monitorCfg )
{
   Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == f_monitorCfg ) ||
       ( nullptr == f_monitorCfg->operationCycleName() ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Configuration mismatch" );
   }

   ara::core::String operationCycleInstanceIdentifierString = f_monitorCfg->operationCycleName()->str();

   Logger::getLogger().LogDebug() << __func__ << ": operationCycleInstanceIdentifierString = " << operationCycleInstanceIdentifierString;

   ara::com::InstanceIdentifier operationCycleInstanceIdentifier( StringHasher::hash( operationCycleInstanceIdentifierString ) );

   return CAraComProxyFactory::getProxyHandle( operationCycleInstanceIdentifier );
}

void CAraComRbDiagMonitorSkeleton::offer( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback& f_callback )
{
   m_monitorSkeletonCallback_p = &f_callback;
   auto result = FaultDetectionCounter.RegisterGetHandler( [this]() -> ara::core::Future<int8_t>
                  {
                     return this->getFaultDetectionCounter();
                  } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: FaultDetectionCounter.RegisterGetHandler failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to register GetHandler for FaultDetectionCounter." );
   }

   ara::core::Result<void> fdc_update_result { FaultDetectionCounter.Update( m_monitorSkeletonCallback_p->getFaultDetectionCounter() ) };

   if( !fdc_update_result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: FaultDetectionCounter.Update failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to Update FaultDetectionCounter." );
   }

   ara::core::Result<void> event_offer_result { event::skeleton::CRbDiagEventSkeleton::OfferService() };

   if( !event_offer_result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: event::skeleton::CRbDiagEventSkeleton::OfferService() failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to OfferService for CRbDiagEventSkeleton." );
   }

   ara::core::Result<void> monitor_offer_result { monitor::skeleton::CRbDiagMonitorSkeleton::OfferService() };

   if( !monitor_offer_result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: monitor::skeleton::CRbDiagMonitorSkeleton::OfferService() failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to OfferService for CRbDiagMonitorSkeleton." );
   }
}

void CAraComRbDiagMonitorSkeleton::stopOffer()
{
   event::skeleton::CRbDiagEventSkeleton::StopOfferService();
   monitor::skeleton::CRbDiagMonitorSkeleton::StopOfferService();
}

void CAraComRbDiagMonitorSkeleton::initMonitor( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason )
{
   if( nullptr != m_monitorSkeletonCallback_p )
   {
      m_monitorSkeletonCallback_p->initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( f_reason ) );
   }
   else
   {
      Logger::getLogger().LogError() << "Error: CAraComRbDiagMonitorSkeleton::initMonitor() m_monitorSkeletonCallback_p is null!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }
}

void CAraComRbDiagMonitorSkeleton::handleControlDtcStatusChanged( bool const f_dtcControlEnabled )
{
   Logger::getLogger().LogDebug() << __func__;

   if( nullptr != m_monitorSkeletonCallback_p )
   {
      if( f_dtcControlEnabled )
      {
         // DTC control has been enabled, now check if enableConditions are fulfilled
         if( m_enableConditionsState.load() )
         {
            // EnableConditions are fulfilled and control DTC setting is enabled
            m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled );
         }
      }
      else
      {
         // DTC control has been disabled
         m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
      }

      // update the internal state with the new controlDTC status
      m_isDTCControlEnabled.store( f_dtcControlEnabled );
   }
   else
   {
      Logger::getLogger().LogError() << __func__ << "Error: m_monitorSkeletonCallback_p is nullptr!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }
}

void CAraComRbDiagMonitorSkeleton::handleEnableConditionsStateChanged( bool const f_newState )
{
   Logger::getLogger().LogDebug() << __func__;

   if( nullptr != m_monitorSkeletonCallback_p )
   {
      if( f_newState )                      // EnableConditions are fulfilled
      {
         if( m_isDTCControlEnabled.load() ) // Control DTC is enabled
         {
            m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled );
         }
      }
      else // EnableConditions are not fulfilled
      {
         m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
      }

      m_enableConditionsState.store( f_newState );
   }
   else
   {
      Logger::getLogger().LogError() << __func__ << "Error: m_monitorSkeletonCallback_p is nullptr!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }
}

bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc CAraComRbDiagMonitorSkeleton::reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction f_action )
{
   auto result = m_monitorAction.Send( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>( f_action ) );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::reportMonitorAction failed!";

      return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kGenericError;
   }
   else
   {
      return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError;
   }
}

void CAraComRbDiagMonitorSkeleton::updateEventStatus( ERbDiagEventStatus f_newStatus )
{
   auto result = EventStatus.Update( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( f_newStatus ) );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::updateEventStatus failed!";

      return;
   }
}

void CAraComRbDiagMonitorSkeleton::onOperationCycleUpdate()
{
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result = m_operationCycleProxy.m_state.GetNewSamples( [this](auto f_newOperationCycleState) -> void
                  {
                     this->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
                  } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::onOperationCycleUpdate: GetNewSamples failed!";

      return;
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void CAraComRbDiagMonitorSkeleton::handleOperationCycleUpdate( ara::com::SamplePtr<const OperationCycleStateKeyType> f_newOperationCycleState ) const
{
   if( ( f_newOperationCycleState ) && ( nullptr != m_monitorSkeletonCallback_p ) )
   {
      if( *f_newOperationCycleState == OperationCycleStateKeyType::kStart )
      {
         m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart );
      }
      else
      {
         m_monitorSkeletonCallback_p->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
      }
   }
   else if( !f_newOperationCycleState )
   {
      Logger::getLogger().LogError() << "Error: CAraComRbDiagMonitorSkeleton::handleOperationCycleUpdate() f_newOperationCycleState is null!";
   }
   else
   {
      Logger::getLogger().LogError() << "Error: CAraComRbDiagMonitorSkeleton::handleOperationCycleUpdate() m_monitorSkeletonCallback_p is null!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }
}

ara::core::Future<int8_t> CAraComRbDiagMonitorSkeleton::getFaultDetectionCounter() const
{
   ara::core::Promise<int8_t> promise;

   if( nullptr != m_monitorSkeletonCallback_p )
   {
      promise.set_value( m_monitorSkeletonCallback_p->getFaultDetectionCounter() );
   }
   else
   {
      Logger::getLogger().LogError() << "Error: CAraComRbDiagMonitorSkeleton::getFaultDetectionCounter() m_monitorSkeletonCallback_p is null!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }

   return promise.get_future();
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
