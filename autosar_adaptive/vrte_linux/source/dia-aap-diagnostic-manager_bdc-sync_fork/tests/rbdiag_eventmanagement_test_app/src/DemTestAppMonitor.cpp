//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#include <vector>
#include <iomanip>
#include <DemTestAppMonitor.h>

namespace ara {

namespace diag {

namespace test {

bool DemTestAppMonitor::checkIdValidity( monitorAppIdtype id )
{
   if( m_MapMonitor.find( id ) != m_MapMonitor.end() )
   {
      return true;
   }
   else
   {
      return false;
   }
}

bool DemTestAppMonitor::reportEvent( monitorAppIdtype id, uint8_t key )
{
   std::vector<MonitorAction> supportedKeys { MonitorAction::kPassed, MonitorAction::kFailed, MonitorAction::kResetTestFailed, MonitorAction::kPrepassed, MonitorAction::kPrefailed };
   auto                       iter = std::find( supportedKeys.begin(), supportedKeys.end(), ( MonitorAction ) key );

   if( iter == supportedKeys.end() )
   {
      return false;
   }

   std::cout << "reportMonitorAction. status is " << static_cast<std::uint32_t>( key ) << std::endl;
   m_MapMonitor[id]->reportMonitorAction( key );

   return true;
}

uint8_t DemTestAppMonitor::getMonitorStatus( monitorAppIdtype id )
{
   return ( uint8_t ) m_MapMonitor[id]->getInitMonitorStatus();
}

} // namespace test

} // namespace diag

} // namespace ara
