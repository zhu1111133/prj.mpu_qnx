//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;
using ::testing::ByMove;
#include <dia_DemTestReport.h>
#include <dia_InterfaceManager.h>
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
#undef private
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h>
#include <ara/core/promise.h>
#include <ara/core/future.h>
#include <ara/core/result.h>

bool glb_SetInterfaceResultFail = false;

namespace dia {

namespace ukernel {

InterfaceManager* getInstanceOfInterfaceManager()
{
   return ukernel::InterfaceManager::getInstance();
}

InterfaceManager* InterfaceManager::imng = 0;

}
DemInterfaceMock* DemInterfaceMock::instance = 0;

}
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

namespace proxy {

class CRbDiagMonitorProxy;     // forward declaration to avoid header include

}

}

}

}

}

}

}
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagMonitorProxy  = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;
using ERbDiagMonitorAction = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction;
class CRbDiagMonitorWrapper_UT
   : public Test
{
public:
   virtual ~CRbDiagMonitorWrapper_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      ara::com::InstanceIdentifier    inst( ara::core::String( "id" ) );
      CRbDiagMonitorProxy::HandleType handle( inst );
      dia::dem::ITC                   itc = 0x001;

      monitorWrapper_p = new CRbDiagMonitorWrapper( handle, itc );
      ON_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) )
      .WillByDefault( [&]( auto f, auto )
                  {
                     f( std::make_unique<const ERbDiagMonitorAction>( action ) );return result;
                  } );
   }

   virtual void TearDown()
   {
      EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, Unsubscribe() ).Times( 1 );
      delete monitorWrapper_p;
   }

   CRbDiagMonitorWrapper*    monitorWrapper_p;
   ERbDiagMonitorAction      action;
   ara::core::Result<size_t> result { ara::core::Result<size_t>::FromValue() };
};

/// Description: CRbDiagMonitorWrapper_UT check constructor
/// Expected result: constructor success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_constructor )
{
   ASSERT_NE( monitorWrapper_p, nullptr );
}

/// Description: CRbDiagMonitorWrapper_UT check call to initMonitor
/// Expected result: initMonitor call success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_initMonitor )
{
   const auto f_reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;

   EXPECT_CALL( monitorWrapper_p->m_monitorProxy, initMonitor( _ ) ).Times( 1 );
   monitorWrapper_p->initMonitor( f_reason );
}

/// Description: CRbDiagMonitorWrapper_UT check call to handleControlDtcStatusChanged
/// Expected result: handleControlDtcStatusChanged call success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_handleControlDtcStatusChanged )
{
   const bool f_dtcControlEnabled { false };

   EXPECT_CALL( monitorWrapper_p->m_monitorProxy, handleControlDtcStatusChanged( f_dtcControlEnabled ) ).Times( 1 );
   monitorWrapper_p->handleControlDtcStatusChanged( f_dtcControlEnabled );
}

/// Description: CRbDiagMonitorWrapper_UT check call to onMonitorAction queryInterface fail
/// Expected result: Error printed
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_fail )
{
   glb_SetInterfaceResultFail = true;
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 0 );
   monitorWrapper_p->onMonitorAction();
}

/// Description: CRbDiagMonitorWrapper_UT check call to onMonitorAction success kFailed
/// Expected result: call to onMonitorAction success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kFailed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kFailed;
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::FAILED );

                  return DIA_SUCCESS;
               } );
   monitorWrapper_p->onMonitorAction();
}

/// Description: CRbDiagMonitorWrapper_UT check call to onMonitorAction success kPassed
/// Expected result: call to onMonitorAction success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kPassed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kPassed;
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::PASSED );

                  return DIA_SUCCESS;
               } );
   monitorWrapper_p->onMonitorAction();
}

/// Description: CRbDiagMonitorWrapper_UT check call to onMonitorAction success kResetTestFailed
/// Expected result: call to onMonitorAction success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kResetTestFailed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kResetTestFailed;
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::RESETTESTFAIL );

                  return DIA_SUCCESS;
               } );
   monitorWrapper_p->onMonitorAction();
}

/// Description: CRbDiagMonitorWrapper_UT check call to onMonitorAction success default case
/// Expected result: call to onMonitorAction success
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_default )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kFdcThreshodReached;
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::NONE );

                  return DIA_SUCCESS;
               } );
   monitorWrapper_p->onMonitorAction();
   DemInterfaceMock::deleteInstanceDemInterface();
}

/// Description: CRbDiagMonitorWrapper_UT check call to getFaultDetectionCounter success default case
/// Expected result: call getFaultDetectionCounter returns the correct fdc
TEST_F( CRbDiagMonitorWrapper_UT, test_getFaultDetectionCounter )
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::OutputgetMonitorFaultDetectionCounter                     output { 127 };
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::OutputgetMonitorFaultDetectionCounter> promise;

   promise.set_value( output );
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy, getMonitorFaultDetectionCounter ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result { monitorWrapper_p->getFaultDetectionCounter() };

   EXPECT_EQ( 127, result );
}

/// Description: CRbDiagMonitorWrapper_UT check call to getFaultDetectionCounter timeout
/// Expected result: call getFaultDetectionCounter returns 0
TEST_F( CRbDiagMonitorWrapper_UT, test_getFaultDetectionCounter_FutureWaitForTimeout )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::OutputgetMonitorFaultDetectionCounter> promise;

   EXPECT_CALL( monitorWrapper_p->m_monitorProxy, getMonitorFaultDetectionCounter ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto fdc { monitorWrapper_p->getFaultDetectionCounter() };

   EXPECT_EQ( 0, fdc );
}

/// Description: CRbDiagMonitorWrapper_UT check call to getFaultDetectionCounter with no future result value
/// Expected result: call getFaultDetectionCounter returns 0
TEST_F( CRbDiagMonitorWrapper_UT, test_getFaultDetectionCounter_ResultError )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::OutputgetMonitorFaultDetectionCounter> promise;

   promise.SetError( ara::core::future_errc::broken_promise );
   EXPECT_CALL( monitorWrapper_p->m_monitorProxy, getMonitorFaultDetectionCounter ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto fdc { monitorWrapper_p->getFaultDetectionCounter() };

   EXPECT_EQ( 0, fdc );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
