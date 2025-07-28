//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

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
#include <dia_DemTestReport.h>
#include <dia_InterfaceManager.h>
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
#undef private
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>

bool glb_SetInterfaceResultFail = false;

using namespace bosch::vrte::dia::rb_diag_common;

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
      ara::com::InstanceIdentifier    inst( StringHasher::hash( ara::core::String( "id" ) ) );
      CRbDiagMonitorProxy::HandleType handle( inst );
      dia::dem::ITC                   itc = 0x001;

      monitor_wrapper = new CRbDiagMonitorWrapper( handle, itc );
      ON_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) )
      .WillByDefault( [&]( auto f, auto )
                  {
                     f( std::make_unique<const ERbDiagMonitorAction>( action ) );return result;
                  } );
   }

   virtual void TearDown()
   {
      EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, Unsubscribe() ).Times( 1 );
      delete monitor_wrapper;
   }

   CRbDiagMonitorWrapper*    monitor_wrapper;
   ERbDiagMonitorAction      action;
   ara::core::Result<size_t> result = ara::core::Result<size_t>::FromValue();
};

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check constructor<dd></dd>
///<dt>Expected result</dt><dd>constructor success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_constructor )
{
   ASSERT_NE( monitor_wrapper, nullptr );
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to initMonitor<dd></dd>
///<dt>Expected result</dt><dd>initMonitor call success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_initMonitor )
{
   const auto f_reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;

   EXPECT_CALL( monitor_wrapper->m_monitorProxy, initMonitor( _ ) ).Times( 1 );
   monitor_wrapper->initMonitor( f_reason );
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to handleControlDtcStatusChanged<dd></dd>
///<dt>Expected result</dt><dd>handleControlDtcStatusChanged call success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_handleControlDtcStatusChanged )
{
   const bool f_dtcControlEnabled { false };

   EXPECT_CALL( monitor_wrapper->m_monitorProxy, handleControlDtcStatusChanged( f_dtcControlEnabled ) ).Times( 1 );
   monitor_wrapper->handleControlDtcStatusChanged( f_dtcControlEnabled );
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to onMonitorAction queryInterface fail<dd></dd>
///<dt>Expected result</dt><dd>Error printed</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_fail )
{
   glb_SetInterfaceResultFail = true;
   EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 0 );
   monitor_wrapper->onMonitorAction();
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to onMonitorAction success kFailed<dd></dd>
///<dt>Expected result</dt><dd>call to onMonitorAction success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kFailed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kFailed;
   EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::FAILED );

                  return DIA_SUCCESS;
               } );
   monitor_wrapper->onMonitorAction();
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to onMonitorAction success kPassed<dd></dd>
///<dt>Expected result</dt><dd>call to onMonitorAction success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kPassed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kPassed;
   EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::PASSED );

                  return DIA_SUCCESS;
               } );
   monitor_wrapper->onMonitorAction();
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to onMonitorAction success kResetTestFailed<dd></dd>
///<dt>Expected result</dt><dd>call to onMonitorAction success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_kResetTestFailed )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kResetTestFailed;
   EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::RESETTESTFAIL );

                  return DIA_SUCCESS;
               } );
   monitor_wrapper->onMonitorAction();
}

///<dt>Description</dt>CRbDiagMonitorWrapper_UT check call to onMonitorAction success default case<dd></dd>
///<dt>Expected result</dt><dd>call to onMonitorAction success</dd>
TEST_F( CRbDiagMonitorWrapper_UT, CRbDiagMonitorWrapper_UT_onMonitorAction_queryInterface_success_default )
{
   glb_SetInterfaceResultFail = false;
   action                     = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction::kFdcThreshodReached;
   EXPECT_CALL( monitor_wrapper->m_monitorProxy.m_monitorAction, GetNewSamplesMock( _, _ ) ).Times( 1 );
   EXPECT_CALL( *( DemInterfaceMock::getInstanceDemInterface() ), reportTestResult( _ ) )
   .WillOnce( [&]( auto report )
               {
                  EXPECT_EQ( report->getStatus(), dia::dem::TestReportStatus::NONE );

                  return DIA_SUCCESS;
               } );
   monitor_wrapper->onMonitorAction();
   DemInterfaceMock::deleteInstanceDemInterface();
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
