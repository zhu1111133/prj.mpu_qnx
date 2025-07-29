//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <ara/com/SkeletonEvent.hpp>
#include <ara/com/types.h>
#include <ara/core/abort.h>
#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <ara/com/com_error_domain.h>

#define private   public
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h"
#undef private
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace bosch::vrte::dia::rb_diag_common;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;
using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

std::shared_ptr<CRbDiagOperationCycleProxy> CRbDiagOperationCycleProxy::m_proxyInstance = nullptr;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CAraComRbDiagMonitorSkeleton_UT
///    :id: CAraComRbDiagMonitorSkeleton_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CAraComRbDiagMonitorSkeleton::CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier& f_specifier, const ara::core::String& f_process_identifier, const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitorCfg )
///         * Input: f_specifier[InstanceSpecifier&]
///            * Any: constructorCall_success
///         * Input: f_process_identifier[String&]
///            * Any: constructorCall_success
///         * Input: f_monitorCfg[const LIBARADIAGFlatBuffer::DiagnosticMonitor*]
///            * Any: constructorCall_success
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComRbDiagMonitorSkeleton::~CAraComRbDiagMonitorSkeleton()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * CAraComRbDiagMonitorSkeleton::offer( IRbDiagMonitorSkeletonCallback& f_callback )
///         * Input: f_callback[IRbDiagMonitorSkeletonCallback&]
///            * Any: testOffer
///         * Input: FaultDetectionCounter.RegisterGetHandler.HasValue()[bool]
///            * false: test_Offer_FailedRegisterGetHandler
///            * true: testOffer
///         * Input: FaultDetectionCounter.Update( m_monitorSkeletonCallback_p->getFaultDetectionCounter().HasValue()[bool]
///            * false: test_offer_FailedUpdate
///               * Input: FaultDetectionCounter.Update(m_monitorSkeletonCallback_p->getFaultDetectionCounter()).CheckError(kServiceNotOffered)[bool]
///                  * false: test_offer_FailedUpdate
///                  * true: test_offer_FailedUpdate_kServiceNotOffered
///            * true: testOffer
///         * Input: CRbDiagEventSkeleton::OfferService().HasValue()[bool]
///            * false: test_offer_FailedEventService
///            * true: testOffer
///         * Input: CRbDiagMonitorSkeleton::OfferService().HasValue()[bool]
///            * false: test_offer_failedMonitorService
///            * true: testOffer
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComRbDiagMonitorSkeleton::stopOffer()
///
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///      * ERbDiagErrc CAraComRbDiagMonitorSkeleton::reportMonitorAction( ERbDiagMonitorAction f_action )
///         * Input: f_action[ERbDiagMonitorAction]
///            * [0..5]
///               * 0: testReportMonitorAction_kClearPrestore
///               * 5: testReportMonitorAction_kResetTestFailed
///         * Input: m_monitorAction.Send().HasValue()[bool]
///            * false: ReportMonitorAction_SendFailed
///            * true: ReportMonitorAction_Success
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not manipulate numeric input values, therefore boundary testing was not applied.
///
///      * CAraComRbDiagMonitorSkeleton::updateEventStatus( ERbDiagEventStatus f_newStatus)
///         * Input: f_newStatus[ERbDiagEventStatus]
///            * [1..2, 64]
///               *  1: testupdateEventStatus
///         * Input: EventStatus.Update().HasValue()[bool]
///            * false: UpdateEventStatus_Error
///               * Input: EventStatus.Update().CheckError(kServiceNotOffered)[bool]
///                  * false: UpdateEventStatus_Error
///                  * true: UpdateEventStatus_Error_kServiceNotOffered
///            * true: testupdateEventStatus
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not manipulate numeric input values, therefore boundary testing was not applied.
///
///      * CAraComRbDiagMonitorSkeleton::handleOperationCycleUpdate(ara::com::SamplePtr<const OperationCycleStateKeyType> f_newOperationCycleState)
///         * Input: f_newOperationCycleState[SamplePtr<const OperationCycleStateKeyType>]
///            * nullptr: testhandleOperationCycleUpdate_nullptr
///            * [0..1]
///               * 0: testhandleOperationCycleUpdate_keyType_kStart
///               * 1: testhandleOperationCycleUpdate_keyType_kEnd
///            * [2..UINT8_MAX]
///               * 2: testhandleOperationCycleUpdate_keyType_unsupportedValue
///         * Input: m_monitorSkeletonCallback_p[IRbDiagMonitorSkeletonCallback*]
///            * nullptr: testhandleOperationCycleUpdate_initMonitor_nullptr
///            * validPtr: testhandleOperationCycleUpdate_keyType_kStart
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CAraComRbDiagMonitorSkeleton::initMonitor( EInitMonitorReason f_reason )
///         * Input: f_reason[EInitMonitorReason]
///            * [0-3]
///              * 2: initMonitor_Success
///         * Input: m_monitorSkeletonCallback_p[IRbDiagMonitorSkeletonCallback*]
///            * nullptr: initMonitor_nullPtr
///            * validPtr: initMonitor_Success
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing was not applied.
///
///      * CAraComRbDiagMonitorSkeleton::handleEnableConditionsStateChanged( bool const f_newState )
///         * Input: f_newState[bool]
///            * 0: testhandleEnableConditionsStateChanged_enableConditionsNotFulfilled
///            * !=0: testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlEnabled
///         * Input: m_isDTCControlEnabled[bool]
///            * 0: testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlDisabled
///            * !=0: testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlEnabled
///         * Input: m_monitorSkeletonCallback_p[IRbDiagMonitorSkeletonCallback*]
///            * nullptr: testhandleEnableConditionsStateChanged_monitorSkeletonCallback_nullptr
///            * validPtr: testhandleEnableConditionsStateChanged_enableConditionsNotFulfilled
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComRbDiagMonitorSkeleton::handleControlDtcStatusChanged( bool const f_dtcControlEnabled )
///         * Input: f_dtcControlEnabled[bool]
///            * 0: testhandleControlDtcStatusChanged_dtcControlDisabled
///            * !=0: testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsFulfilled
///         * Input: m_enableConditionsState[bool]
///            * 0: testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsNotFulfilled
///            * !=0: testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsFulfilled
///         * Input: m_monitorSkeletonCallback_p[IRbDiagMonitorSkeletonCallback*]
///            * nullptr: testhandleControlDtcStatusChanged_monitorSkeletonCallback_nullptr
///            * validPtr: testhandleControlDtcStatusChanged_dtcControlDisabled
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComRbDiagMonitorSkeleton::registerForOperationCycleStateChanges
///         * Input: m_operationCycleProxy.m_state.SetReceiveHandler().HasValue()[bool]
///            * false: test_registerForOperationCycleStateChanges_SetReceiveHandler_error
///            * true: test_registerForOperationCycleStateChanges_Subscribe_error
///         * Input: m_operationCycleProxy.m_state.Subscribe().HasValue()[bool]
///            * false: test_registerForOperationCycleStateChanges_Subscribe_error
///            * true: testOffer
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComRbDiagMonitorSkeleton::onOperationCycleUpdate()
///         * Input: m_operationCycleProxy.m_state.GetNewSamples().HasValue()[bool]
///            * false: testonOperationCycleUpdate_Error
///            * true: testonOperationCycleUpdate_success
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * Future<int8_t> CAraComRbDiagMonitorSkeleton::getEventFaultDetectionCounter()
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Future<int8_t> CAraComRbDiagMonitorSkeleton::getMonitorFaultDetectionCounter()
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * int8_t CAraComRbDiagMonitorSkeleton::getFaultDetectionCounterValue()
///         * Input: m_monitorSkeletonCallback_p[IRbDiagMonitorSkeletonCallback*]
///            * nullptr: test_getFaultDetectionCounterValue_m_monitorSkeletonCallback_p_nullptr
///            * validPtr: test_getFaultDetectionCounterValue
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///@endverbatim

class IInitMonitorMock
   : public bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback
{
public:
   IInitMonitorMock() = default;

   MOCK_METHOD1( initMonitor, void (EInitMonitorReason f_reason) );
   MOCK_METHOD0( getFaultDetectionCounter, std::int8_t() );
};

class CAraComRbDiagMonitorSkeleton_UT
   : public ::testing::Test
{
public:
   ~CAraComRbDiagMonitorSkeleton_UT() override = default;

   auto getOperationCycleServiceHandle()
   {
      return CRbDiagOperationCycleProxy::HandleType( ara::com::InstanceIdentifier( "1" ) );
   }

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();

      LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "monitorInstanceSpecifier" );

      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

      EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( getOperationCycleServiceHandle() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      auto monitor_sp = std::make_shared<const LIBARADIAGFlatBuffer::DiagnosticMonitor>();

      m_MonitorSkeletonInst_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( monitorInstanceSpecifier.str() ), "process_identifier", monitor_sp.get() );
   }

   virtual void TearDown()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock.reset();
      CRbDiagOperationCycleProxy::m_proxyInstance = nullptr;
      m_MonitorSkeletonInst_up                    = nullptr;
   }

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton> m_MonitorSkeletonInst_up = nullptr;
   std::function<void()>                                                                             m_operationCycleUpdateCallback;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                                m_proxyFactoryMock;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeletonMock     m_mockEventSkeleton;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeletonMock m_mockMonitorSkeleton;
};

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitorMock> LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = nullptr;

/// Test that a CAraComRbDiagMonitorSkeleton instance is created with proper instance specifier.
/// Verify that constructor call is invoked properly and proxy instance is created
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, constructorCall_success )
{
}

/// Test that offer method can be invoked using the CAraComRbDiagMonitorSkeleton instance and both monitor and event services are offered.
/// Verify that call is delegated to CRbDiagMonitorSkeleton and CRbDiagEventSkeleton and OfferService() is called
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testOffer )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );
}

/// Abort, error from SetReceiveHandler in registerForOperationCycleStateChanges
/// Verify abort.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_registerForOperationCycleStateChanges_SetReceiveHandler_error )
{
   IInitMonitorMock initMonitorInst;

   EXPECT_DEATH(
   {
      // EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
      EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );

      m_MonitorSkeletonInst_up->offer( initMonitorInst );
   },
      "ara::com SetReceiveHandler error" );
}

/// Abort, error from Subscribe in registerForOperationCycleStateChanges
/// Verify abort.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_registerForOperationCycleStateChanges_Subscribe_error )
{
   EXPECT_DEATH(
   {
      IInitMonitorMock initMonitorInst;
      // EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
      EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

      auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).WillOnce( Return( result ) );

      m_MonitorSkeletonInst_up->offer( initMonitorInst );
   },
      "ara::com Subscribe error" );
}

/// Test GetHandler for FaultDetectionCounter in failure case.
/// Verify that execution is aborted.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_Offer_FailedRegisterGetHandler )
{
   IInitMonitorMock initMonitorInst;
   auto             result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_DEATH(
   {
      EXPECT_CALL( initMonitorInst, getFaultDetectionCounter() ).WillOnce( testing::Return( 0 ) );
      EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( result ) );
      m_MonitorSkeletonInst_up->offer( initMonitorInst );
   },
      "Failed to register GetHandler for FaultDetectionCounter." );
}

/// Test Update of FaultDetectionCounter in failure case.
/// Verify failure when service not offered when Update is called.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_FailedUpdate_kServiceNotOffered )
{
   IInitMonitorMock initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter() ).WillOnce( testing::Return( 0 ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>::FromError( ara::com::ComErrc::kServiceNotOffered ) ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   m_MonitorSkeletonInst_up->offer( initMonitorInst );
}

/// Test Update of FaultDetectionCounter in failure case.
/// Verify failure is observed.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_FailedUpdate )
{
   IInitMonitorMock initMonitorInst;
   auto             result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter() ).WillOnce( testing::Return( 0 ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( result ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   m_MonitorSkeletonInst_up->offer( initMonitorInst );
}

/// Test for OfferService of event skeleton failure.
/// Verify that execution is aborted.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_FailedEventService )
{
   IInitMonitorMock initMonitorInst;

   EXPECT_DEATH(
   {
      // EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
      m_MonitorSkeletonInst_up->offer( initMonitorInst );
   },
      "Failed to OfferService for CRbDiagEventSkeleton." );
}

/// Test for OfferService of monitor skeleton failure.
/// Verify that execution is aborted.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_failedMonitorService )
{
   IInitMonitorMock initMonitorInst;

   EXPECT_DEATH(
   {
      // EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      // EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
      EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
      m_MonitorSkeletonInst_up->offer( initMonitorInst );
   },
      "Failed to OfferService for CRbDiagMonitorSkeleton." );
}

/// Test that stop offer can be invoked using CAraComRbDiagMonitorSkeleton instance and both monitor and event service offers will be stopped.
/// Verify that call is delegated to CRbDiagMonitorSkeleton and CRbDiagEventSkeleton and StopOfferService() is called
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testMonitorSkeletonStopOffer )
{
   EXPECT_CALL( m_mockEventSkeleton, StopOfferService() ).Times( 1 );
   EXPECT_CALL( m_mockMonitorSkeleton, StopOfferService() ).Times( 1 );

   m_MonitorSkeletonInst_up->stopOffer();
}

/// Test that initMonitor can be invoked using CAraComRbDiagMonitorSkeleton instance and test the functionality when m_monitorSkeletonCallback_p is nullptr.
/// Verify that ara::core::Abort() is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, initMonitor_nullPtr )
{
   ASSERT_EQ( nullptr, m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );

   EXPECT_DEATH( m_MonitorSkeletonInst_up->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ), _ );
}

/// Test that initMonitor can be invoked using CAraComRbDiagMonitorSkeleton instance and test the functionality when m_monitorSkeletonCallback_p points to valid callback.
/// Verify that call is delegated to IInitiMonitor and initMonitor shall be invoked with expected EInitMonitorReason.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, initMonitor_Success )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );


   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );
   m_MonitorSkeletonInst_up->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled );
}

/// Test that reportMonitorAction can be invoked using CAraComRbDiagMonitorSkeleton instance and Send is performed.
/// Verify that ara::com::SkeletonEvent::Send() is invoked with respective action and kNoError is returned.
/// Test ERbDiagMonitorAction lower boundary 0x00 kClearPrestore
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testReportMonitorAction_kClearPrestore )
{
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc errRetVal;

   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).m_monitorAction, Send( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kClearPrestore ) ) ).Times( 1 );

   errRetVal = m_MonitorSkeletonInst_up->reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kClearPrestore );
   EXPECT_EQ( errRetVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// Test that reportMonitorAction can be invoked using CAraComRbDiagMonitorSkeleton instance and Send is performed.
/// Verify that ara::com::SkeletonEvent::Send() is invoked with respective action and kNoError is returned.
/// Test ERbDiagMonitorAction upper boundary 0x05 kResetTestFailed
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testReportMonitorAction_kResetTestFailed )
{
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc errRetVal;

   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).m_monitorAction, Send( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kResetTestFailed ) ) ).Times( 1 );

   errRetVal = m_MonitorSkeletonInst_up->reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kResetTestFailed );
   EXPECT_EQ( errRetVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// Test the reportMonitorAction method when Send is successfull
/// Verify the return value is kNoError
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, ReportMonitorAction_Success )
{
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction action = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kPassed;

   // Expectations
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).m_monitorAction, Send( testing::_ ) )
   .WillOnce( testing::Return( ara::core::Result<void>::FromValue() ) );

   // Execution
   auto result = m_MonitorSkeletonInst_up->reportMonitorAction( action );

   // Assertions
   EXPECT_EQ( result, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// Test the reportMonitorAction method when Send is failed
/// Verify the return value is kGenericError
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, ReportMonitorAction_SendFailed )
{
   // Setup
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction action = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kPassed;

   // Expectations
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).m_monitorAction, Send( testing::_ ) )
   .WillOnce( testing::Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   // Execution
   auto result = m_MonitorSkeletonInst_up->reportMonitorAction( action );

   // Assertions
   EXPECT_EQ( result, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kGenericError );
}


/// Test the functionality of onOperationCycleUpdate.
/// Verify that GetNewSamples shall be invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testonOperationCycleUpdate_success )
{
   IInitMonitorMock initMonitorInst;

   CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
   ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );
   m_MonitorSkeletonInst_up->offer( initMonitorInst );

   ara::core::Result<size_t> res( 0 );

   EXPECT_CALL( m_MonitorSkeletonInst_up->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( res ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );
   m_operationCycleUpdateCallback();
}

/// Test the functionality of handleOperationCycleUpdate called as a result of onOperationCycleUpdate().
/// Verify that handleOperationCycleUpdate is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, handleOperationCycleUpdate_onOperationCycleUpdate )
{
   CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
   ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   ara::core::Result<size_t>                                                   res( 0 );
   std::function<void (ara::com::SamplePtr<const OperationCycleStateKeyType>)> getSampleCallback;
   IInitMonitorMock                                                            initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );

   EXPECT_CALL( m_MonitorSkeletonInst_up->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getSampleCallback ), ::Return( res ) ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );
   m_operationCycleUpdateCallback();

   ASSERT_NE( nullptr, getSampleCallback );
   std::unique_ptr<OperationCycleStateKeyType> newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *newOperationCycleState = OperationCycleStateKeyType::kStart;
   EXPECT_CALL( initMonitorInst, initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );

   // Invoke handleOperationCycleUpdate() via callback registered with GetNewSamples()
   getSampleCallback( std::move( newOperationCycleState ) );
}

/// Test the functionality of handleOperationCycleUpdate when f_newOperationCycleState is null pointer.
/// Verify that the call shall be considered as erroneous.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_nullptr )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );
   m_MonitorSkeletonInst_up->handleOperationCycleUpdate( std::move( nullptr ) );
}

/// Test the functionality of handleOperationCycleUpdate when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_initMonitor_nullptr )
{
   ASSERT_EQ( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p, nullptr );

   std::unique_ptr<const OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<const OperationCycleStateKeyType>();

   EXPECT_DEATH( m_MonitorSkeletonInst_up->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) ), _ );
}

/// Test the functionality of handleOperationCycleUpdate is case of operation cycle state OperationCycleStateKeyType::kEnd.
/// Verify that initMonitor is not invoked
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_keyType_kEnd )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   std::unique_ptr<OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *f_newOperationCycleState = OperationCycleStateKeyType::kEnd;
   EXPECT_CALL( initMonitorInst, initMonitor ).Times( 0 );
   m_MonitorSkeletonInst_up->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
}

/// Test the functionality of handleOperationCycleUpdate is case of operation cycle state OperationCycleStateKeyType::kStart.
/// Verify that initMonitor is invoked with kRestart.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_keyType_kStart )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   std::unique_ptr<OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *f_newOperationCycleState = OperationCycleStateKeyType::kStart;
   EXPECT_CALL( initMonitorInst, initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );
   m_MonitorSkeletonInst_up->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
}

/// Test the functionality of handleOperationCycleUpdate is case of invalidValue for operation cycle state
/// Verify that initMonitor is not invoked.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_keyType_unsupportedValue )
{
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   std::unique_ptr<OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   constexpr std::uint8_t operationCycleStateKeyType_UNSUPPORTED { 0x02U };

   *f_newOperationCycleState = static_cast<OperationCycleStateKeyType>( operationCycleStateKeyType_UNSUPPORTED );

   EXPECT_CALL( initMonitorInst, initMonitor ).Times( 0 );
   m_MonitorSkeletonInst_up->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
}

// This is black test case added for statement coverage and does not validates anything. Hence not Docs-As-Code header is not added.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testupdateEventStatus )
{
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).EventStatus, Update( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed ) ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_MonitorSkeletonInst_up->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );

   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).EventStatus, Update( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ) ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_MonitorSkeletonInst_up->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestNotCompletedThisOperationCycle );
}

/// Test the functionality of getEventFaultDetectionCounter.
/// Verify that getEventFaultDetectionCounter invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testGetEventFaultDetectionCounter )
{
   IInitMonitorMock                            initMonitorInst;
   std::function<ara::core::Future<int8_t>( )> getEventFaultDetectionCounterCallback;

   m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p = &initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 2 ).WillRepeatedly( Return( 127 ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getEventFaultDetectionCounterCallback ), ::Return( ara::core::Result<void>() ) ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   m_MonitorSkeletonInst_up->offer( initMonitorInst );

   // Invoke getEventFaultDetectionCounter through callback registered via RegisterGetHandler
   ASSERT_NE( nullptr, getEventFaultDetectionCounterCallback );
   auto value { getEventFaultDetectionCounterCallback() };

   EXPECT_EQ( 127, value.GetResult().Value() );
}

/// Test the functionality of getMonitorFaultDetectionCounter.
/// Verify that getMonitorFaultDetectionCounter returns the expected value.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_getMonitorFaultDetectionCounter )
{
   IInitMonitorMock initMonitorInst;

   m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p = &initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).WillOnce( Return( 127 ) );

   auto future { m_MonitorSkeletonInst_up->getMonitorFaultDetectionCounter() };
   auto result { future.GetResult() };

   ASSERT_EQ( true, result.HasValue() );
   ASSERT_EQ( 127, result.Value().f_fdc );
}

/// Test the functionality of getFaultDetectionCounterValue when m_monitorSkeletonCallback_p is nullptr.
/// Verify that ara::core::Abort() is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_getFaultDetectionCounterValue_m_monitorSkeletonCallback_p_nullptr )
{
   m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p = nullptr;

   EXPECT_DEATH( m_MonitorSkeletonInst_up->getFaultDetectionCounterValue(), _ );
}

/// Test the functionality of getFaultDetectionCounterValue.
/// Verify that getFaultDetectionCounterValue returns the expected value.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_getFaultDetectionCounterValue )
{
   IInitMonitorMock initMonitorInst;

   m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p = &initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).WillOnce( Return( 127 ) );

   auto value { m_MonitorSkeletonInst_up->getFaultDetectionCounterValue() };

   EXPECT_EQ( 127, value );
}

/// Test the functionality of handleControlDtcStatusChanged when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_monitorSkeletonCallback_nullptr )
{
   ASSERT_EQ( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p, nullptr );

   EXPECT_DEATH( m_MonitorSkeletonInst_up->handleControlDtcStatusChanged( false ), _ );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been disabled.
/// Verify that initMonitor is invoked with kDisabled.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlDisabled )
{
   bool const dtcControlEnabled { false };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kDisabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kDisabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst_up->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst_up->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been enabled but the EnableConditions are not fullfilled.
/// Verify that initMonitor is not invoked
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsNotFulfilled )
{
   bool const dtcControlEnabled { true };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall not be called
   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );

   m_MonitorSkeletonInst_up->m_enableConditionsState = false;
   m_MonitorSkeletonInst_up->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst_up->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been enabled and the EnableConditions are already fullfilled.
/// Verify that initMonitor is invoked with kReenabled.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsFulfilled )
{
   bool const dtcControlEnabled { true };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kReenabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst_up->m_enableConditionsState = true;
   m_MonitorSkeletonInst_up->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst_up->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_monitorSkeletonCallback_nullptr )
{
   ASSERT_EQ( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p, nullptr );

   EXPECT_DEATH( m_MonitorSkeletonInst_up->handleEnableConditionsStateChanged( false ), _ );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are no longer fulfilled
/// Verify that initMonitor is invoked with kDisabled.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsNotFulfilled )
{
   bool const areEnableConditionsFulfilled { false };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kDisabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kDisabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst_up->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst_up->m_enableConditionsState.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are now fulfilled but dtc control is disabled
/// Verify that initMonitor is not invoked
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlDisabled )
{
   bool const areEnableConditionsFulfilled { true };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall not be called
   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );

   m_MonitorSkeletonInst_up->m_isDTCControlEnabled = false;
   m_MonitorSkeletonInst_up->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst_up->m_enableConditionsState.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are now fulfilled and the dtc control is already enabled
/// Verify that initMonitor is invoked with kReenabled.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlEnabled )
{
   bool const areEnableConditionsFulfilled { true };

   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   m_MonitorSkeletonInst_up->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst_up->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kReenabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst_up->m_isDTCControlEnabled = true;
   m_MonitorSkeletonInst_up->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst_up->m_enableConditionsState.load() );
}

/// Test the updateEventStatus when Update fails.
/// Verify the return value is kGenericError.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, UpdateEventStatus_Error )
{
   // Verify that the EventStatus.Update method was called with the expected new status
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).EventStatus, Update( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   // Call the method to update the event status
   m_MonitorSkeletonInst_up->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
}

/// Test the updateEventStatus when Update fails.
/// Verify Update() when service not offered.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, UpdateEventStatus_Error_kServiceNotOffered )
{
   // Verify that the EventStatus.Update method was called with the expected new status
   EXPECT_CALL( ( *m_MonitorSkeletonInst_up ).EventStatus, Update( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::com::ComErrc::kServiceNotOffered ) ) );

   // Call the method to update the event status
   m_MonitorSkeletonInst_up->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
}

/// Test the functionality of onOperationCycleUpdate in case of error condition
/// Verify the return value is kGenericError.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testonOperationCycleUpdate_Error )
{
   IInitMonitorMock initMonitorInst;

   CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
   ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );
   m_MonitorSkeletonInst_up->offer( initMonitorInst );

   auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_MonitorSkeletonInst_up->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );

   m_operationCycleUpdateCallback();
}
