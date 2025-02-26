//! @copyright 2022-2024 Robert Bosch GmbH. All rights reserved.

#include <ara/diag/event.h>
#include <ara/diag/monitor.h>
#include <ara/diag/condition.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent_proxy.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <ara/com/types.h>
#include <ara/com/runtime/runtimeMock.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::Test;

bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::fields::EventStatus           bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::EventStatus {};
bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::fields::EventStatus              bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::CRbDiagEventProxy::EventStatus {};
bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::fields::FaultDetectionCounter bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::FaultDetectionCounter {};
bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::fields::M_conditionState  bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::CRbDiagConditionSkeleton::m_conditionState {};
bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::events::M_monitorAction     bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeleton::m_monitorAction {};
bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::fields::M_state         bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy::m_state {};

class RbDiagEventManagement_CT
   : public ::testing::Test
{
public:
   virtual ~RbDiagEventManagement_CT()
   {
   }

   MOCK_METHOD1( onChangeInitMonitorStatusMock, void ( ara::diag::InitMonitorReason reason ) );
   MOCK_METHOD0( onChangeFDCMock, int8_t( void ) );

protected:
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::CRbDiagEventProxyMock                   m_eventProxy;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxyMock m_operationCycleProxy;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                                                      m_flatCfgFactoryMock;
   std::function<void()>                                                                                     m_operationCycleUpdateCallback;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeletonMock         m_monitorSkeleton;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeletonMock             m_eventSkeleton;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::CRbDiagConditionSkeletonMock     m_conditionSkeleton;
   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>                                                   flatBufferPtr;

   virtual void SetUp()
   {
      flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();
   }

   virtual void TearDown()
   {
   }

   bosch::vrte::exm::ExecutionClientExtMock mock_exm;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: RbDiagEventManagement_CT::reportMonitorAction
///    :id: TS_CT_RbDiagEventManagement_CT_reportMonitorAction
///    :status: accepted
///    :tests: SC_rb_diag_eventmanagement
///    :tags: test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that reporting of monitor action is successful by rb_diag_eventmanagement.
///    SEQ_MonitorInternalDebouncing_ReportMonitorAction is tested with this CT.
///
///    Procedure
///    ~~~~~~~~~
///
///    A monitor action is reported by application. Status is forwarded to plugin using ara::com mock.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the status is correctly received by the ara::com mock.
///
///    Test Steps
///    ----------
///
///    1. Create a mock flatcfg for rb-diag where the configurations parameters are mocked as well.
///    2. Use the ara::diag::Monitor interface and call ReportMonitorAction method call.
///    3. Verify that a pointer to mocked flatcfg is created via the FlatCfgFactory class.
///    4. Verify that status is reported using ara::com mock calls.
///@endverbatim
TEST_F( RbDiagEventManagement_CT, reportMonitorAction )
{
   std::shared_ptr<ara::diag::Monitor>                                                monitor;
   LIBARADIAGFlatBuffer::DiagnosticMonitor                                            monitors;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monitorVec;
   LIBARADIAGFlatBuffer::flatbuffer::String                                           monitorSpecifier( "Monitor1Instance" );
   LIBARADIAGFlatBuffer::flatbuffer::String                                           operationCycleName( "operationCycle1" );
   ara::com::runtime::araComRuntimeMock                                               runtimeMockAraCom;
   ara::com::InstanceIdentifierContainer                                              container {};
   ara::com::InstanceIdentifier                                                       identifier { 100U, 1U, ara::com::NetworkBindingEnum::IPC };            //create instance identifier from instance, and service id and deployment type

   container.emplace_back( identifier );

   auto onChangeInitMonitorStatusPointer = std::bind( &RbDiagEventManagement_CT::onChangeInitMonitorStatusMock, this, std::placeholders::_1 );
   auto onChangeFDCPointer               = std::bind( &RbDiagEventManagement_CT::onChangeFDCMock, this );

   EXPECT_CALL( monitors, conditionsMonitor() ).Times( 1 ).WillOnce( Return( nullptr ) );

   LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();
   monitorVec.push_back( &monitors );

   flatBufferPtr->DiagnosticMonitorVec_ptr = &monitorVec;
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1 ).WillRepeatedly( Return( flatBufferPtr ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &monitorSpecifier ) );

   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy::m_state, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy::m_state, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_operationCycleUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );

   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::EventStatus, Update( _ ) ).Times( 1 );
   EXPECT_CALL( *this, onChangeFDCMock() ).Times( 1 ).WillOnce( Return( 2 ) );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::FaultDetectionCounter, RegisterGetHandler( _ ) ).Times( 1 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::FaultDetectionCounter, Update( 2 ) ).Times( 1 );
   EXPECT_CALL( m_monitorSkeleton, OfferService() ).Times( 1 );
   EXPECT_CALL( m_eventSkeleton, OfferService() ).Times( 1 );
   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   EXPECT_CALL( runtimeMockAraCom, ResolveInstanceIDs( _ ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );

   // creating monitor test object
   monitor = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( "Monitor1Instance" ), onChangeInitMonitorStatusPointer, onChangeFDCPointer );

   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::EventStatus, Update( _ ) ).Times( 1 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeleton::m_monitorAction, Send( testing::Matcher<const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction&>( _ ) ) ).Times( 1 );
   monitor->ReportMonitorAction( ara::diag::MonitorAction::kFailed );

   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton::EventStatus, Update( _ ) ).Times( 1 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeleton::m_monitorAction, Send( testing::Matcher<const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction&>( _ ) ) ).Times( 1 );
   monitor->ReportMonitorAction( ara::diag::MonitorAction::kPassed );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: RbDiagEventManagement_CT::getEventStatus
///    :id: TS_CT_RbDiagEventManagement_CT_getEventStatus
///    :status: accepted
///    :tests: SC_rb_diag_eventmanagement
///    :tags: test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that event status is read successfully by rb_diag_eventmanagement.
///    SEQ_Event_GetEventStatus.plantuml is tested with this CT.
///
///    Procedure
///    ~~~~~~~~~
///
///    Application calls ara::diag API to read event status. Status returned by ara::com mock is given to application.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the status given by the ara::com mock is forwarded to application.
///
///    Test Steps
///    ----------
///
///    1. Create a mock flatcfg for rb-diag where the configurations parameters are mocked as well.
///    2. Use the ara::diag::Event interface and call GetEventStatus method call.
///    3. Verify that a pointer to mocked flatcfg is created via the FlatCfgFactory class.
///    4. Simulate the event status using ara::com mock calls and verify that status is returned to application.
///@endverbatim
TEST_F( RbDiagEventManagement_CT, getEventStatus )
{
   std::shared_ptr<ara::diag::Event>                                                              event;
   LIBARADIAGFlatBuffer::DiagnosticEvent                                                          events;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEvent*>               eventVec;
   LIBARADIAGFlatBuffer::flatbuffer::String                                                       eventSpecifier( "Event1Instance" );
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> eventStatus;
   ara::com::runtime::araComRuntimeMock                                                           runtimeMockAraCom;
   ara::com::InstanceIdentifierContainer                                                          container {};
   ara::com::InstanceIdentifier                                                                   identifier { 100U, 1U, ara::com::NetworkBindingEnum::IPC };//create instance identifier from instance, and service id and deployment type

   container.emplace_back( identifier );

   LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticEventMock>();
   eventVec.push_back( &events );
   flatBufferPtr->DiagnosticEventVec_ptr = &eventVec;
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1 ).WillRepeatedly( Return( flatBufferPtr ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, eventInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &eventSpecifier ) );
   EXPECT_CALL( runtimeMockAraCom, ResolveInstanceIDs( _ ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );

   // creating event test object
   event = std::make_shared<ara::diag::Event>( ara::core::InstanceSpecifier( "Event1Instance" ) );
   eventStatus.set_value( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( ara::diag::MonitorAction::kFailed ) );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::CRbDiagEventProxy::EventStatus, Get() ).Times( 1 ).WillOnce( Return( ::testing::ByMove( std::move( eventStatus.get_future() ) ) ) );
   auto result = event->GetEventStatus();

   EXPECT_EQ( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( ara::diag::MonitorAction::kFailed ), result.Value().eventStatus );
}


///@verbatim embed:rst:leading-slashes
///.. test_spec:: RbDiagEventManagement_CT::setCondition
///    :id: TS_CT_RbDiagEventManagement_CT_setCondition
///    :status: accepted
///    :tests: SC_rb_diag_eventmanagement, SWS_DM_01093
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify if the state of a condition is successfully forwarded to the application consuming the conditions when another application uses the Condition::setCondition() API.
///    Check that the new reported state is stored in the library since the DM daemon is never involved in the conditions handling.
///
///    Procedure
///    ~~~~~~~~~
///
///    Application calls ara::diag::Condition::SetCondition() API to set the state of the condition.
///    Then it calls ara::diag::Condition::GetCondition() to get and verify the value stored inside the library.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the new condition state is stored in the library and then forwarded to the consuming application.
///
///    Test Steps
///    ----------
///
///    1. Create a mock flatcfg for rb-diag where the configurations parameters (conditions related) are mocked as well.
///    2. Use the ara::diag::Condition interface and call SetCondition() method to change the state of the condition.
///    3. Simulate that the new condition state is forwarded to a consuming application using ara::com mocks (i.e. Update() is called on the ara::com field)
///    4. Use the ara::diag::Condition::GetCondition() interface method to verify that the new condition state was properly stored.
///@endverbatim
TEST_F( RbDiagEventManagement_CT, setCondition )
{
   using EConditionState = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;

   LIBARADIAGFlatBuffer::DiagnosticEnableCondition                                            enableCondition;
   LIBARADIAGFlatBuffer::flatbuffer::String                                                   conditionSpecifier( "conditionInstanceSpecifier" );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> enableConditionsVec;

   enableConditionsVec.push_back( &enableCondition );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &enableConditionsVec ) );
   EXPECT_CALL( enableCondition, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &conditionSpecifier ) );
   EXPECT_CALL( enableCondition, conditionState() ).Times( 1U ).WillOnce( Return( false ) );

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );

   EXPECT_CALL( m_conditionSkeleton, OfferService() ).Times( 1U );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::CRbDiagConditionSkeleton::m_conditionState, Update( EConditionState::kConditionFalse ) ).Times( 1U );

   // create the condition test object
   std::shared_ptr<ara::diag::Condition> condition = std::make_shared<ara::diag::Condition>( ara::core::InstanceSpecifier( conditionSpecifier.str() ) );

   // verify that the ara::com Update() method is called on the conditionState field when SetCondition() is executed
   EXPECT_CALL( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::CRbDiagConditionSkeleton::m_conditionState, Update( EConditionState::kConditionTrue ) ).Times( 1U );

   // call ara::diag::Condition::SetCondition()
   auto setResult = condition->SetCondition( ara::diag::ConditionType::kConditionTrue );

   // verify that the stored conditionState is the one that we previously set
   EXPECT_EQ( ara::diag::ConditionType::kConditionTrue, condition->GetCondition().Value() );

   // expect added to avoid gmock warnings since StopOfferService() is called on the Condition destructor
   EXPECT_CALL( m_conditionSkeleton, StopOfferService() ).Times( 1U );
}
