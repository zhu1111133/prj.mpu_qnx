//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#ifndef DEMTESTAPPMONITOR_H_
#define DEMTESTAPPMONITOR_H_

#include <ara/diag/monitor.h>
#include <map>
#include <sstream>

namespace ara {

namespace diag {

namespace test {

typedef uint16_t monitorAppIdtype;

class MonitorApp
{
private:
   int8_t                              m_Fdc { 0 };
   ara::core::String                   m_InstanceSpecifier;
   std::shared_ptr<ara::diag::Monitor> m_Monitor;
   ara::diag::InitMonitorReason        m_InitMonitorStatus { ara::diag::InitMonitorReason::kClear };

public:
   MonitorApp( std::string context )
      : m_InstanceSpecifier( context )
   {
      auto func_pointer1 = std::bind( &MonitorApp::onChangeInitMonitorStatus, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &MonitorApp::onChangeFDC, this );

      m_Monitor = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( context ), func_pointer1, func_pointer2 );
   }

   virtual ~MonitorApp()
   {
   }

   void reportMonitorAction( uint8_t key )
   {
      m_Monitor->ReportMonitorAction( (ara::diag::MonitorAction) key );
   }

   void onChangeInitMonitorStatus( ara::diag::InitMonitorReason reason )
   {
      std::stringstream outStr;

      outStr << std::endl << "InitMonitor for Monitor instanceSpecifier " << this->m_InstanceSpecifier.c_str() << " is called for reason " << static_cast<uint32_t>( reason ) << " !" << std::endl << "********";
      std::cout << outStr.str();
      m_InitMonitorStatus = reason;
   }

   int8_t onChangeFDC()
   {
      return this->m_Fdc;
   }

   ara::diag::InitMonitorReason getInitMonitorStatus()
   {
      return this->m_InitMonitorStatus;
   }
};

class DemTestAppMonitor
{
private:
   static std::shared_ptr<DemTestAppMonitor> m_Instance;

public:
   static std::shared_ptr<DemTestAppMonitor> getInstance()
   {
      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<DemTestAppMonitor>();
      }

      return m_Instance;
   }

   static std::shared_ptr<DemTestAppMonitor> getInstanceOfDemTestAppMonitor()
   {
      return DemTestAppMonitor::getInstance();
   }

   static void deleteInstanceOfDemTestAppDemTestAppMonitor()
   {
      m_Instance = nullptr;
   }

   DemTestAppMonitor()
   {
   }

   bool checkIdValidity( monitorAppIdtype id );
   bool reportEvent( monitorAppIdtype id, uint8_t key );
   uint8_t getMonitorStatus( monitorAppIdtype id );

   std::map<monitorAppIdtype, std::unique_ptr<MonitorApp>> m_MapMonitor;
};

} // namespace test

} // namespace diag

} // namespace ara
#endif /* DEMTESTAPPMONITOR_H_ */
