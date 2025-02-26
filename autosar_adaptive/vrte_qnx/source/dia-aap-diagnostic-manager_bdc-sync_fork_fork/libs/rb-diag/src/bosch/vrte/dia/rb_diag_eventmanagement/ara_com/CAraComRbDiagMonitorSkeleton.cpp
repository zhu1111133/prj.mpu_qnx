//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h"

#include <ara/com/com_error_domain.h>
#include <ara/com/types.h>
#include <ara/core/abort.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/ara_com_utils.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/code_annotation.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;

CAraComRbDiagMonitorSkeleton::CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier&            f_instanceSpecifier,
                                                            const ara::core::String&                       f_process_identifier,
                                                            const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitorCfg_p )
   :   IRbDiagMonitorSkeleton(),
       event::skeleton::CRbDiagEventSkeleton( ara::core::InstanceSpecifier( ara::core::String( f_instanceSpecifier.ToString() ) + "__pCRbDiagEvent" ) ),
       monitor::skeleton::CRbDiagMonitorSkeleton( ara::core::InstanceSpecifier( ara::core::String( f_instanceSpecifier.ToString() ) + "__pCRbDiagMonitor" ) ),
       m_operationCycleProxy{ getOperationCycleProxyHandle( f_instanceSpecifier ) },
       m_monitorSkeletonCallback_p{ nullptr },
       m_isDTCControlEnabled{ true },
       m_enableConditionsState{ true },
       m_enableConditionsProxyManager_up{ std::make_unique<CEnableConditionsProxyManager>( f_monitorCfg_p, [this] (bool f_newEnableConditionsState)
                  {
                     this->handleEnableConditionsStateChanged( f_newEnableConditionsState );
                  } ),
                                         },
       m_safeMemoryResource{ ara::core::pmr::get_storage_requirement_of_promise<int8_t>() },
       m_polymorphicAllocator{ &m_safeMemoryResource }
{
   Logger::getLogger().LogDebug() << __func__ << ": process_instance_specifier is " << f_process_identifier + bosch::vrte::dia::rb_diag_common::ara_com::INSTANCE_IDENTIFIER_SEPARATOR + ara::core::String( f_instanceSpecifier.ToString() );
}

ara::core::Future<ara_com::monitor::OutputgetMonitorFaultDetectionCounter> CAraComRbDiagMonitorSkeleton::getMonitorFaultDetectionCounter()
{
   ara::core::Promise<ara_com::monitor::OutputgetMonitorFaultDetectionCounter> promise { std::allocator_arg, m_polymorphicAllocator };

   ara_com::monitor::OutputgetMonitorFaultDetectionCounter output { getFaultDetectionCounterValue() };

   promise.set_value( output );

   return promise.get_future();
}

void CAraComRbDiagMonitorSkeleton::registerForOperationCycleStateChanges()
{
   auto result { m_operationCycleProxy.m_state.SetReceiveHandler( [this]()
                     {
                        this->onOperationCycleUpdate();
                     } ) };

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, m_operationCycleProxy.m_state.SetReceiveHandler()!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ara::com SetReceiveHandler error" );
   }

   constexpr std::size_t OPERATION_CYCLE_SUBSCRIBE_BUFFER_SIZE { 3U };

   // @dynmalloc - Subscribe reserves the buffer in ara::com via dynamic memory allocation.
   result = m_operationCycleProxy.m_state.Subscribe( OPERATION_CYCLE_SUBSCRIBE_BUFFER_SIZE );

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << __func__ << ": Error, m_operationCycleProxy.m_state.Subscribe()!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ara::com Subscribe error" );
   }
}

CRbDiagOperationCycleProxy::HandleType CAraComRbDiagMonitorSkeleton::getOperationCycleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   return bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( ara::core::InstanceSpecifier( ara::core::String( f_instanceSpecifier.ToString() ) + "__rCRbDiagOperationCycle" ) );
}

void CAraComRbDiagMonitorSkeleton::offer( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback& f_callback )
{
   m_monitorSkeletonCallback_p = &f_callback;

   auto result { FaultDetectionCounter.RegisterGetHandler( [this]() -> ara::core::Future<int8_t>
                     {
                        return this->getEventFaultDetectionCounter();
                     } ) };

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: FaultDetectionCounter.RegisterGetHandler failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to register GetHandler for FaultDetectionCounter." );
   }

   ara::core::Result<void> fdc_update_result { FaultDetectionCounter.Update( getFaultDetectionCounterValue() ) };

   if( !fdc_update_result.HasValue() )
   {
      if( fdc_update_result.CheckError( ara::com::ComErrc::kServiceNotOffered ) )
      {
         Logger::getLogger().LogDebug() << "Field FaultDetectionCounter not offered.";
      }
      else
      {
         Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: FaultDetectionCounter.Update failed!";
      }
   }

   ara::core::Result<void> event_offer_result { event::skeleton::CRbDiagEventSkeleton::OfferService() };

   if( !event_offer_result.HasValue() )
   {
      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: event::skeleton::CRbDiagEventSkeleton::OfferService() failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to OfferService for CRbDiagEventSkeleton." );
   }

   ara::core::Result<void> monitor_offer_result { monitor::skeleton::CRbDiagMonitorSkeleton::OfferService() };

   if( !monitor_offer_result.HasValue() )
   {
      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::offer: monitor::skeleton::CRbDiagMonitorSkeleton::OfferService() failed!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to OfferService for CRbDiagMonitorSkeleton." );
   }

   // register for opcycle state change
   registerForOperationCycleStateChanges();
}

void CAraComRbDiagMonitorSkeleton::stopOffer()
{
   event::skeleton::CRbDiagEventSkeleton::StopOfferService();
   monitor::skeleton::CRbDiagMonitorSkeleton::StopOfferService();
}

COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-3", "PWI #55053" )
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

COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-3", "PWI #55053" )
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
   auto result { m_monitorAction.Send( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>( f_action ) ) };

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::reportMonitorAction failed!";

      return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kGenericError;
   }
   else
   {
      return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError;
   }
}

void CAraComRbDiagMonitorSkeleton::updateEventStatus( ERbDiagEventStatus f_newStatus )
{
   auto result { EventStatus.Update( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( f_newStatus ) ) };

   if( !result.HasValue() )
   {
      if( result.CheckError( ara::com::ComErrc::kServiceNotOffered ) )
      {
         Logger::getLogger().LogDebug() << "Field EventStatus not offered.";

         return;
      }

      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::updateEventStatus failed!";
   }
}

void CAraComRbDiagMonitorSkeleton::onOperationCycleUpdate()
{
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result { m_operationCycleProxy.m_state.GetNewSamples( [this](auto f_newOperationCycleState) -> void
                     {
                        this->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
                     } ) };

   if( !result.HasValue() )
   {
      Logger::getLogger().LogError() << "CAraComRbDiagMonitorSkeleton::onOperationCycleUpdate: GetNewSamples failed!";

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
         Logger::getLogger().LogError() << __func__ << "Stopped operation cycle is not supported any more!";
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

int8_t CAraComRbDiagMonitorSkeleton::getFaultDetectionCounterValue() const
{
   if( nullptr == m_monitorSkeletonCallback_p )
   {
      Logger::getLogger().LogFatal() << "Error: m_monitorSkeletonCallback_p is null!";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! m_monitorSkeletonCallback_p is nullptr" );
   }

   return m_monitorSkeletonCallback_p->getFaultDetectionCounter();
}

ara::core::Future<int8_t> CAraComRbDiagMonitorSkeleton::getEventFaultDetectionCounter() const
{
   ara::core::Promise<int8_t> promise { std::allocator_arg, m_polymorphicAllocator };

   promise.set_value( getFaultDetectionCounterValue() );

   return promise.get_future();
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
