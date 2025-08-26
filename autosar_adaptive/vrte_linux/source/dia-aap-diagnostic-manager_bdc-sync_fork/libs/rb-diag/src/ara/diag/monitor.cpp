//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/diag/monitor.h>

#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <array>
#include <bosch/vrte/dia/code_annotation.h>  // for CTC annotation

namespace ara {

namespace diag {

static const char* Message_MonitorAction( MonitorAction action );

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

// RULECHECKER_comment(2, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172 of VRTE Infrastructure Project", false);
Monitor::Monitor( const ara::core::InstanceSpecifier& specifier, std::function<void (InitMonitorReason)> initMonitor,
                  std::function<int8_t ( void )> getFaultDetectionCounter )
{
   if( nullptr == getFaultDetectionCounter )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! getFaultDetectionCounter cannot be nullptr" );
   }

   bosch::vrte::exm::ExecutionClientExt exm;
   ara::core::String                    process_identifier( exm.GetProcessIdentifier() );

   // Check if the returned string is empty.
   if( process_identifier.empty() )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! Could not get process identifier for Monitor" );
   }
   auto skeleton = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( specifier, std::move( process_identifier ), bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() );

   impl = std::make_shared<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing>( std::move( skeleton ),
                                                                                                   [initMonitor]( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
         {
            if( nullptr == initMonitor )
            {
               bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << "initMonitor function pointer is nullptr";

               return;
            }
            // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303 of VRTE Infrastructure Project", false);
            initMonitor( static_cast<InitMonitorReason>( f_reason ) );
         },
                                                                                                   std::move( getFaultDetectionCounter ) );
}

void Monitor::ReportMonitorAction( MonitorAction action ) const
{
   auto retval = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument;

   if( !impl )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << __func__ << " Error: impl is nullptr ";

      return;
   }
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

      default:
         retval = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kInvalidArgument;
         break;
   }

   if( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError != retval )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << " ERROR: action " << Message_MonitorAction( action ) << " failed with " << bosch::vrte::dia::rb_diag_eventmanagement::Message_ERbDiagErrc( retval ) << "!";
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug()
         << " Debug : action " << Message_MonitorAction( action ) << " retval : " << bosch::vrte::dia::rb_diag_eventmanagement::Message_ERbDiagErrc( retval ) << "!";
   }
}

ara::core::Result<void> Monitor::Offer()
{
   return ara::core::Result<void>::FromValue();
}

void Monitor::StopOffer()
{
}

static const char* Message_MonitorAction( MonitorAction action )
{
   std::size_t messageIndex { static_cast<std::size_t>( action ) };

   if( messageIndex >= monitorActionMessages.size() )
   {
      return "Invalid Argument";
   }

   return monitorActionMessages[messageIndex];
}

} // namespace diag

} // namespace ara
