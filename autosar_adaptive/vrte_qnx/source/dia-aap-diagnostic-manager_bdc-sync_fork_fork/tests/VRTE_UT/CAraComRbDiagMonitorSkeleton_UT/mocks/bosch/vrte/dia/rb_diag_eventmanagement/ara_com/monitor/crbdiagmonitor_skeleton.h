//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CARACOMRBDIAGMONITORSKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_CRBDIAGMONITOR_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_CARACOMRBDIAGMONITORSKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_CRBDIAGMONITOR_SKELETON_H_INCLUDED

#include "ara/runtime.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_common.h"
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <vector>

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include "gmock/gmock.h"
#include "gtest/gtest.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

struct OutputgetMonitorFaultDetectionCounter
{
   int8_t f_fdc;
};

namespace skeleton {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */

namespace events {

using M_monitorAction = ara::com::SkeletonEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>;

} // namespace events

class CRbDiagMonitorSkeletonMock
   : public MockDelegatee<CRbDiagMonitorSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagMonitorSkeletonMock";
   }

   static CRbDiagMonitorSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagMonitorSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};
class CRbDiagMonitorSkeleton
{
public:
   ara::core::InstanceSpecifier instanceSpecifier;
   CRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier& f_instance, const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
      : instanceSpecifier( f_instance )
   {
      (void) mode;
   }

   ~CRbDiagMonitorSkeleton()
   {
   }

   ara::core::Result<void> OfferService()
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().OfferService();
   }

   void StopOfferService()
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().StopOfferService();
   }

   /*events*/
   events::M_monitorAction m_monitorAction;

   /*methods*/
   virtual void initMonitor( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason )    = 0;
   virtual void handleControlDtcStatusChanged( const bool input0 )                                                      = 0;
   virtual ara::core::Future<ara_com::monitor::OutputgetMonitorFaultDetectionCounter> getMonitorFaultDetectionCounter() = 0;

private:

   /**
    * Function that handles the members initialization after InstanceIdentifierContainer and MethodCallProcessingMode are set
    */
   void initialize_members();
};

} // namespace skeleton

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif // TESTS_VRTE_UT_CARACOMRBDIAGMONITORSKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_CRBDIAGMONITOR_SKELETON_H_INCLUDED
