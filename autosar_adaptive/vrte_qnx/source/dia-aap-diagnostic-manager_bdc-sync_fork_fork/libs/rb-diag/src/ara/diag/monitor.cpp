//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/diag/monitor.h>

#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorCounterBasedDebouncing.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <array>
#include <bosch/vrte/dia/code_annotation.h>  // for CTC annotation

namespace ara {

namespace diag {

static const char* Message_MonitorAction( MonitorAction action );

using EInitMonitorReason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason;

Monitor::Monitor( const ara::core::InstanceSpecifier& specifier, std::function<void (InitMonitorReason)> initMonitor,
                  std::function<int8_t ( void )> getFaultDetectionCounter )
   : m_monitorCfg_sp{ getMonitorPtrFromFlatbuffer( specifier ) }
{
   if( nullptr == getFaultDetectionCounter )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! getFaultDetectionCounter cannot be nullptr" );
   }

   if( ( nullptr != m_monitorCfg_sp ) && ( nullptr != m_monitorCfg_sp->counterBasedDebouncing() ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! Mismatching Debounce Algorithm in DEXT CounterBasedDebouncing and runtime InternalDebouncing" );
   }

   auto skeleton_up { getMonitorSkeleton( specifier, m_monitorCfg_sp.get() ) };

   impl = std::make_shared<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing>(
      std::move( skeleton_up ),
      [initMonitor, this]( EInitMonitorReason f_reason )
         {
            if( EInitMonitorReason::kRestart == f_reason )
            {
               m_initMonitorCallbackFlag = true;
            }

            if( nullptr == initMonitor )
            {
               bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << "initMonitor function pointer is nullptr";

               return;
            }

            initMonitor( static_cast<InitMonitorReason>( f_reason ) );
         },
      std::move( getFaultDetectionCounter ) );
}

Monitor::Monitor( const ara::core::InstanceSpecifier& specifier, std::function<void (InitMonitorReason)> initMonitor, CounterBased debouncing )
   : m_monitorCfg_sp{ getMonitorPtrFromFlatbuffer( specifier ) }
{
   auto cntrBasedDebouncingFromConfig_p { getCounterBasedDebouncingConfig( m_monitorCfg_sp.get() ) };

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing counterBasedDebouncing;

   if( nullptr == cntrBasedDebouncingFromConfig_p )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": No CounterBasedDebouncing configuration is present in DEXT, using default values.";

      counterBasedDebouncing = fillCntrBasedDebouncingParams( debouncing );
   }
   else
   {
      counterBasedDebouncing = fillCntrBasedDebouncingParams( *cntrBasedDebouncingFromConfig_p );
   }

   auto skeleton_up { getMonitorSkeleton( specifier, m_monitorCfg_sp.get() ) };

   impl = std::make_shared<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>(
      std::move( skeleton_up ),
      [initMonitor, this]( EInitMonitorReason f_reason )
         {
            if( EInitMonitorReason::kRestart == f_reason )
            {
               m_initMonitorCallbackFlag = true;
            }

            if( nullptr == initMonitor )
            {
               bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << "initMonitor function pointer is nullptr";

               return;
            }

            initMonitor( static_cast<InitMonitorReason>( f_reason ) );
         },
      counterBasedDebouncing );
}

const LIBARADIAGFlatBuffer::CounterBasedDebouncing* Monitor::getCounterBasedDebouncingConfig( const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitor_p ) const noexcept
{
   if( nullptr == f_monitor_p )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Monitor is nullptr";

      return nullptr;
   }

   auto counterBasedDebouncingVec_p { f_monitor_p->counterBasedDebouncing() };

   if( nullptr == counterBasedDebouncingVec_p )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": Counter Based Debouncing not configured";

      return nullptr;
   }

   auto counterBasedDebouncing_p { counterBasedDebouncingVec_p->Get( 0U ) };

   if( nullptr == counterBasedDebouncing_p )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": Counter Based Debouncing not configured correctly";

      return nullptr;
   }

   return counterBasedDebouncing_p;
}

bool Monitor::areCntrBasedDebouncingParamsOK( const CounterBased& f_counterBasedDebouncing ) const noexcept
{
   if( ( 0 > f_counterBasedDebouncing.failedThreshold ) || ( 0 < f_counterBasedDebouncing.passedThreshold ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Invalid threshold";

      return false;
   }

   if( ( 0U == f_counterBasedDebouncing.failedStepsize ) || ( 0U == f_counterBasedDebouncing.passedStepsize ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Invalid stepSize";

      return false;
   }

   if( f_counterBasedDebouncing.useJumpToPassed )
   {
      if( ( f_counterBasedDebouncing.passedThreshold > f_counterBasedDebouncing.passedJumpValue ) ||
          ( f_counterBasedDebouncing.failedThreshold < f_counterBasedDebouncing.passedJumpValue ) )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": passedJumpValue is beyond the thresholds interval";

         return false;
      }
   }

   if( f_counterBasedDebouncing.useJumpToFailed )
   {
      if( ( f_counterBasedDebouncing.passedThreshold > f_counterBasedDebouncing.failedJumpValue ) ||
          ( f_counterBasedDebouncing.failedThreshold < f_counterBasedDebouncing.failedJumpValue ) )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": failedJumpValue is beyond the thresholds interval";

         return false;
      }
   }

   return true;
}

bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing Monitor::fillCntrBasedDebouncingParams( const CounterBased& f_counterBasedDebouncing ) const noexcept
{
   if( false == areCntrBasedDebouncingParamsOK( f_counterBasedDebouncing ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! Invalid CounterBasedDebouncing parameters received in monitor constructor!" );
   }

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing counterBasedDebouncing {
      counterBasedDebouncing.failedThreshold = f_counterBasedDebouncing.failedThreshold,
      counterBasedDebouncing.passedThreshold = f_counterBasedDebouncing.passedThreshold,
      counterBasedDebouncing.failedStepsize  = f_counterBasedDebouncing.failedStepsize,
      counterBasedDebouncing.passedStepsize  = f_counterBasedDebouncing.passedStepsize,
      counterBasedDebouncing.failedJumpValue = f_counterBasedDebouncing.failedJumpValue,
      counterBasedDebouncing.passedJumpValue = f_counterBasedDebouncing.passedJumpValue,
      counterBasedDebouncing.useJumpToFailed = f_counterBasedDebouncing.useJumpToFailed,
      counterBasedDebouncing.useJumpToPassed = f_counterBasedDebouncing.useJumpToPassed
   };

   return counterBasedDebouncing;
}

bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing Monitor::fillCntrBasedDebouncingParams( const LIBARADIAGFlatBuffer::CounterBasedDebouncing& f_counterBasedDebouncing ) const noexcept
{
   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing counterBasedDebouncing {
      counterBasedDebouncing.failedThreshold = f_counterBasedDebouncing.failedThreshold(),
      counterBasedDebouncing.passedThreshold = f_counterBasedDebouncing.passedThreshold(),
      counterBasedDebouncing.failedStepsize  = f_counterBasedDebouncing.failedStepsize(),
      counterBasedDebouncing.passedStepsize  = f_counterBasedDebouncing.passedStepsize(),
      counterBasedDebouncing.failedJumpValue = f_counterBasedDebouncing.failedJumpValue(),
      counterBasedDebouncing.passedJumpValue = f_counterBasedDebouncing.passedJumpValue(),
      counterBasedDebouncing.useJumpToFailed = f_counterBasedDebouncing.useJumpToFailed(),
      counterBasedDebouncing.useJumpToPassed = f_counterBasedDebouncing.useJumpToPassed()
   };

   return counterBasedDebouncing;
}

std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor> Monitor::getMonitorPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier ) const noexcept
{
   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg const> flatBuffer_sp { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

   if( ( nullptr == flatBuffer_sp ) || ( nullptr == flatBuffer_sp->monitors() ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! Configuration error, no monitors" );
   }

   for( const auto& monitor : *flatBuffer_sp->monitors() )
   {
      if( ( nullptr != monitor->monitorInstanceSpecifier() ) && ( ara::core::StringView( monitor->monitorInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         return std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor>( flatBuffer_sp, monitor );
      }
   }

   WRITE_COVERAGE_DATA()
   ara::core::Abort( "Abort! No monitor matching given instance specifier" );
}

std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton> Monitor::getMonitorSkeleton( const ara::core::InstanceSpecifier& f_specifier, const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitor_p ) const
{
   bosch::vrte::exm::ExecutionClientExt exm {};
   ara::core::String                    process_identifier { exm.GetProcessIdentifier() };

   // Check if the returned string is empty.
   if( process_identifier.empty() )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! Could not get process identifier for Monitor" );
   }

   if( nullptr == f_monitor_p )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Monitor is nullptr";

      return nullptr;
   }

   return std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( f_specifier, std::move( process_identifier ), f_monitor_p );
}

void Monitor::ReportMonitorAction( MonitorAction action ) const
{
   if( !impl )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Error: impl is nullptr ";

      return;
   }

   if( !m_initMonitorCallbackFlag )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << " Debug : ReportMonitorAction() called without DM previously notified initMonitor(kRestart) !";
   }

   auto retval { bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument };

   switch( action )
   {
      case MonitorAction::kPassed:
         retval = impl->reportPassed();
         break;

      case MonitorAction::kFailed:
         retval = impl->reportFailed();
         break;

      case MonitorAction::kFdcThresholdReached:
         retval = impl->reportFdcThresholdReached();
         break;

      case MonitorAction::kResetTestFailed:
         retval = impl->resetTestFailed();
         break;

      case MonitorAction::kPrepassed:

         if( bosch::vrte::dia::rb_diag_eventmanagement::DebouncingAlgorithm::INTERNAL_DEBOUNCING != impl->getDebouncingAlgorithm() )
         {
            retval = impl->reportPrePassed();
         }
         else
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << ": ReportMonitorAction() called with kPrepassed, but the debouncing is internal";
         }

         break;

      case MonitorAction::kPrefailed:

         if( bosch::vrte::dia::rb_diag_eventmanagement::DebouncingAlgorithm::INTERNAL_DEBOUNCING != impl->getDebouncingAlgorithm() )
         {
            retval = impl->reportPreFailed();
         }
         else
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << ": ReportMonitorAction() called with kPrefailed, but the debouncing is internal";
         }

         break;

      default:
         break;
   }

   if( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError != retval )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << " ERROR: action " << Message_MonitorAction( action ) << " failed with " << bosch::vrte::dia::rb_diag_eventmanagement::Message_ERbDiagErrc( retval ) << "!";
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << " Debug : action " << Message_MonitorAction( action ) << " retval : " << bosch::vrte::dia::rb_diag_eventmanagement::Message_ERbDiagErrc( retval ) << "!";
   }
}

ara::core::Result<void> Monitor::Offer()
{
   return ara::core::Result<void>::FromValue();
}

void Monitor::StopOffer()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;
}

static const char* Message_MonitorAction( MonitorAction action )
{
   constexpr static const std::array<const char*, 8> monitorActionMessages {
      { "kPassed",
        "kFailed",
        "kPrepassed",
        "kPrefailed",
        "kFdcThresholdReached",
        "kResetTestFailed",
        "kFreezeDebouncing",
        "kResetDebouncing" }
   };
   std::size_t messageIndex { static_cast<std::size_t>( action ) };

   if( messageIndex >= monitorActionMessages.size() )
   {
      static constexpr char errMsg[] { "Invalid Argument" };

      return errMsg;
   }

   return monitorActionMessages[messageIndex];
}

} // namespace diag

} // namespace ara
