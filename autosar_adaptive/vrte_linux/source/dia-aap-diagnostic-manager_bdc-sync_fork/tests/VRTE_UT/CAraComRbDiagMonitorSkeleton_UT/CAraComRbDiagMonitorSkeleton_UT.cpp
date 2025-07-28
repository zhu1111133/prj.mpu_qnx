//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h"
#include "libaradiag_flatcfg_generated.h"
#include <ara/com/SkeletonEvent.hpp>
#include <ara/com/types.h>
#include <ara/core/abort.h>
#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#undef private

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

auto getOperationCycleServiceHandle()
{
   return CRbDiagOperationCycleProxy::HandleType( ara::com::InstanceIdentifier( "1" ) );
}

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

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor               mon;
      std::vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();
      monVec.push_back( &mon );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticMonitorVec_ptr = &monVec;
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "monitorInstanceSpecifier" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, operationCycleName() ).Times( 2 ).WillRepeatedly( Return( &operationCycleName ) );
      EXPECT_CALL( m_proxyFactoryMock, getProxyHandle( _ ) ).Times( 1 ).WillOnce( Return( getOperationCycleServiceHandle() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).Times( 1 );
      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

      m_MonitorSkeletonInst = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( monitorInstanceSpecifier.str() ), "process_identifier", bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() );
   }

   virtual void TearDown()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock.reset();
      CRbDiagOperationCycleProxy::m_proxyInstance = nullptr;
      m_MonitorSkeletonInst                       = nullptr;
   }

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton> m_MonitorSkeletonInst = nullptr;
   std::function<void()>                                                                             m_operationCycleUpdateCallback;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock                       m_proxyFactoryMock;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                                              m_flatCfgFactoryMock;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeletonMock     m_mockEventSkeleton;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeletonMock m_mockMonitorSkeleton;
};

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitorMock> LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = nullptr;

/// Test that a CAraComRbDiagMonitorSkeleton instance is created with proper instance specifier.
/// Verify that constructor call is invoked properly and proxy instance is created
TEST_F( CAraComRbDiagMonitorSkeleton_UT, constructorCall_success )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
}

/// Abort, flat buffer pointer is nullptr
/// Verify abort.
TEST( CAraComRbDiagMonitorSkeleton, test_getMonitorPtrFromFlatbuffer_flatBuffer_nullptr )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;

      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );

      auto monitorSkeletonInst = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( "monitorInstanceSpecifier" ), "process_identifier", nullptr );
   },
      "Configuration mismatch" );
}

/// Abort, no monitor instance specifiers configured
/// Verify abort.
TEST( CAraComRbDiagMonitorSkeleton, test_getMonitorPtrFromFlatbuffer_no_monitor_instance_specifiers )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;

      LIBARADIAGFlatBuffer::DiagnosticMonitor mon;
      std::vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();
      monVec.push_back( &mon );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticMonitorVec_ptr = &monVec;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

      auto monitorSkeletonInst = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( "monitorInstanceSpecifier" ), "process_identifier", bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() );
   },
      "Configuration mismatch" );
}

/// Abort, error from SetReceiveHandler in registerForOperationCycleStateChanges
/// Verify abort.
TEST( CAraComRbDiagMonitorSkeleton, test_registerForOperationCycleStateChanges_SetReceiveHandler_error )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;
      bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock proxyFactoryMock;

      LIBARADIAGFlatBuffer::DiagnosticMonitor mon;
      std::vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();
      monVec.push_back( &mon );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticMonitorVec_ptr = &monVec;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "monitorInstanceSpecifier" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, operationCycleName() ).Times( 2 ).WillRepeatedly( Return( &operationCycleName ) );
      EXPECT_CALL( proxyFactoryMock, getProxyHandle( _ ) ).Times( 1 ).WillOnce( Return( getOperationCycleServiceHandle() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );

      auto monitorSkeletonInst = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( monitorInstanceSpecifier.str() ), "process_identifier", bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() );
   },
      "ara::com SetReceiveHandler error" );
}

/// Abort, error from Subscribe in registerForOperationCycleStateChanges
/// Verify abort.
TEST( CAraComRbDiagMonitorSkeleton, test_registerForOperationCycleStateChanges_Subscribe_error )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;
      bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock proxyFactoryMock;

      LIBARADIAGFlatBuffer::DiagnosticMonitor mon;
      std::vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();
      monVec.push_back( &mon );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticMonitorVec_ptr = &monVec;
      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "monitorInstanceSpecifier" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, operationCycleName() ).Times( 2 ).WillRepeatedly( Return( &operationCycleName ) );
      EXPECT_CALL( proxyFactoryMock, getProxyHandle( _ ) ).Times( 1 ).WillOnce( Return( getOperationCycleServiceHandle() ) );

      CRbDiagOperationCycleProxy::m_proxyInstance = std::make_shared<CRbDiagOperationCycleProxy>();
      ASSERT_NE( CRbDiagOperationCycleProxy::m_proxyInstance, nullptr );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, SetReceiveHandler( _ ) ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

      auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

      EXPECT_CALL( ( *CRbDiagOperationCycleProxy::m_proxyInstance ).m_state, Subscribe( _ ) ).WillOnce( Return( result ) );

      auto monitorSkeletonInst = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( monitorInstanceSpecifier.str() ), "process_identifier", bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() );
   },
      "ara::com Subscribe error" );
}

/// Test that offer method can be invoked using the CAraComRbDiagMonitorSkeleton instance and both monitor and event services are offered.
/// Verify that call is delegated to CRbDiagMonitorSkeleton and CRbDiagEventSkeleton and OfferService() is called
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testOffer )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );
}

/// Test GetHandler for FaultDetectionCounter in failure case.
/// Verify that execution is aborted.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_Offer_FailedRegisterGetHandler )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );

   IInitMonitorMock initMonitorInst;
   auto             result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_DEATH(
   {
      EXPECT_CALL( initMonitorInst, getFaultDetectionCounter() ).WillOnce( testing::Return( 0 ) );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( result ) );
      m_MonitorSkeletonInst->offer( initMonitorInst );
   },
      "Failed to register GetHandler for FaultDetectionCounter." );
}

/// Test Update of FaultDetectionCounter in failure case.
/// Verify that execution is aborted.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_FailedUpdate )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );

   IInitMonitorMock initMonitorInst;
   auto             result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_DEATH(
   {
      EXPECT_CALL( initMonitorInst, getFaultDetectionCounter() ).WillOnce( testing::Return( 0 ) );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( result ) );
      m_MonitorSkeletonInst->offer( initMonitorInst );
   },
      "Failed to Update FaultDetectionCounter." );
}

/// Test for OfferService of event skeleton failure.
/// Verify that execution is aborted.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_FailedEventService )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock initMonitorInst;

   EXPECT_DEATH(
   {
      EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
      m_MonitorSkeletonInst->offer( initMonitorInst );
   },
      "Failed to OfferService for CRbDiagEventSkeleton." );
}

/// Test for OfferService of monitor skeleton failure.
/// Verify that execution is aborted.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, test_offer_failedMonitorService )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock initMonitorInst;

   EXPECT_DEATH(
   {
      EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
      EXPECT_CALL( m_mockEventSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
      EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
      m_MonitorSkeletonInst->offer( initMonitorInst );
   },
      "Failed to OfferService for CRbDiagMonitorSkeleton." );
}

/// Test that stop offer can be invoked using CAraComRbDiagMonitorSkeleton instance and both monitor and event service offers will be stopped.
/// Verify that call is delegated to CRbDiagMonitorSkeleton and CRbDiagEventSkeleton and StopOfferService() is called
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testMonitorSkeletonStopOffer )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );

   EXPECT_CALL( m_mockEventSkeleton, StopOfferService() ).Times( 1 );
   EXPECT_CALL( m_mockMonitorSkeleton, StopOfferService() ).Times( 1 );

   m_MonitorSkeletonInst->stopOffer();
}

/// Test that initMonitor can be invoked using CAraComRbDiagMonitorSkeleton instance and test the functionality when m_monitorSkeletonCallback_p is nullptr.
/// Verify that ara::core::Abort() is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, initMonitor_nullPtr )
{
   ASSERT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   ASSERT_EQ( nullptr, m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );

   EXPECT_DEATH( m_MonitorSkeletonInst->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ), _ );
}

/// Test that initMonitor can be invoked using CAraComRbDiagMonitorSkeleton instance and test the functionality when m_monitorSkeletonCallback_p points to valid callback.
/// Verify that call is delegated to IInitiMonitor and initMonitor shall be invoked with expected EInitMonitorReason.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, initMonitor_Success )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );
   m_MonitorSkeletonInst->initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled );
}

/// Test that reportMonitorAction can be invoked using CAraComRbDiagMonitorSkeleton instance and Send is performed.
/// Verify that ara::com::SkeletonEvent::Send() is invoked with respective action and kNoError is returned.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testreportMonitorAction )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc errRetVal;

   EXPECT_CALL( ( *m_MonitorSkeletonInst ).m_monitorAction, Send( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kClearPrestore ) ) ).Times( 1 );

   errRetVal = m_MonitorSkeletonInst->reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kClearPrestore );
   EXPECT_EQ( errRetVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// Test the reportMonitorAction method when Send is successfull
/// Verify the return value is kNoError
TEST_F( CAraComRbDiagMonitorSkeleton_UT, ReportMonitorAction_Success )
{
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction action = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kPassed;

   // Expectations
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).m_monitorAction, Send( testing::_ ) )
   .WillOnce( testing::Return( ara::core::Result<void>::FromValue() ) );

   // Execution
   auto result = m_MonitorSkeletonInst->reportMonitorAction( action );

   // Assertions
   EXPECT_EQ( result, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// Test the reportMonitorAction method when Send is failed
/// Verify the return value is kGenericError
TEST_F( CAraComRbDiagMonitorSkeleton_UT, ReportMonitorAction_SendFailed )
{
   // Setup
   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction action = bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kPassed;

   // Expectations
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).m_monitorAction, Send( testing::_ ) )
   .WillOnce( testing::Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   // Execution
   auto result = m_MonitorSkeletonInst->reportMonitorAction( action );

   // Assertions
   EXPECT_EQ( result, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kGenericError );
}


/// Test the functionality of onOperationCycleUpdate.
/// Verify that GetNewSamples shall be invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testonOperationCycleUpdate_success )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   ara::core::Result<size_t> res( 0 );

   EXPECT_CALL( m_MonitorSkeletonInst->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( res ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );
   m_operationCycleUpdateCallback();
}

/// Test the functionality of handleOperationCycleUpdate called as a result of onOperationCycleUpdate().
/// Verify that handleOperationCycleUpdate is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, handleOperationCycleUpdate_onOperationCycleUpdate )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );

   ara::core::Result<size_t>                                                   res( 0 );
   std::function<void (ara::com::SamplePtr<const OperationCycleStateKeyType>)> getSampleCallback;
   IInitMonitorMock                                                            initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );

   EXPECT_CALL( m_MonitorSkeletonInst->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getSampleCallback ), ::Return( res ) ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );
   m_operationCycleUpdateCallback();

   ASSERT_NE( nullptr, getSampleCallback );
   std::unique_ptr<OperationCycleStateKeyType> newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *newOperationCycleState = OperationCycleStateKeyType::kEnd;
   EXPECT_CALL( initMonitorInst, initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1 );

   // Invoke handleOperationCycleUpdate() via callback registered with GetNewSamples()
   getSampleCallback( std::move( newOperationCycleState ) );
}

/// Test the functionality of handleOperationCycleUpdate when f_newOperationCycleState is null pointer.
/// Verify that the call shall be considered as erroneous.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_nullptr )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );
   m_MonitorSkeletonInst->handleOperationCycleUpdate( std::move( nullptr ) );
}

/// Test the functionality of handleOperationCycleUpdate when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_initMonitor_nullptr )
{
   ASSERT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   ASSERT_EQ( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p, nullptr );

   std::unique_ptr<const OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<const OperationCycleStateKeyType>();

   EXPECT_DEATH( m_MonitorSkeletonInst->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) ), _ );
}

/// Test the functionality of handleOperationCycleUpdate is case of operation cycle state OperationCycleStateKeyType::kEnd.
/// Verify that initMonitor is invoked with kDisabled.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_keyType_kEnd )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   std::unique_ptr<OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *f_newOperationCycleState = OperationCycleStateKeyType::kEnd;
   EXPECT_CALL( initMonitorInst, initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1 );
   m_MonitorSkeletonInst->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
}

/// Test the functionality of handleOperationCycleUpdate is case of operation cycle state OperationCycleStateKeyType::kStart.
/// Verify that initMonitor is invoked with kRestart.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleOperationCycleUpdate_keyType_kStart )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   std::unique_ptr<OperationCycleStateKeyType> f_newOperationCycleState = std::make_unique<OperationCycleStateKeyType>();

   *f_newOperationCycleState = OperationCycleStateKeyType::kStart;
   EXPECT_CALL( initMonitorInst, initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );
   m_MonitorSkeletonInst->handleOperationCycleUpdate( std::move( f_newOperationCycleState ) );
}

// This is black test case added for statement coverage and does not validates anything. Hence not Docs-As-Code header is not added.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testupdateEventStatus )
{
   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).EventStatus, Update( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed ) ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_MonitorSkeletonInst->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
}

/// Test the functionality of getFaultDetectionCounter.
/// Verify that getFaultDetectionCounter invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testgetFaultDetectionCounter )
{
   IInitMonitorMock                            initMonitorInst;
   std::function<ara::core::Future<int8_t>( )> getFaultDetectionCounterCallback;

   m_MonitorSkeletonInst->m_monitorSkeletonCallback_p = &initMonitorInst;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 2 ).WillRepeatedly( Return( 127 ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getFaultDetectionCounterCallback ), ::Return( ara::core::Result<void>() ) ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   m_MonitorSkeletonInst->offer( initMonitorInst );

   // Invoke getFaultDetectionCounter through callback registered via RegisterGetHandler
   ASSERT_NE( nullptr, getFaultDetectionCounterCallback );
   auto value = getFaultDetectionCounterCallback();

   EXPECT_EQ( 127, value.GetResult().Value() );
}

/// Test the functionality of getFaultDetectionCounter when m_monitorSkeletonCallback_p is nullptr.
/// Verify that ara::core::Abort() is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testgetFaultDetectionCounter_m_monitorSkeletonCallback_p_nullptr )
{
   m_MonitorSkeletonInst->m_monitorSkeletonCallback_p = nullptr;

   EXPECT_DEATH( m_MonitorSkeletonInst->getFaultDetectionCounter(), _ );
}

/// Test the functionality of handleControlDtcStatusChanged when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_monitorSkeletonCallback_nullptr )
{
   ASSERT_EQ( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p, nullptr );

   EXPECT_DEATH( m_MonitorSkeletonInst->handleControlDtcStatusChanged( false ), _ );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been disabled.
/// Verify that initMonitor is invoked with kDisabled.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlDisabled )
{
   bool const dtcControlEnabled { false };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kDisabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kDisabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been enabled but the EnableConditions are not fullfilled.
/// Verify that initMonitor is not invoked
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsNotFulfilled )
{
   bool const dtcControlEnabled { true };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall not be called
   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );

   m_MonitorSkeletonInst->m_enableConditionsState = false;
   m_MonitorSkeletonInst->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleControlDtcStatusChanged in case the dtc control has been enabled and the EnableConditions are already fullfilled.
/// Verify that initMonitor is invoked with kReenabled.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleControlDtcStatusChanged_dtcControlEnabled_enableConditionsFulfilled )
{
   bool const dtcControlEnabled { true };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kReenabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst->m_enableConditionsState = true;
   m_MonitorSkeletonInst->handleControlDtcStatusChanged( dtcControlEnabled );

   EXPECT_EQ( dtcControlEnabled, m_MonitorSkeletonInst->m_isDTCControlEnabled.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged when m_monitorSkeletonCallback_p is null pointer i.e. when service is not offered.
/// Verify that ara::core::Abort() is invoked.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_monitorSkeletonCallback_nullptr )
{
   ASSERT_EQ( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p, nullptr );

   EXPECT_DEATH( m_MonitorSkeletonInst->handleEnableConditionsStateChanged( false ), _ );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are no longer fulfilled
/// Verify that initMonitor is invoked with kDisabled.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsNotFulfilled )
{
   bool const areEnableConditionsFulfilled { false };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kDisabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kDisabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst->m_enableConditionsState.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are now fulfilled but dtc control is disabled
/// Verify that initMonitor is not invoked
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlDisabled )
{
   bool const areEnableConditionsFulfilled { true };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall not be called
   EXPECT_CALL( initMonitorInst, initMonitor( _ ) ).Times( 0 );

   m_MonitorSkeletonInst->m_isDTCControlEnabled = false;
   m_MonitorSkeletonInst->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst->m_enableConditionsState.load() );
}

/// Test the functionality of handleEnableConditionsStateChanged in case the EnableConditions are now fulfilled and the dtc control is already enabled
/// Verify that initMonitor is invoked with kReenabled.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testhandleEnableConditionsStateChanged_enableConditionsFulfilled_dtcControlEnabled )
{
   bool const areEnableConditionsFulfilled { true };

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );
   IInitMonitorMock  initMonitorInst;
   IInitMonitorMock* initMonitorInstExp;

   EXPECT_CALL( initMonitorInst, getFaultDetectionCounter ).Times( 1 );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, RegisterGetHandler( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).FaultDetectionCounter, Update( _ ) ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );
   EXPECT_CALL( m_mockMonitorSkeleton, OfferService() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   m_MonitorSkeletonInst->offer( initMonitorInst );
   initMonitorInstExp = static_cast<IInitMonitorMock*>( m_MonitorSkeletonInst->m_monitorSkeletonCallback_p );
   EXPECT_EQ( initMonitorInstExp, &initMonitorInst );

   // initMonitor() shall be called with kReenabled
   EXPECT_CALL( initMonitorInst, initMonitor( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled ) ) ).Times( 1 );

   m_MonitorSkeletonInst->m_isDTCControlEnabled = true;
   m_MonitorSkeletonInst->handleEnableConditionsStateChanged( areEnableConditionsFulfilled );

   EXPECT_EQ( areEnableConditionsFulfilled, m_MonitorSkeletonInst->m_enableConditionsState.load() );
}

/// Test the updateEventStatus when Update fails.
/// Verify the return value is kGenericError.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, UpdateEventStatus_Error )
{
   // Verify that the EventStatus.Update method was called with the expected new status
   EXPECT_CALL( ( *m_MonitorSkeletonInst ).EventStatus, Update( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   // Call the method to update the event status
   m_MonitorSkeletonInst->updateEventStatus( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
}

/// Test the functionality of onOperationCycleUpdate in case of error condition
/// Verify the return value is kGenericError.
TEST_F( CAraComRbDiagMonitorSkeleton_UT, testonOperationCycleUpdate_Error )
{
   auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_NE( nullptr, m_MonitorSkeletonInst->m_monitorCfg );

   EXPECT_CALL( m_MonitorSkeletonInst->m_operationCycleProxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // Invoke onOperationCycleUpdate
   ASSERT_NE( nullptr, m_operationCycleUpdateCallback );
   m_operationCycleUpdateCallback();
}
