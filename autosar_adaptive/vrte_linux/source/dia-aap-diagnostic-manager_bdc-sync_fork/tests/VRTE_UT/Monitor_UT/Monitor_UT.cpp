/**
 * \file       Monitor_UT.cpp
 *
 * \brief      Contains unit tests for class ara::diag::Monitor
 *
 * \details   Component Testing for ara::diag::Monitor Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/core/abort.h>
#include <ara/core/string.h>
#define private   public
#include <ara/diag/monitor.h>
#undef private
#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <limits.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>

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

using ara::diag::InitMonitorReason;
using ara::diag::MonitorAction;

ara::core::InstanceSpecifier bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_instanceSpecifier { ara::core::InstanceSpecifier( "dummy" ) };
ara::core::String            bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_processIdentifier {};
bool                         bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall = false;

bool glb_EmptyProcessId_Monitor_UT = false; // switch if process identifier valid or not
bool glb_Called_Monitor_UT         = false; // flag for checking if notifier called

class Monitor_UT
   : public Test
{
public:
   virtual ~Monitor_UT()
   {
   }

   MOCK_METHOD1( myInitMonitoringForEvent, void (InitMonitorReason input0) );
   MOCK_METHOD0( myGetFdc, std::int8_t() );

   int8_t                                               fdc = 0;
   ara::core::String                                    instanceSpecifier;
   std::shared_ptr<ara::diag::Monitor>                  m_Obj_Monitor_ptr;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock m_flatCfgFactoryMock;

protected:
   bosch::vrte::exm::ExecutionClientExtMock mock_exm;

   virtual void SetUp()
   {
      auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" ); // to set valid OutputGetMonitorInstance value
      auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

      //processIdentifier = "process_identifier";
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() ) );
      m_Obj_Monitor_ptr = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, func_pointer2 );
      EXPECT_EQ( "get_instance_successfully", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_instanceSpecifier );
      EXPECT_EQ( "process_identifier", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_processIdentifier );
      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall );
      bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall = false;
   }

   virtual void TearDown()
   {
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::InitMonitorReason
///     :id: TS_UT_Monitor_UT_InitMonitorReason
///     :status: accepted
///     :tests: SWS_DM_00540
///
///     Test Design
///     -----------
///     Test that the ara::diag::InitMonitorReason enum values are as per specification
///
///     Test Steps
///     ----------
///     1. Compare the enum members with the value from the requirement
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( Monitor_UT, InitMonitorReason )
{
   ASSERT_EQ( static_cast<int>( InitMonitorReason::kClear ), 0x00 );
   ASSERT_EQ( static_cast<int>( InitMonitorReason::kRestart ), 0x01 );
   ASSERT_EQ( static_cast<int>( InitMonitorReason::kReenabled ), 0x02 );
   ASSERT_EQ( static_cast<int>( InitMonitorReason::kDisabled ), 0x03 );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::MonitorAction
///     :id: TS_UT_Monitor_UT_MonitorAction
///     :status: accepted
///     :tests: SWS_DM_00541
///
///     Test Design
///     -----------
///     Test that the ara::diag::MonitorAction enum values are as per specification
///
///     Test Steps
///     ----------
///     1. Compare the enum members with the value from the requirement
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( Monitor_UT, MonitorAction )
{
   ASSERT_EQ( static_cast<int>( MonitorAction::kPassed ), 0x00 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kFailed ), 0x01 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kPrepassed ), 0x02 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kPrefailed ), 0x03 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kFdcThresholdReached ), 0x04 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kResetTestFailed ), 0x05 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kFreezeDebouncing ), 0x06 );
   ASSERT_EQ( static_cast<int>( MonitorAction::kResetDebouncing ), 0x07 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::Monitor_Constructor
///     :id: TS_UT_Monitor_UT_Monitor_Constructor
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548
///
///     Test Design
///     -----------
///     Test constructor call of ara::diag::Monitor class
///
///     Test Steps
///     ----------
///     1. Verify that GetProcessIdentifier() is invoked from execution management to get Process Identifier.
///         **Expected Result:**
///         success
///     2. Verify that with ths same process identifier, skelton object is created and with that skeleton object of Internal Debauncing is created
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( Monitor_UT, Monitor_Constructor )
{
   //All the steps of constructor checks are added in setup step to avoid repitition in all test cases.
}

/// Test if the Monitor instnace construction Aborts when getFaultDetectionCounter is nullptr
/// Verify that Abort is invoked
TEST_F( Monitor_UT, Monitor_Constructor_Abort )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );                 // to set valid OutputGetMonitorInstance value
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );

   EXPECT_DEATH( std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, nullptr ), _ );
}

/// Test the Monitor instance construction when initMonitor is nullptr
/// Test Added for coverage
TEST_F( Monitor_UT, Monitor_Constructor_initMonitor_nullptr )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );       // to set valid OutputGetMonitorInstance value
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() ) );
   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   m_Obj_Monitor_ptr = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), nullptr, func_pointer2 );
}

/// Test the Monitor instance with empty Process Identifier
/// Verify that Abort is invoked
TEST_F( Monitor_UT, Monitor_Instance_With_Empty_ProcessIdentifier )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   EXPECT_DEATH(
   {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() ) );
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "" ) );
      m_Obj_Monitor_ptr = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, func_pointer2 );
   },
      "Could not get process identifier for Monitor" );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kPassed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_kPassed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kPassed.
///
///     Test Steps
///     ----------
///     1. Verify that reportPassed is invoked once.
///         **Expected Result:**
///           Success
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPassed )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kPassed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFailed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFailed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kFailed.
///
///     Test Steps
///     ----------
///     1. Verify that reportFailed is invoked once.
///         **Expected Result:**
///         Success
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kFailed )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kFailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFdcThresholdReached
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFdcThresholdReached
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kFdcThresholdReached.
///
///     Test Steps
///     ----------
///     1. Verify that reportFdcThresholdReached is invoked once.
///         **Expected Result:**
///         Success
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kFdcThresholdReached )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kFdcThresholdReached );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kResetTestFailed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kResetTestFailed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kResetTestFailed.
///
///     Test Steps
///     ----------
///     1. Verify that resetTestFailed is invoked once.
///         **Expected Result:**
///         Success
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kResetTestFailed )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kResetTestFailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kPrepassed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kPrepassed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kPrepassed.
///
///     Test Steps
///     ----------
///     1. Verify that MonitorAction support kPrepassed for code coverage.
///         **Expected Result:**
///         reportPassed(), reportFailed(), reportFdcThresholdReached() and resetTestFailed() not invoked.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrepassed )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 0 );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kPrepassed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kPrefailed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kPrefailed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kPrefailed.
///
///     Test Steps
///     ----------
///     1. Verify that MonitorAction support kPrefailed for code coverage.
///         **Expected Result:**
///         reportPassed(), reportFailed(), reportFdcThresholdReached() and resetTestFailed() not invoked.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrefailed )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 0 );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kPrefailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFreezeDebouncing
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFreezeDebouncing
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kFreezeDebouncing.
///
///     Test Steps
///     ----------
///     1. Verify that MonitorAction support kFreezeDebouncing for code coverage.
///         **Expected Result:**
///         reportPassed(), reportFailed(), reportFdcThresholdReached() and resetTestFailed() not invoked.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kFreezeDebouncing )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 0 );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kFreezeDebouncing );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kResetDebouncing
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kResetDebouncing
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction kResetDebouncing.
///
///     Test Steps
///     ----------
///     1. Verify that MonitorAction support kResetDebouncing for code coverage.
///         **Expected Result:**
///         reportPassed(), reportFailed(), reportFdcThresholdReached() and resetTestFailed() not invoked.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kResetDebouncing )
{
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 0 );
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kResetDebouncing );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_unsupportedMonitorAction
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_unsupportedMonitorAction
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of MonitorAction which is not supported.
///
///     Test Steps
///     ----------
///     1. Verify that MonitorAction is not supported and the default switch case is invoked.
///         **Expected Result:**
///         reportPassed(), reportFailed(), reportFdcThresholdReached() and resetTestFailed() not invoked.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_unsupportedMonitorAction )
{
   constexpr std::uint8_t MONITORACTION_UNSUPPORTED { 8U };

   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportPassed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFailed() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), reportFdcThresholdReached() ).Times( 0 );
   EXPECT_CALL( *( m_Obj_Monitor_ptr->impl ), resetTestFailed() ).Times( 0 );
   m_Obj_Monitor_ptr->ReportMonitorAction( static_cast<MonitorAction>( MONITORACTION_UNSUPPORTED ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_nullptr
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_nullptr
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543
///
///     Test Design
///     -----------
///     Test functionality of ReportMonitorAction in case of impl is null pointer.
///
///     Test Steps
///     ----------
///     1. Verify that ReportMonitorAction function is called.
///         **Expected Result:**
///         Nothing.
/// @endverbatim
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_nullptr )
{
   m_Obj_Monitor_ptr->impl = nullptr;
   m_Obj_Monitor_ptr->ReportMonitorAction( MonitorAction::kResetTestFailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::Offer
///     :id: TS_UT_Monitor_UT_Offer
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089
///
///     Test Design
///     -----------
///     Test functionality of Offer is to return value.
///
///     Test Steps
///     ----------
///     1. Offer is blank and nothing to be verified as of now. Added test case for coverage purpose.
///         **Expected Result:**
///         Nothing
/// @endverbatim
TEST_F( Monitor_UT, Offer )
{
   auto status = m_Obj_Monitor_ptr->Offer();

   ASSERT_TRUE( status.HasValue() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::StopOffer
///     :id: TS_UT_Monitor_UT_StopOffer
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089
///
///     Test Design
///     -----------
///     Test functionality of StopOffer.
///
///     Test Steps
///     ----------
///     1. StopOffer is blank and nothing to be verified as of now. Added test case for coverage purpose.
///         **Expected Result:**
///         Nothing
/// @endverbatim
TEST_F( Monitor_UT, StopOffer )
{
   m_Obj_Monitor_ptr->StopOffer();
}

/// Test that initMonitor callback gets called properly
/// Verify that mock method myInitMonitoringForEvent called
TEST_F( Monitor_UT, testInitMonitorCallBack_success )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 1 );
   m_Obj_Monitor_ptr->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
}

/// Test that initMonitor call back not called when function pointer is nullptr
/// Verify that no call to mock method myInitMonitoringForEvent happens
TEST_F( Monitor_UT, testInitMonitorCallBack_noCallBack )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" ); // to set valid OutputGetMonitorInstance value
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() ) );
   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   m_Obj_Monitor_ptr = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), nullptr, func_pointer2 );

   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 0 );

   m_Obj_Monitor_ptr->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::testInitMonitor_kDisabled
///     :id: TS_UT_Monitor_UT_testInitMonitor_kDisabled
///     :status: accepted
///     :tests: SWS_DM_00540
///
///     Test Design
///     -----------
///     Test functionality of m_initMonitor.
///
///     Test Steps
///     ----------
///     1. Test that initMonitor callback gets called properly.
///         **Expected Result:**
///         Verify that mock method myInitMonitoringForEvent called
/// @endverbatim
TEST_F( Monitor_UT, testInitMonitor_kDisabled )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( InitMonitorReason::kDisabled ) ).Times( 1 );
   m_Obj_Monitor_ptr->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
}
