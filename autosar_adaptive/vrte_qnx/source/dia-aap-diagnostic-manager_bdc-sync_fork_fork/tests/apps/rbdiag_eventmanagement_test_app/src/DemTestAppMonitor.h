//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_RBDIAG_EVENTMANAGEMENT_TEST_APP_SRC_DEMTESTAPPMONITOR_H_INCLUDED
#define TESTS_RBDIAG_EVENTMANAGEMENT_TEST_APP_SRC_DEMTESTAPPMONITOR_H_INCLUDED

#include <ara/diag/monitor.h>
#include <map>
#include <sstream>
#include <list>

namespace ara {

namespace diag {

namespace test {

class MonitorApp
{
private:
   int8_t                              m_FDC { 0 };
   ara::core::String                   m_InstanceSpecifier;
   std::shared_ptr<ara::diag::Monitor> m_Monitor_sp;
   ara::diag::InitMonitorReason        m_InitMonitorStatus { ara::diag::InitMonitorReason::kClear };

public:
   MonitorApp( std::string f_context )
      : m_InstanceSpecifier( f_context )
   {
      auto initMonitorCallback { std::bind( &MonitorApp::onChangeInitMonitorStatus, this, std::placeholders::_1 ) };
      auto getFaultDetectionCounterCallback { std::bind( &MonitorApp::onGetFaultDetectionCounter, this ) };

      m_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( f_context ), initMonitorCallback, getFaultDetectionCounterCallback );
   }

   MonitorApp( std::string f_context, Monitor::CounterBased f_counterBasedDebouncing )
      : m_InstanceSpecifier( f_context )
   {
      auto initMonitorCallback { std::bind( &MonitorApp::onChangeInitMonitorStatus, this, std::placeholders::_1 ) };

      m_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( f_context ), initMonitorCallback, f_counterBasedDebouncing );
   }

   virtual ~MonitorApp()
   {
   }

   void reportMonitorAction( uint8_t f_key )
   {
      m_Monitor_sp->ReportMonitorAction( (ara::diag::MonitorAction) f_key );
   }

   void onChangeInitMonitorStatus( ara::diag::InitMonitorReason f_reason )
   {
      std::ostringstream initMonitorStatusMsg;

      initMonitorStatusMsg << "\n InitMonitor for Monitor instanceSpecifier " << this->m_InstanceSpecifier.c_str() << " is called for reason " << static_cast<uint32_t>( f_reason ) << " !" << std::endl << "********";
      std::cout << initMonitorStatusMsg.str() << std::endl;
      m_InitMonitorStatus = f_reason;
   }

   void setFaultDetectionCounter( int8_t f_newFDC )
   {
      this->m_FDC = f_newFDC;
   }

   int8_t onGetFaultDetectionCounter() const
   {
      return this->m_FDC;
   }

   ara::diag::InitMonitorReason getInitMonitorStatus()
   {
      return this->m_InitMonitorStatus;
   }

   std::string getInstanceSpecifier() const
   {
      return this->m_InstanceSpecifier.c_str();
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

   static void deleteInstanceOfDemTestAppDemTestAppMonitor()
   {
      m_Instance = nullptr;
   }

   DemTestAppMonitor()
   {
   }

   bool checkIdValidity( std::string f_instanceSpecifier );
   bool reportEvent( std::string f_instanceSpecifier, uint8_t f_key );
   uint8_t getMonitorStatus( std::string f_instanceSpecifier );
   void setFaultDetectionCounter( std::string f_instanceSpecifier, int8_t f_newFDC );
   std::list<std::unique_ptr<MonitorApp>>::iterator getMonitorApp( std::string f_instanceSpecifier );

   std::list<std::unique_ptr<MonitorApp>> m_monitors;
};

} // namespace test

} // namespace diag

} // namespace ara

#endif // TESTS_RBDIAG_EVENTMANAGEMENT_TEST_APP_SRC_DEMTESTAPPMONITOR_H_INCLUDED
