//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <vector>
#include <iomanip>
#include <DemTestAppMonitor.h>

namespace ara {

namespace diag {

namespace test {

bool DemTestAppMonitor::checkIdValidity( std::string f_instanceSpecifier )
{
   std::list<std::unique_ptr<MonitorApp>>::iterator notFoundMonitorApp {};
   auto                                             monitorApp { getMonitorApp( f_instanceSpecifier ) };

   if( monitorApp != notFoundMonitorApp )
   {
      return true;
   }

   return false;
}

bool DemTestAppMonitor::reportEvent( std::string f_instanceSpecifier, uint8_t f_key )
{
   std::vector<MonitorAction> supportedKeys { MonitorAction::kPassed, MonitorAction::kFailed, MonitorAction::kResetTestFailed, MonitorAction::kPrepassed, MonitorAction::kPrefailed };
   auto                       iter { std::find( supportedKeys.begin(), supportedKeys.end(), ( MonitorAction ) f_key ) };

   if( iter == supportedKeys.end() )
   {
      return false;
   }

   std::cout << "    reportMonitorAction. status is " << static_cast<std::uint32_t>( f_key ) << std::endl;

   auto monitorApp { getMonitorApp( f_instanceSpecifier ) };

   ( *monitorApp )->reportMonitorAction( f_key );

   return true;
}

uint8_t DemTestAppMonitor::getMonitorStatus( std::string f_instanceSpecifier )
{
   auto monitorApp { getMonitorApp( f_instanceSpecifier ) };

   return ( uint8_t ) ( *monitorApp )->getInitMonitorStatus();
}

void DemTestAppMonitor::setFaultDetectionCounter( std::string f_instanceSpecifier, int8_t f_newFDC )
{
   auto monitorApp { getMonitorApp( f_instanceSpecifier ) };

   ( *monitorApp )->setFaultDetectionCounter( f_newFDC );
}

std::list<std::unique_ptr<MonitorApp>>::iterator DemTestAppMonitor::getMonitorApp( std::string f_instanceSpecifier )
{
   std::list<std::unique_ptr<MonitorApp>>::iterator it;

   for(it = m_monitors.begin(); it != m_monitors.end(); ++it)
   {
      if( ( *it )->getInstanceSpecifier() == f_instanceSpecifier )
      {
         return it;
      }
   }

   return std::list<std::unique_ptr<MonitorApp>>::iterator {};
}

} // namespace test

} // namespace diag

} // namespace ara
