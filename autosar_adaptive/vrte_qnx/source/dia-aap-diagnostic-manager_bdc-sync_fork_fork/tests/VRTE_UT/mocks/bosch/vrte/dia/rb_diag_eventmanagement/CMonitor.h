//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <functional>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

enum DebouncingAlgorithm
{
   INTERNAL_DEBOUNCING      = 0U,
   COUNTER_BASED_DEBOUNCING = 1U,
   TIMER_BASED_DEBOUNCING   = 2U
};

// Forward declaration
class CMonitor;

class CMonitorMockHelper
{
public:
   static CMonitorMockHelper& getInstance()
   {
      static CMonitorMockHelper instance {};

      return instance;
   }

   MOCK_METHOD( void, ctor, ( CMonitor&, std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )> ) );
};

class CMonitor
{
public:
   using CInitMonitorCallback = std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>;
   CMonitor( CInitMonitorCallback f_init_monitor )
      : m_initMonitor( f_init_monitor )
   {
      CMonitorMockHelper::getInstance().ctor( *this, f_init_monitor );
   }

   virtual ~CMonitor()
   {
   };

   MOCK_METHOD( ERbDiagErrc, freezeDebouncing, ( ) );
   MOCK_METHOD( ERbDiagErrc, reportFailed, ( ) );
   MOCK_METHOD( ERbDiagErrc, reportFdcThresholdReached, ( ) );
   MOCK_METHOD( ERbDiagErrc, reportPassed, ( ) );
   MOCK_METHOD( ERbDiagErrc, reportPreFailed, ( ) );
   MOCK_METHOD( ERbDiagErrc, reportPrePassed, ( ) );
   MOCK_METHOD( ERbDiagErrc, resetDebouncing, ( ) );
   MOCK_METHOD( ERbDiagErrc, resetTestFailed, ( ) );

   virtual ERbDiagErrc implReportFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportPassed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implResetTestFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual DebouncingAlgorithm getDebouncingAlgorithm()
   {
      return DebouncingAlgorithm::TIMER_BASED_DEBOUNCING;
   }

   virtual ERbDiagErrc implReportFdcThresholdReached()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implFreezeDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportPreFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportPrePassed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implResetDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   void initMonitorInternal( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
   {
      if( m_initMonitor )
      {
         m_initMonitor( f_reason );
      }
   }

   CInitMonitorCallback m_initMonitor;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
