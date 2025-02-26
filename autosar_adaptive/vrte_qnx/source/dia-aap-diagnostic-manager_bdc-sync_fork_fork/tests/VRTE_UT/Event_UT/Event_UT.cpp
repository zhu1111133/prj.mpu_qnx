//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private   public
#include "ara/diag/internal/EventImpl.h"
#include "ara/diag/event.h"
#undef private
#include <ara/core/future.h>  // mocks
#include <ara/core/promise.h> // mocks
#include <ara/core/vector.h>  // _dep
#include <ara/core/exception.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/core_error_domain.h>
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagEventStatus.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include "ara/diag/event.h"

#include <libaradiag_flatcfg_generated.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

using ::testing::Test;
using ::testing::_;
using ::testing::DoAll;
using ::testing::DoDefault;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::ByMove;
using ::testing::Mock;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT
///    :id: Event_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * EventImpl::EventImpl( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied for the constructor but, to avoid redundancy, they were not specified since
///              they are already covered by the tests for EventImpl::getEventPtrFromFlatbuffer() and EventImpl::getEventProxyHandle().
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * EventImpl::~EventImpl()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent> EventImpl::getEventPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[ara::core::InstanceSpecifier&]
///            * Configured: test_getEventProxyHandle_monitorProcessIdentifier_nullptr
///            * NotConfigured: test_getEventPtrFromFlatbuffer_invalid_eventInstanceSpecifier
///         * Input: flatBuffer_sp[std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: test_getEventProxyHandle_monitorProcessIdentifier_nullptr
///            * nullptr: test_getEventPtrFromFlatbuffer_flatBufferPtr_nullptr
///         * Input: flatBuffer_sp->events[flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEvent*>*]
///            * Valid: test_getEventProxyHandle_monitorProcessIdentifier_nullptr
///            * nullptr: test_getEventPtrFromFlatbuffer_events_not_configured
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CRbDiagEventProxy::HandleType EventImpl::getEventProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[ara::core::InstanceSpecifier]
///            * Valid: test_constructor
///            * invalid: test_getEventProxyHandle_invalid_instance_specifier
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<ara::diag::Event::EventStatusByte> EventImpl::GetEventStatus()
///         * Input: status[ara::core::future_status]
///            * kReady: testGetEventStatus_with_SetValue
///            * kTimeout: testGetEventStatus_with_FutureTimeout
///         * Input: futureResult.HasValue()[bool]
///            * true: testGetEventStatus_with_SetValue
///            * false: testGetEventStatus_with_SetError
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<void> EventImpl::SetEventStatusChangedNotifier( std::function<void (ara::diag::Event::EventStatusByte)> f_notifier )
///         * Input: f_notifier[std::function<void (ara::diag::Event::EventStatusByte)>]
///            * Valid: testSetEventStatusChangedNotifier_with_notifier
///            * nullptr: testSetEventStatusChangedNotifier_with_nullptr
///         * Input: m_eventStatusChangedNotifier[std::function<void (ara::diag::Event::EventStatusByte)>]
///            * Valid: testSetEventStatusChangedNotifier_with_notifier
///            * nullptr: testSetEventStatusChangedNotifier_with_nullptr
///         * Input: m_eventProxy.EventStatus.SetReceiveHandler().HasValue()[bool]
///            * true: testSetEventStatusChangedNotifier_with_notifier
///            * false: testSetEventStatusChangedNotifier_SetReceiveHandler_failure
///         * Input: m_eventProxy.EventStatus.Subscribe().HasValue()[bool]
///            * true: testSetEventStatusChangedNotifier_with_notifier
///            * false: testSetEventStatusChangedNotifier_Subscribe_failure
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<std::uint32_t> EventImpl::GetDTCNumber( ara::diag::DTCFormatType f_dtcFormat )
///         * Input: f_dtcFormat[ara::diag::DTCFormatType]
///            * [0, 2]
///               * 0: testGetDTCNumber_with_invalidFormat
///               * 2: testGetDTCNumber_with_invalidFormat
///            * 1: testGetDTCNumber_with_Success
///            * [3..UCHAR_MAX]
///               * 3: testGetDTCNumber_with_invalidFormat
///         * Input: m_eventCfg[LIBARADIAGFlatBuffer::DiagnosticEvent*]
///            * Valid: testGetDTCNumber_with_Success
///            * nullptr: testGetDTCNumber_m_eventCfg_nullptr
///         * Input: dtcNumber[uint32_t]
///            * 0: testGetDTCNumber_with_InvalidDTCNumber
///            * [1..UINT_MAX]
///               * 0x123456: testGetDTCNumber_with_Success
///
///         *Test techniques rationale:*
///            * boundary testing for dtcNumber was not considered because the method does not manipulate its value (e.g. increment).
///
///      * ara::core::Result<ara::diag::Event::DebouncingState> EventImpl::GetDebouncingStatus()
///         * Input: result.HasValue()[bool]
///            * true: testGetDebouncingStatus
///            * false: testGetDebouncingStatus_error
///         * Input: fdc[int8_t]
///            * 0: testGetDebouncingStatus
///            * 127: testGetDebouncingStatus
///            * -128: testGetDebouncingStatus
///            * [1..126]
///               * 123: testGetDebouncingStatus
///            * [-1..-127]
///               * -1: testGetDebouncingStatus
///
///         *Test techniques rationale:*
///            * boundary testing for fdc was skipped because the method neither manipulates its value nor uses it to access arrays.
///
///      * ara::core::Result<bool> EventImpl::GetTestComplete()
///         * Input: result.HasValue()[bool]
///            * true: testGetTestComplete
///            * false: testGetTestComplete_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not make numerical computations that could lead to data loss.
///
///      * ara::core::Result<ara::diag::sint8_t> EventImpl::GetFaultDetectionCounter()
///         * Input: status[ara::core::future_status]
///            * kReady: testGetFaultDetectionCounter_with_field_set
///            * kTimeout: testGetFaultDetectionCounter_timeout
///         * Input: futureResult.HasValue()[bool]
///            * true: testGetFaultDetectionCounter_with_field_set
///            * false: testGetFaultDetectionCounter_with_SetError
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void EventImpl::onEventStatus()
///         * Input: eventStatusChangedNotifier[std::function<void (ara::diag::Event::EventStatusByte)>]
///            * Valid: testonEventStatus_success
///            * nullptr: testonEventStatus_function_pointer_nullptr
///         * Input: result.HasValue()[bool]
///            * true: testonEventStatus_success
///            * false: testonEventStatus_GetNewSamples_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

class Event_UT
   : public Test
{
public:
   using RbDiagEventProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::CRbDiagEventProxy;

   static bool glb_Called;

   auto getEventServiceHandle()
   {
      return RbDiagEventProxy::HandleType( ara::com::InstanceIdentifier( "1" ) );
   }

   auto getFaultDetectionFuture( int8_t val, bool setEr )
   {
      ara::core::Promise<int8_t> promise;

      if( setEr )
      {
         promise.SetError( ara::diag::DiagErrc::kGenericError );
      }
      else
      {
         promise.set_value( val );
      }

      return promise.get_future();
   }

   auto getFaultDetectionNotReadyFuture()
   {
      ara::core::Promise<int8_t> promise;

      return promise.get_future();
   }

   auto getEventStatusFuture()
   {
      ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> promise;

      promise.set_value( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed ) );

      return promise.get_future();
   }

   auto getEventStatusNotReadyFuture()
   {
      ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> promise;

      return promise.get_future();
   }

   // function called when Event changed
   static void eventStatusChangedNotifier( ara::diag::Event::EventStatusByte )
   {
      Event_UT::glb_Called = true;
   }

   virtual ~Event_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DiagnosticEvent                                            ev;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEvent*> evVec;

      LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticEventMock>();
      evVec.push_back( &ev );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticEventVec_ptr = &evVec;
      LIBARADIAGFlatBuffer::flatbuffer::String eventInstanceSpecifier( "eventInstanceSpecifier" );

      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, eventInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &eventInstanceSpecifier ) );

      EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( getEventServiceHandle() ) );

      m_obj_event_ptr = std::make_unique<ara::diag::Event>( ara::core::InstanceSpecifier( eventInstanceSpecifier.str() ) );

      ON_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) ).WillByDefault( [this](auto f, auto)
      {
         for(auto eventStatusSample : m_eventStatusSamples)
         {
            auto sample = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>(
               static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( eventStatusSample )
               );
            f( std::move( sample ) );
         }

         return ara::core::Result<size_t>{ m_eventStatusSamples.size() };
      } );
   }

   virtual void TearDown()
   {
      LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock.reset();
   }

   std::unique_ptr<ara::diag::Event>                                          m_obj_event_ptr;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock         m_proxyFactoryMock;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                       m_flatCfgFactoryMock;
   std::vector<bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus> m_eventStatusSamples {};
};

bool Event_UT::glb_Called = false;

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticEventMock> LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock = nullptr;

/// Verify that signal abort is raised when the obtained flatBufferPtr is nullptr.
///
/// Test Methods:
/// test_equi_class
TEST( EventImpl, test_getEventPtrFromFlatbuffer_flatBufferPtr_nullptr )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;

      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );

      auto event { std::make_unique<ara::diag::Event>( ara::core::InstanceSpecifier( "eventMockInstance" ) ) };
   },
      "Configuration error!" );
}

/// Verify that signal abort is raised when there is a configuration mismatch(i.e. no events are configured).
///
/// Test Methods:
/// test_equi_class
TEST( EventImpl, test_getEventPtrFromFlatbuffer_events_not_configured )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock {};
      std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticEventVec_ptr = nullptr;

      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( flatBufferPtr ) );

      auto event { std::make_unique<ara::diag::Event>( ara::core::InstanceSpecifier( "eventMockInstance" ) ) };
   },
      "Configuration error!" );
}

/// Verify that signal abort is raised when there is a configuration mismatch(i.e. eventInstanceSpecifier could not be found).
///
/// Test Methods:
/// test_equi_class
TEST( EventImpl, test_getEventPtrFromFlatbuffer_invalid_eventInstanceSpecifier )
{
   EXPECT_DEATH(
   {
      bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock flatCfgFactoryMock;
      LIBARADIAGFlatBuffer::DiagnosticEvent ev;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEvent*> evVec;

      LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticEventMock>();
      evVec.push_back( &ev );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticEventVec_ptr = &evVec;
      LIBARADIAGFlatBuffer::flatbuffer::String eventInstanceSpecifier( "eventMockInstance" );

      EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, eventInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &eventInstanceSpecifier ) );

      auto event { std::make_unique<ara::diag::Event>( ara::core::InstanceSpecifier( "eventMockInstance1" ) ) };
   },
      "Could not find the required configuration" );
}

/// Verify invalid use of instance specifier for getEventProxyHandle.
///
/// Test Methods:
/// test_equi_class
TEST_F( Event_UT, test_getEventProxyHandle_invalid_instance_specifier )
{
   EXPECT_THROW(
   {
      try{
         m_obj_event_ptr->impl->getEventProxyHandle( ara::core::InstanceSpecifier( "123/invalid/port" ) );
      }
      catch( const ara::core::Exception& e )
      {
         EXPECT_EQ( e.Error(), ara::core::CoreErrc::kInvalidMetaModelShortname );
         throw;
      }
   }, ara::core::Exception );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::test_constructor
///    :id: TS_UT_Event_UT_test_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00647, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of Event class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of event class by passing an instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that event instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as instance specifier.
///    2. Verify that an instance of its impl class is also created and can be used.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( Event_UT, test_constructor )
{
   // All the test code is already covered in the SetUp()
   EXPECT_TRUE( true );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::test_destructor
///    :id: TS_UT_Event_UT_test_destructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00646, SWS_DM_00648, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of Event class can be deleted and recreated properly.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of event class by passing an instance specifier.
///    Delete the object to test destructor and recreate to check if object is recreated properly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that event instance is deleted and holds the address of recreated instance with different instance specifiers.
///
///    Test Steps
///    ----------
///
///    1. Create instance of event with specific instance identifier
///        **Expected Result:**
///        Success.
///    2. Verify that the created instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        Success.
///    3. Verify that an instance of its impl class is also created and can be used.
///        **Expected Result:**
///        Success.
///    4. Delete the existing instance which will invoke the destructor.
///        **Expected Result:**
///        Instance deleted successfully.
///    5. Recreate new instance of event with different identifier.
///        **Expected Result:**
///        Event creation successful.
///    6. Verify that the recreated instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( Event_UT, test_destructor )
{
   m_obj_event_ptr.reset();
   EXPECT_EQ( nullptr, m_obj_event_ptr );

   LIBARADIAGFlatBuffer::DiagnosticEvent                                            ev;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEvent*> evVec;

   evVec.push_back( &ev );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticEventVec_ptr = &evVec;
   LIBARADIAGFlatBuffer::flatbuffer::String eventInstanceSpecifier( "eventInstanceSpecifier" );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, eventInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &eventInstanceSpecifier ) );

   EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( getEventServiceHandle() ) );

   m_obj_event_ptr = std::make_unique<ara::diag::Event>( ara::core::InstanceSpecifier( eventInstanceSpecifier.str() ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testDTCFormatType
///    :id: TS_UT_Event_UT_testDTCFormatType
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00642, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DTCFormatType are as per specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the enum ara::diag::DTCFormatType against the numeric value.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of ara::diag::DTCFormatType against the numeric value.
///
///    Test Steps
///    ----------
///
///    1. Verify that enum ara::diag::DTCFormatType and its numeric value are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( Event_UT, testDTCFormatType )
{
   ASSERT_EQ( static_cast<int>( ara::diag::DTCFormatType::kDTCFormatOBD ), 0 );
   ASSERT_EQ( static_cast<int>( ara::diag::DTCFormatType::kDTCFormatUDS ), 1 );
   ASSERT_EQ( static_cast<int>( ara::diag::DTCFormatType::kDTCFormatJ1939 ), 2 );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testEventStatusBit
///    :id: TS_UT_Event_UT_testEventStatusBit
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00643, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::EventStatusBit are as per specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the enum ara::diag::EventStatusBit against the numeric value.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of ara::diag::EventStatusBit against the numeric value.
///
///    Test Steps
///    ----------
///
///    1. Verify that enum ara::diag::EventStatusBit and its numeric value are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( Event_UT, testEventStatusBit )
{
   ASSERT_EQ( static_cast<int>( ara::diag::EventStatusBit::kTestFailed ), 0x01 );
   ASSERT_EQ( static_cast<int>( ara::diag::EventStatusBit::kTestFailedThisOperationCycle ), 0x02 );
   ASSERT_EQ( static_cast<int>( ara::diag::EventStatusBit::kTestNotCompletedThisOperationCycle ), 0x40 );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testDebouncingState
///    :id: TS_UT_Event_UT_testDebouncingState
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00645, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::Event::DebouncingState are as per specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the enum ara::diag::Event::DebouncingState against the numeric value.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of ara::diag::Event::DebouncingState against the numeric value.
///
///    Test Steps
///    ----------
///
///    1. Verify that enum ara::diag::Event::DebouncingState and its numeric value are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( Event_UT, testDebouncingState )
{
   ASSERT_EQ( static_cast<int>( ara::diag::Event::DebouncingState::kNeutral ), 0x00 );
   ASSERT_EQ( static_cast<int>( ara::diag::Event::DebouncingState::kTemporarilyDefective ), 0x01 );
   ASSERT_EQ( static_cast<int>( ara::diag::Event::DebouncingState::kFinallyDefective ), 0x02 );
   ASSERT_EQ( static_cast<int>( ara::diag::Event::DebouncingState::kTemporarilyHealed ), 0x04 );
   ASSERT_EQ( static_cast<int>( ara::diag::Event::DebouncingState::kFinallyHealed ), 0x08 );
}

/// Verify that call to GetNewSamples() is invoked when the function pointer is null pointer.
///
/// Test Methods:
/// test_equi_class
TEST_F( Event_UT, testonEventStatus_function_pointer_nullptr )
{
   ASSERT_EQ( m_obj_event_ptr->impl->m_eventStatusChangedNotifier, nullptr );

   // Simulate that one sample was received
   m_eventStatusSamples.push_back( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) ).WillOnce( DoDefault() );
   m_obj_event_ptr->impl->onEventStatus();
}

/// Verify that call to GetNewSamples() (error) is invoked when the function pointer is not null pointer.
///
/// Test Methods:
/// test_equi_class
TEST_F( Event_UT, testonEventStatus_GetNewSamples_error )
{
   std::function<void (ara::diag::Event::EventStatusByte)> notifier = eventStatusChangedNotifier;

   m_obj_event_ptr->impl->m_eventStatusChangedNotifier = notifier;
   auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) ).WillOnce( Return( result ) );
   m_obj_event_ptr->impl->onEventStatus();
}

/// Verify that GetNewSamples() and callback function are invoked when the function pointer is not null pointer.
///
/// Test Methods:
/// test_equi_class
TEST_F( Event_UT, testonEventStatus_success )
{
   m_obj_event_ptr->SetEventStatusChangedNotifier( eventStatusChangedNotifier );

   // Simulate that one sample was received
   m_eventStatusSamples.push_back( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) ).WillOnce( DoDefault() );
   m_obj_event_ptr->impl->onEventStatus();

   EXPECT_EQ( Event_UT::glb_Called, true );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetDebouncingStatus_error
///    :id: TS_UT_Event_UT_testGetDebouncingStatus_error
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00645, SWS_DM_00654, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDebouncingStatus() can be invoked using an instance of Event class and check for erroneous behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetDebouncingStatus() without setting FaultDetectionCounter field
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The returned error is ara::diag::DiagErrc::kGenericError.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetDebouncingStatus() can be invoked using the instance of event class.
///    2. Verify that the returned result holds the error.
///        **Expected Result:**
///        The returned result has error ara::diag::DiagErrc::kGenericError.
///@endverbatim
TEST_F( Event_UT, testGetDebouncingStatus_error )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.FaultDetectionCounter, Get() )
   .WillOnce( Return( ByMove( getFaultDetectionNotReadyFuture() ) ) );
   auto status = m_obj_event_ptr->GetDebouncingStatus();

   EXPECT_EQ( status.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetDebouncingStatus
///    :id: TS_UT_Event_UT_testGetDebouncingStatus
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00645, SWS_DM_00654, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDebouncingStatus() can be invoked using an instance of Event class.
///    Test that it returns that current debouncing state
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetDebouncingStatus() by setting FaultDetectionCounter field.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    ara::diag::Event::DebouncingState returned.
///
///    Test Steps
///    ----------
///
///    1. Set the FaultDetectionCounter filed to diffrent value.
///    2. Verify that the returned result holds ara::diag::Event::DebouncingState.
///        **Expected Result:**
///        ara::diag::Event::DebouncingState returned.
///@endverbatim
TEST_F( Event_UT, testGetDebouncingStatus )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.FaultDetectionCounter, Get() )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( 0, false ) ) ) )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( 127, false ) ) ) )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( -128, false ) ) ) )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( 123, false ) ) ) )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( -1, false ) ) ) );
   EXPECT_EQ( m_obj_event_ptr->GetDebouncingStatus().Value(), ara::diag::Event::DebouncingState::kNeutral );
   EXPECT_EQ( m_obj_event_ptr->GetDebouncingStatus().Value(), ara::diag::Event::DebouncingState::kFinallyDefective );
   EXPECT_EQ( m_obj_event_ptr->GetDebouncingStatus().Value(), ara::diag::Event::DebouncingState::kFinallyHealed );
   EXPECT_EQ( m_obj_event_ptr->GetDebouncingStatus().Value(), ara::diag::Event::DebouncingState::kTemporarilyDefective );
   EXPECT_EQ( m_obj_event_ptr->GetDebouncingStatus().Value(), ara::diag::Event::DebouncingState::kTemporarilyHealed );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetFaultDetectionCounter_with_field_set
///    :id: TS_UT_Event_UT_testGetFaultDetectionCounter_with_field_set
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00656, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetFaultDetectionCounter() can be invoked using an instance of Event class.
///    Test that call returns value set on field FaultDetectionCounter.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetFaultDetectionCounter() by setting FaultDetectionCounter field.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The value set on FaultDetectionCounter is returned.
///
///    Test Steps
///    ----------
///
///    1. Set the FaultDetectionCounter filed and invoke GetFaultDetectionCounter().
///    2. Verify that the returned result is same as the value set on FaultDetectionCounter.
///        **Expected Result:**
///        FaultDetectionCounter value returned.
///@endverbatim
TEST_F( Event_UT, testGetFaultDetectionCounter_with_field_set )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.FaultDetectionCounter, Get() )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( 0, false ) ) ) );

   auto val = m_obj_event_ptr->GetFaultDetectionCounter();

   EXPECT_EQ( val.Value(), 0 );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetFaultDetectionCounter_with_SetError
///    :id: TS_UT_Event_UT_testGetFaultDetectionCounter_with_SetError
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00656, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetFaultDetectionCounter() can be invoked using an instance of Event class and test for the erroneous behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set error on the shared state and Call GetFaultDetectionCounter().
///
///    Verification
///    ~~~~~~~~~~~~
///
///    ara::diag::DiagErrc::kGenericError is returned.
///
///    Test Steps
///    ----------
///
///    1. Set the Error on the shared state and invoke GetFaultDetectionCounter().
///    2. Verify that the returned result is Error.
///        **Expected Result:**
///        ara::diag::DiagErrc::kGenericError returned.
///@endverbatim
TEST_F( Event_UT, testGetFaultDetectionCounter_with_SetError )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.FaultDetectionCounter, Get() )
   .WillOnce( Return( ByMove( getFaultDetectionFuture( 0, true ) ) ) );

   auto val = m_obj_event_ptr->GetFaultDetectionCounter();

   EXPECT_EQ( val.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetFaultDetectionCounter_timeout
///    :id: TS_UT_Event_UT_testGetFaultDetectionCounter_timeout
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00656, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetFaultDetectionCounter() can be invoked using an instance of Event class and test for the erroneous behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetFaultDetectionCounter() using event class instance.
///    Check that ara::diag::DiagErrc::kGenericError returned as a result of timeout.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    ara::diag::DiagErrc::kGenericError is returned.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetFaultDetectionCounter().
///    2. Verify that the returned result is Error.
///        **Expected Result:**
///        ara::diag::DiagErrc::kGenericError returned.
///@endverbatim
TEST_F( Event_UT, testGetFaultDetectionCounter_timeout )
{
   ara::core::Promise<int8_t> promise;

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.FaultDetectionCounter, Get() )
   .WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto val = m_obj_event_ptr->GetFaultDetectionCounter();

   EXPECT_EQ( val.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetTestComplete_error
///    :id: TS_UT_Event_UT_testGetTestComplete_error
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00655, SWS_DM_00643, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetTestComplete() can be invoked using an instance of Event class and test for the erroneous behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetTestComplete() using event class instance.
///    Check that ara::diag::DiagErrc::kGenericError returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    ara::diag::DiagErrc::kGenericError is returned.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetTestComplete().
///    2. Verify that the returned result is Error.
///        **Expected Result:**
///        ara::diag::DiagErrc::kGenericError returned.
///@endverbatim
TEST_F( Event_UT, testGetTestComplete_error )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Get() )
   .WillOnce( Return( ByMove( getEventStatusNotReadyFuture() ) ) );
   auto result = m_obj_event_ptr->GetTestComplete();

   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetTestComplete
///    :id: TS_UT_Event_UT_testGetTestComplete
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00655, SWS_DM_00643, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetTestComplete() can be invoked using an instance of Event class and has the correct behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetTestComplete() using event class instance.
///    Check that true is returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    true is returned.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetTestComplete().
///    2. Verify that the returned result is true.
///        **Expected Result:**
///        true is returned.
///@endverbatim
TEST_F( Event_UT, testGetTestComplete )
{
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Get() )
   .WillOnce( Return( ByMove( getEventStatusFuture() ) ) );

   auto result = m_obj_event_ptr->GetTestComplete();

   EXPECT_EQ( result.Value(), true );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetEventStatus_with_SetValue
///    :id: TS_UT_Event_UT_testGetEventStatus_with_SetValue
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00649, SWS_DM_00643, SWS_DM_00644, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetEventStatus() can be invoked using an instance of Event class and when event status is updated.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetEventStatus() using event class instance.
///    Mock the promise to simulate the event status.
///    set the status value using mocked promise.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Validate that GetEventStatus() returns true and returned event status byte has the respective bit set.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetEventStatus().
///        **Expected Result:**
///        Future returned by API contains value with respective status bit set.
///    2. Verify that the returned result is true.
///        **Expected Result:**
///        true is returned.
///@endverbatim
TEST_F( Event_UT, testGetEventStatus_with_SetValue )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> promise;

   promise.set_value( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed ) );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Get() )
   .WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_obj_event_ptr->GetEventStatus();

   EXPECT_EQ( true, result.HasValue() );
   auto eventStatusByte = result.Value();
   auto isBitSet        = eventStatusByte.IsSet( ara::diag::EventStatusBit::kTestFailed );

   EXPECT_EQ( true, isBitSet );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetEventStatus_with_SetError
///    :id: TS_UT_Event_UT_testGetEventStatus_with_SetError
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00649, SWS_DM_00643, SWS_DM_00644, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetEventStatus() can be invoked using an instance of Event class and when application sets the error.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetEventStatus() using event class instance.
///    Mock the promise to simulate the event status.
///    set the error using mocked promise
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Validate that GetEventStatus() returns false and API returns kGenericError error.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetEventStatus().
///        **Expected Result:**
///        Future returned by API does not contains value.
///    2. Verify that the returned result is false.
///        **Expected Result:**
///        kGenericError is returned.
///@endverbatim
TEST_F( Event_UT, testGetEventStatus_with_SetError )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> promise;

   promise.SetError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Get() )
   .WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_obj_event_ptr->GetEventStatus();

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetEventStatus_with_FutureTimeout
///    :id: TS_UT_Event_UT_testGetEventStatus_with_FutureTimeout
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00649, SWS_DM_00643, SWS_DM_00644, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetEventStatus() can be invoked using an instance of Event class and when application sets the error.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetEventStatus() using event class instance.
///    Do not set the promise value such that timeout will happen.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Validate that GetEventStatus() returns false and API returns kGenericError error.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetEventStatus().
///        **Expected Result:**
///        Success.
///    2. Verify that the returned result is false.
///        **Expected Result:**
///        kGenericError is returned.
///@endverbatim
TEST_F( Event_UT, testGetEventStatus_with_FutureTimeout )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType> promise;

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Get() )
   .WillOnce( Return( ByMove( promise.get_future() ) ) );

   auto result = m_obj_event_ptr->GetEventStatus();

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testSetEventStatusChangedNotifier_with_nullptr
///    :id: TS_UT_Event_UT_testSetEventStatusChangedNotifier_with_nullptr
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00650, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the functionality of SetEventStatusChangedNotifier with null pointer.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetEventStatusChangedNotifier with null pointer.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that API return success.
///    Note: This API return success even if pointer is set to null with consideration that application does not want to set a notifier for EventStatusChange.
///
///    Test Steps
///    ----------
///
///    1. Invoke SetEventStatusChangedNotifier with nullptr to set notifier pointer to null
///        **Expected Result:**
///        API shall return Success.
///@endverbatim
TEST_F( Event_UT, testSetEventStatusChangedNotifier_with_nullptr )
{
   auto result = m_obj_event_ptr->SetEventStatusChangedNotifier( nullptr );

   EXPECT_EQ( true, result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testSetEventStatusChangedNotifier_with_notifier
///    :id: TS_UT_Event_UT_testSetEventStatusChangedNotifier_with_notifier
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00646, SWS_DM_00650, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the functionality of SetEventStatusChangedNotifier with Valid function pointer.
///    Test the functionality of SetEventStatusChangedNotifier to unsubscribe the notifier.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetEventStatusChangedNotifier with valid function pointer.
///    Validate if notifier is registered successfully by calling onEventStatus.
///    Call SetEventStatusChangedNotifier with null pointer to unset the notifier.
///    Validate if resetting notifier to nullptr is successful by calling onEventStatus.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that SetEventStatusChangedNotifier API return success when registered with notifier.
///    Verify that notifier is getting invoked once event status is updated.
///    Verify that SetEventStatusChangedNotifier API return success when notifier is de-registered.
///    Verify that notifier is not getting invoked once event status is updated.
///
///    Test Steps
///    ----------
///
///    1. Invoke SetEventStatusChangedNotifier with valid function pointer to set notifier
///        **Expected Result:**
///        API shall return success.
///    2. Verify that Subscribe and SetReceiveHandler is getting invoked to set the notifier.
///        **Expected Result:**
///        Notifier get registered successfully.
///    3. Verify that after calling onEventStatus, register notifier is getting invoked.
///        **Expected Result:**
///        Notifier get invoked once event status is updated.
///    4. Call SetEventStatusChangedNotifier with null pointer to unset the notifier.
///        **Expected Result:**
///        API shall return success.
///    5. Verify that UnSubscribe is getting invoked.
///        **Expected Result:**
///        Notifier get unset successfully.
///    6. As notifier is unset, Verify that after calling onEventStatus, notifier is not getting invoked.
///        **Expected Result:**
///        No notifier is invoked after event status is updated.
///@endverbatim
TEST_F( Event_UT, testSetEventStatusChangedNotifier_with_notifier )
{
   std::function<void (void)> receiveHandler;

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, SetReceiveHandler( _ ) ).Times( 2 )
   .WillRepeatedly( DoAll( ::testing::SaveArg<0>( &receiveHandler ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Subscribe( 3 ) ).Times( 1 );

   auto result = m_obj_event_ptr->SetEventStatusChangedNotifier( eventStatusChangedNotifier );

   EXPECT_EQ( true, result.HasValue() );
   ASSERT_NE( nullptr, receiveHandler );

   //Check if notifier get invoked properly
   m_eventStatusSamples.push_back( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus::kTestFailed );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) )
   .WillOnce( DoDefault() );
   Event_UT::glb_Called = false;

   // call onEventStatus
   receiveHandler();

   EXPECT_EQ( true, Event_UT::glb_Called );

   // Unsubscribe
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Unsubscribe() ).Times( 1 );

   result = m_obj_event_ptr->SetEventStatusChangedNotifier( nullptr );

   EXPECT_EQ( true, result.HasValue() );

   // validate if unset of notifier is successful
   Event_UT::glb_Called = false;
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, GetNewSamplesMock( _, _ ) ).Times( 1 );

   m_obj_event_ptr->impl->onEventStatus();
   EXPECT_EQ( false, Event_UT::glb_Called );
}

/// Verify that SetEventStatusChangedNotifier() returns an error when it fails to register a receive handler.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Event_UT, testSetEventStatusChangedNotifier_SetReceiveHandler_failure )
{
   std::function<void (void)> receiveHandler;
   auto                       result_SetReceiveHandler = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, SetReceiveHandler( _ ) )
   .WillOnce( DoAll( ::testing::SaveArg<0>( &receiveHandler ), Return( result_SetReceiveHandler ) ) );

   auto result = m_obj_event_ptr->SetEventStatusChangedNotifier( eventStatusChangedNotifier );

   EXPECT_EQ( false, result.HasValue() );
}

/// Verify that SetEventStatusChangedNotifier() returns an error when it fails to subscribe to event status changes.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Event_UT, testSetEventStatusChangedNotifier_Subscribe_failure )
{
   std::function<void (void)> receiveHandler;
   auto                       result_Subscribe = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, SetReceiveHandler( _ ) )
   .WillOnce( DoAll( ::testing::SaveArg<0>( &receiveHandler ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_obj_event_ptr->impl->m_eventProxy.EventStatus, Subscribe( 3 ) ).Times( 1 )
   .WillOnce( Return( result_Subscribe ) );

   auto result = m_obj_event_ptr->SetEventStatusChangedNotifier( eventStatusChangedNotifier );

   EXPECT_EQ( false, result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetDTCNumber_with_invalidFormat
///    :id: TS_UT_Event_UT_testGetDTCNumber_with_invalidFormat
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class, test_boundary
///    :tests: SWS_DM_00653, SWS_DM_00646, SWS_DM_00642, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDTCNumber() can be invoked using an instance of Event class and behaviour of the function with invalid parameters.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetDTCNumber() using event class instance.
///    Pass the invalid parameters to test the behaviour.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that API returns error kInvalidArgument.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetDTCNumber().
///    2. Verify that the kInvalidArgument error is returned.
///        **Expected Result:**
///        kInvalidArgument is returned.
///@endverbatim
TEST_F( Event_UT, testGetDTCNumber_with_invalidFormat )
{
   // f_dtcFormat = kDTCFormatOBD
   auto result = m_obj_event_ptr->GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatOBD );

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kInvalidArgument, result.Error() );

   // f_dtcFormat = kDTCFormatJ1939
   result = m_obj_event_ptr->GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatJ1939 );

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kInvalidArgument, result.Error() );

   // f_dtcFormat = 3U (out of range)
   result = m_obj_event_ptr->GetDTCNumber( static_cast<ara::diag::DTCFormatType>( 3U ) );

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kInvalidArgument, result.Error() );
}

/// Verify that GetDTCNumber() returns an error when event configuration pointer is nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( Event_UT, testGetDTCNumber_m_eventCfg_nullptr )
{
   m_obj_event_ptr->impl->m_eventCfg.reset();
   auto result = m_obj_event_ptr->GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatUDS );

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetDTCNumber_with_InvalidDTCNumber
///    :id: TS_UT_Event_UT_testGetDTCNumber_with_InvalidDTCNumber
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00653, SWS_DM_00646, SWS_DM_00642, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDTCNumber() can be invoked using an instance of Event class and behaviour of the function in case DTC extracted from configuration is zero (i.e. invalid DTC number).
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetDTCNumber() using event class instance.
///    Mock configuration access to simulate the error and set the invalid DTC number 0 while reading the configuration.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Invoke GetDTCNumber() and make sure that if DTC extracted from configuration is 0 then API returns kGenericError.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetDTCNumber() with kDTCFormatUDS.
///    2. Verify that the kGenericError error is returned.
///        **Expected Result:**
///        kGenericError is returned.
///@endverbatim
TEST_F( Event_UT, testGetDTCNumber_with_InvalidDTCNumber )
{
   uint32_t dtcNumber = 0;

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, udsDtcValue() ).WillOnce( Return( dtcNumber ) );

   auto result = m_obj_event_ptr->GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatUDS );

   EXPECT_EQ( false, result.HasValue() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, result.Error() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Event_UT::testGetDTCNumber_with_Success
///    :id: TS_UT_Event_UT_testGetDTCNumber_with_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00653, SWS_DM_00646, SWS_DM_00642, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDTCNumber() can be invoked using an instance of Event class and behaviour of the function in case DTC extracted from configuration is valid.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetDTCNumber() using event class instance.
///    Mock configuration access to simulate and set a valid DTC number while reading the configuration.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that configuration access is invoked and has the correct behaviour.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetDTCNumber() with kDTCFormatUDS.
///    2. Verify that a valid DTC number is returned.
///        **Expected Result:**
///        DTC number is returned.
///@endverbatim
TEST_F( Event_UT, testGetDTCNumber_with_Success )
{
   uint32_t dtcNumber = 0x123456;

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticEvent::m_DiagnosticEventMock, udsDtcValue() ).WillOnce( Return( dtcNumber ) );

   auto result = m_obj_event_ptr->GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatUDS );

   EXPECT_EQ( true, result.HasValue() );
   EXPECT_EQ( 0x123456, result.Value() );
}
