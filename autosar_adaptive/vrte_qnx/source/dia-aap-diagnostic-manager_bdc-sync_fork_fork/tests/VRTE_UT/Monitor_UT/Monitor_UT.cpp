//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <libaradiag_flatcfg_generated.h>
#define private   public
#include <ara/diag/monitor.h>
#undef private
#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorCounterBasedDebouncing.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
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
bool                         bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall         = false;
bool                         bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::CMonitorCounterBasedDebouncingConstructorCall = false;

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitorMock> LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = nullptr;

bool glb_EmptyProcessId_Monitor_UT = false; // switch if process identifier valid or not
bool glb_Called_Monitor_UT         = false; // flag for checking if notifier called

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Monitor_UT
///    :id: Monitor_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * Monitor::Monitor( const ara::core::InstanceSpecifier& specifier, std::function<void (InitMonitorReason)> initMonitor, std::function<int8_t ( void )> getFaultDetectionCounter )
///         * Input: specifier[const ara::core::InstanceSpecifier&]
///            * Any: Monitor_Constructor
///         * Input: m_monitorCfg->counterBasedDebouncing()[const flatbuffers::Vector<flatbuffers::Offset<LIBARADIAGFlatBuffer::CounterBasedDebouncing>>*]
///            * Valid: Monitor_InternalDebouncing_Mismatch_Debouncing
///            * nullptr: Monitor_Constructor
///         * Input: initMonitor[std::function<void (InitMonitorReason)>]
///            * Valid: testInitMonitorCallBack_success
///            * nullptr: Monitor_Constructor_initMonitor_nullptr, testInitMonitorCallBack_noCallBack
///         * Input: getFaultDetectionCounter[std::function<int8_t ( void )>]
///            * Valid: Monitor_Constructor
///            * nullptr: Monitor_Constructor_Abort
///         * Input: f_reason[InitMonitorReason]
///            * kRestart: ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_true
///            * [kClear, kReenabled, kDisabled, 0x04..0xFFFFFFFF]: testInitMonitor_kDisabled
///
///         *Test techniques rationale:*
///           * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::Monitor( const ara::core::InstanceSpecifier& specifier, std::function<void (InitMonitorReason)> initMonitor, CounterBased debouncing )
///         * Input: specifier[const ara::core::InstanceSpecifier&]
///            * Any: Monitor_CounterBasedDebouncing_Constructor
///         * Input: initMonitor[std::function<void (InitMonitorReason)>]
///            * Valid: testInitMonitorCallBack_CounterBasedDebouncing_success
///            * nullptr: CntrBasedDebouncing_Monitor_Constructor_initMonitor_nullptr
///         * Input: debouncing[CounterBased]
///            * Any: Monitor_CounterBasedDebouncing_NotConfigured
///         * Input: f_reason[InitMonitorReason]
///            * kRestart: CntrBasedDebouncing_ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_true
///            * [kClear, kReenabled, kDisabled, 0x04..0xFFFFFFFF]: CntrBasedDebouncing_testInitMonitor_kDisabled
///
///         *Test techniques rationale:*
///           * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::ReportMonitorAction( MonitorAction action )
///         * Input: action[MonitorAction]
///            * kPassed: ReportMonitorAction_MonitorAction_kPassed
///            * kFailed: ReportMonitorAction_MonitorAction_kFailed
///            * kPrepassed: ReportMonitorAction_MonitorAction_kPrePassed_Success, ReportMonitorAction_MonitorAction_kPrePassed_Invalid
///            * kPrefailed: ReportMonitorAction_MonitorAction_kPrefailed_Success, ReportMonitorAction_MonitorAction_kPrefailed_Invalid
///            * kFdcThresholdReached: ReportMonitorAction_MonitorAction_kFdcThresholdReached
///            * kResetTestFailed: ReportMonitorAction_MonitorAction_kResetTestFailed
///            * kFreezeDebouncing: ReportMonitorAction_MonitorAction_kFreezeDebouncing
///            * kResetDebouncing: ReportMonitorAction_MonitorAction_kResetDebouncing
///            * [0x08..0xFFFFFFFF]: ReportMonitorAction_MonitorAction_unsupportedMonitorAction
///         * Input: impl[std::shared_ptr<bosch::vrte::dia::rb_diag_eventmanagement::CMonitor>]
///            * Valid: ReportMonitorAction_MonitorAction_kPassed
///            * nullptr: ReportMonitorAction_MonitorAction_nullptr
///         * Input: m_initMonitorCallbackFlag[bool]
///            * true: ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_true
///            * false: ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_false
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::Offer()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because it does not have any parameters.
///
///      * Monitor::StopOffer()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because it does not have any parameters.
///
///      * Monitor::Message_MonitorAction( MonitorAction action )
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied for the Message_MonitorAction but, to avoid redundancy, they were not specified since
///              they are already covered by the tests for Monitor::ReportMonitorAction.
///
///      * Monitor::getMonitorPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[const ara::core::InstanceSpecifier&]
///            * Any: test_getMonitorPtrFromFlatbuffer
///         * Input: flatBuffer_sp[std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg const>]
///            * nullptr: test_getMonitorPtrFromFlatbuffer_flatBuffer_nullptr
///            * validPtr: test_getMonitorPtrFromFlatbuffer_no_monitor_instance_specifiers
///         * Input: flatBuffer_sp->monitors()[flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*>*]
///            * nullptr: test_getMonitorPtrFromFlatbuffer_monitorsNullptr
///            * validPtr: test_getMonitorPtrFromFlatbuffer_no_monitor_instance_specifiers
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::getCounterBasedDebouncingConfig( const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitor_p )
///         * Input: f_monitor_p[const LIBARADIAGFlatBuffer::DiagnosticMonitor*]
///            * Valid: test_getCounterBasedDebouncingConfig
///            * nullptr: test_getCounterBasedDebouncingConfig_Monitor_Nullptr
///         * Input: counterBasedDebouncingVec_p[const flatbuffers::Vector<flatbuffers::Offset<LIBARADIAGFlatBuffer::CounterBasedDebouncing>>*]
///            * Valid: test_getCounterBasedDebouncingConfig
///            * nullptr: test_getCounterBasedDebouncingConfig_NotConfigured
///         * Input: counterBasedDebouncingVec_p->Get( 0U )[flatbuffers::Offset<LIBARADIAGFlatBuffer::CounterBasedDebouncing>]
///            * Valid: test_getCounterBasedDebouncingConfig
///            * nullptr: test_getCounterBasedDebouncingConfig_NullPtr_Debouncing
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::getMonitorSkeleton( const ara::core::InstanceSpecifier& f_specifier, const LIBARADIAGFlatBuffer::DiagnosticMonitor* f_monitor_p )
///         * Input: f_specifier[const ara::core::InstanceSpecifier&]
///            * Any: test_getMonitorSkeleton
///         * Input: f_monitor_p[const LIBARADIAGFlatBuffer::DiagnosticMonitor*]
///            * Valid: test_getMonitorSkeleton
///            * nullptr: test_getMonitorSkeleton_Monitor_Nullptr
///         * Input: process_identifier[ara::core::String]
///            * Valid: test_getMonitorSkeleton
///            * empty: test_getMonitorSkeleton_ProcessIdentifier_Empty
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::fillCntrBasedDebouncingParams( const CounterBased& f_counterBasedDebouncing )
///         * Input: f_counterBasedDebouncing[const CounterBased&]
///            * Any: test_fillCntrBasedDebouncingParams_fromConstructor
///         * Input: validateCntrBasedDebouncingParams()[bool]
///            * true: test_fillCntrBasedDebouncingParams_fromConstructor
///            * false: test_fillCntrBasedDebouncingParams_Invalid_Values
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::fillCntrBasedDebouncingParams( const LIBARADIAGFlatBuffer::CounterBasedDebouncing& f_counterBasedDebouncing )
///         * Input: f_counterBasedDebouncing[const LIBARADIAGFlatBuffer::CounterBasedDebouncing&]
///            * Any: test_fillCntrBasedDebouncingParams_FromFlatBuffer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * Monitor::areCntrBasedDebouncingParamsOK( const CounterBased& f_counterBasedDebouncing )
///         * Input: f_counterBasedDebouncing[const CounterBased&]
///               * f_counterBasedDebouncing.failedThreshold[int16]
///                  * [INT16_MIN..0]: test_areCntrBasedDebouncingParamsOK_failedThreshold_Invalid
///                  * [1..INT16_MAX]: test_areCntrBasedDebouncingParamsOK
///               * f_counterBasedDebouncing.passedThreshold[int16]
///                  * [INT16_MIN..-1]: test_areCntrBasedDebouncingParamsOK
///                  * [0..INT16_MAX]: test_areCntrBasedDebouncingParamsOK_passedThreshold_Invalid
///               * f_counterBasedDebouncing.passedJumpValue[int16]
///                  * [INT16_MIN..f_counterBasedDebouncing.passedThreshold-1]: test_areCntrBasedDebouncingParamsOK_passedJumpValue_Invalid
///                  * [f_counterBasedDebouncing.passedThreshold..f_counterBasedDebouncing.failedThreshold]: test_areCntrBasedDebouncingParamsOK
///                  * [f_counterBasedDebouncing.failedThreshold+1..INT16_MAX ]: test_areCntrBasedDebouncingParamsOK_passedJumpValue_Invalid
///               * f_counterBasedDebouncing.failedJumpValue[int16]
///                  * [INT16_MIN..f_counterBasedDebouncing.passedThreshold-1]: test_areCntrBasedDebouncingParamsOK_failedJumpValue_Invalid
///                  * [f_counterBasedDebouncing.passedThreshold..f_counterBasedDebouncing.failedThreshold]: test_areCntrBasedDebouncingParamsOK
///                  * [f_counterBasedDebouncing.failedThreshold+1..INT16_MAX ]: test_areCntrBasedDebouncingParamsOK_failedJumpValue_Invalid
///               * f_counterBasedDebouncing.passedStepSize[uint16]
///                  * 0: test_areCntrBasedDebouncingParamsOK_passedStepSize_Invalid
///                  * [0, UINT16_MAX]: test_areCntrBasedDebouncingParamsOK
///               * f_counterBasedDebouncing.failedStepSize[uint16]
///                  * 0: test_areCntrBasedDebouncingParamsOK_failedStepSize_Invalid
///                  * [0, UINT16_MAX]: test_areCntrBasedDebouncingParamsOK
///               * f_counterBasedDebouncing.useJumpToFailed[bool]
///                  * true: test_areCntrBasedDebouncingParamsOK_NoJumpConfigured
///                  * false: test_areCntrBasedDebouncingParamsOK
///               * f_counterBasedDebouncing.useJumpToPassed[bool]
///                  * true: test_areCntrBasedDebouncingParamsOK_NoJumpConfigured
///                  * false: test_areCntrBasedDebouncingParamsOK
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///@endverbatim

class Monitor_UT
   : public Test
{
public:
   virtual ~Monitor_UT()
   {
   }

   MOCK_METHOD1( myInitMonitoringForEvent, void (InitMonitorReason input0) );
   MOCK_METHOD0( myGetFdc, std::int8_t() );

   int8_t                                                   fdc = 0;
   ara::core::String                                        instanceSpecifier;
   std::shared_ptr<ara::diag::Monitor>                      m_Obj_Monitor_sp;
   std::shared_ptr<ara::diag::Monitor>                      m_Obj_CntrBasedMonitor_sp;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock     m_flatCfgFactoryMock;
   std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor> m_monitorFromFlatBuffer_sp { nullptr };

protected:
   bosch::vrte::exm::ExecutionClientExtMock mock_exm;

   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();

      m_monitorFromFlatBuffer_sp = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitor>();
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

      monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

      auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );

      LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );

      auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" ); // to set valid OutputGetMonitorInstance value
      auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
      EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );

      m_Obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, func_pointer2 );

      EXPECT_EQ( "get_instance_successfully", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_instanceSpecifier.ToString() );
      EXPECT_EQ( "process_identifier", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_processIdentifier );
      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall );

      LIBARADIAGFlatBuffer::CounterBasedDebouncing                                            cntrBasedDebouncingConfig;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::CounterBasedDebouncing*> cntrBasedDebouncingVec;

      cntrBasedDebouncingVec.push_back( &cntrBasedDebouncingConfig );

      ara::diag::Monitor::CounterBased cntrBasedDebouncing {
         cntrBasedDebouncing.failedThreshold = 5,
         cntrBasedDebouncing.passedThreshold = -5,
         cntrBasedDebouncing.failedStepsize  = 1U,
         cntrBasedDebouncing.passedStepsize  = 1U,
         cntrBasedDebouncing.failedJumpValue = 2,
         cntrBasedDebouncing.passedJumpValue = -2,
         cntrBasedDebouncing.useJumpToFailed = true,
         cntrBasedDebouncing.useJumpToPassed = true
      };

      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
      EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( &cntrBasedDebouncingVec ) );

      m_Obj_CntrBasedMonitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, cntrBasedDebouncing );

      EXPECT_EQ( "get_instance_successfully", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_instanceSpecifier.ToString() );
      EXPECT_EQ( "process_identifier", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton::m_processIdentifier );
      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::CMonitorCounterBasedDebouncingConstructorCall );
   }

   virtual void TearDown()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock.reset();

      m_Obj_Monitor_sp.reset();
      m_Obj_Monitor_sp = nullptr;

      m_monitorFromFlatBuffer_sp.reset();
      m_monitorFromFlatBuffer_sp = nullptr;

      m_Obj_CntrBasedMonitor_sp.reset();
      m_Obj_CntrBasedMonitor_sp = nullptr;

      bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::CMonitorInternalDebouncingConstructorCall         = false;
      bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::CMonitorCounterBasedDebouncingConstructorCall = false;
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::InitMonitorReason
///     :id: TS_UT_Monitor_UT_InitMonitorReason
///     :status: accepted
///     :tests: SWS_DM_00540, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based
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
///     :tests: SWS_DM_00541, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based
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
///     :tests: SWS_DM_00542, SWS_DM_00548, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
///     2. Verify that with the same process identifier, skeleton object is created and with that skeleton object of Internal Debouncing is created
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( Monitor_UT, Monitor_Constructor )
{
   // All the steps of constructor checks are added in setup step to avoid repetition in all test cases.
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::Monitor_CounterBasedDebouncing_Constructor
///     :id: TS_UT_Monitor_UT_Monitor_CounterBasedDebouncing_Constructor
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00549, SWS_DM_00538, SWS_DM_00621, SWS_DM_00622, SWS_DM_00623, SWS_DM_00624, SWS_DM_00625, SWS_DM_00626, SWS_DM_00627, SWS_DM_00628, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Test Design
///     -----------
///     Test counter based debouncing constructor call of ara::diag::Monitor class
///
///     Test Steps
///     ----------
///     1. Verify that GetProcessIdentifier() is invoked from execution management to get Process Identifier.
///         **Expected Result:**
///         success
///     2. Verify that with the same process identifier, skeleton object is created and with that skeleton object of Counter Based Debouncing is created
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( Monitor_UT, Monitor_CounterBasedDebouncing_Constructor )
{
   // All the steps of constructor checks are added in setup step to avoid repetition in all test cases.
}

/// Test the Internal Debouncing Monitor instance construction with mismatch debouncing algorithm
/// Verify Abort
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, Monitor_InternalDebouncing_Mismatch_Debouncing )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::CounterBasedDebouncing                                            cntrBasedDebouncingConfig;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::CounterBasedDebouncing*> cntrBasedDebouncingVec;

   cntrBasedDebouncingVec.push_back( &cntrBasedDebouncingConfig );

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );    // to set valid OutputGetMonitorInstance value
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   EXPECT_DEATH( {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
      EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( &cntrBasedDebouncingVec ) );

      auto obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, func_pointer2 );
   }, "Abort! Mismatching Debounce Algorithm in DEXT CounterBasedDebouncing and runtime InternalDebouncing" );
}

/// Test the Counter Based Debouncing Monitor instance construction without counter based debouncing values in flatbuffer
/// Test Added for coverage
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, Monitor_CounterBasedDebouncing_NotConfigured )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );    // to set valid OutputGetMonitorInstance value
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );

   ara::diag::Monitor::CounterBased cntrBasedDebouncing {
      cntrBasedDebouncing.failedThreshold = 5,
      cntrBasedDebouncing.passedThreshold = -5,
      cntrBasedDebouncing.failedStepsize  = 1U,
      cntrBasedDebouncing.passedStepsize  = 1U,
      cntrBasedDebouncing.failedJumpValue = 2,
      cntrBasedDebouncing.passedJumpValue = -2,
      cntrBasedDebouncing.useJumpToFailed = true,
      cntrBasedDebouncing.useJumpToPassed = true
   };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );

   auto obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, cntrBasedDebouncing );
}

/// Test if the Monitor instnace construction Aborts when getFaultDetectionCounter is nullptr
/// Verify that Abort is invoked
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, Monitor_Constructor_Abort )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );                 // to set valid OutputGetMonitorInstance value
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );

   EXPECT_DEATH( {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );

      std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, nullptr ); }
                 , "Abort! getFaultDetectionCounter cannot be nullptr" );
}

/// Test the Monitor instance construction when initMonitor is nullptr
/// Test Added for coverage
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, Monitor_Constructor_initMonitor_nullptr )
{
   auto                                                                               instance      = ara::core::InstanceSpecifier( "get_instance_successfully" ); // to set valid OutputGetMonitorInstance value
   auto                                                                               func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );

   m_Obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), nullptr, func_pointer2 );
}

/// Test the Counter Based Debouncing Monitor instance construction when initMonitor is nullptr
/// Test Added for coverage
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, CntrBasedDebouncing_Monitor_Constructor_initMonitor_nullptr )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );

   ara::diag::Monitor::CounterBased cntrBasedDebouncing {
      cntrBasedDebouncing.failedThreshold = 5,
      cntrBasedDebouncing.passedThreshold = -5,
      cntrBasedDebouncing.failedStepsize  = 1U,
      cntrBasedDebouncing.passedStepsize  = 1U,
      cntrBasedDebouncing.failedJumpValue = 2,
      cntrBasedDebouncing.passedJumpValue = -2,
      cntrBasedDebouncing.useJumpToFailed = true,
      cntrBasedDebouncing.useJumpToPassed = true
   };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );

   auto obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), nullptr, cntrBasedDebouncing );
}

/// Test the Monitor instance with empty Process Identifier
/// Verify that Abort is invoked
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, Monitor_Instance_With_Empty_ProcessIdentifier )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   EXPECT_DEATH(
   {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "" ) );
      std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, func_pointer2 );
   },
      "Abort! Could not get process identifier for Monitor" );
}

/// Test the Counter Based Debouncing Monitor instance with empty Process Identifier
/// Verify that Abort is invoked
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, CntrBasedDebouncing_Monitor_Instance_With_Empty_ProcessIdentifier )
{
   auto instance      = ara::core::InstanceSpecifier( "get_instance_successfully" );    // to set valid OutputGetMonitorInstance value
   auto func_pointer1 = std::bind( &Monitor_UT::myInitMonitoringForEvent, this, std::placeholders::_1 );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   ara::diag::Monitor::CounterBased cntrBasedDebouncing {
      cntrBasedDebouncing.failedThreshold = 5,
      cntrBasedDebouncing.passedThreshold = -5,
      cntrBasedDebouncing.failedStepsize  = 1U,
      cntrBasedDebouncing.passedStepsize  = 1U,
      cntrBasedDebouncing.failedJumpValue = 2,
      cntrBasedDebouncing.passedJumpValue = -2,
      cntrBasedDebouncing.useJumpToFailed = true,
      cntrBasedDebouncing.useJumpToPassed = true
   };

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   EXPECT_DEATH(
   {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "" ) );
      std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), func_pointer1, cntrBasedDebouncing );
   },
      "Abort! Could not get process identifier for Monitor" );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kPassed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_kPassed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPassed() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kPassed );
}

/// Test functionality of ReportMonitorAction on Counter Based Debouncing configured monitor in case of MonitorAction kPrepassed.
/// Verify that reportPrepassed is invoked once.
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrePassed_Success )
{
   EXPECT_CALL( *( m_Obj_CntrBasedMonitor_sp->impl ), reportPrePassed() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_CntrBasedMonitor_sp->ReportMonitorAction( MonitorAction::kPrepassed );
}

/// Test functionality of ReportMonitorAction on Internal Debouncing configured monitor in case of MonitorAction kPrepassed.
/// Verify that reportPrepassed is never invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrePassed_Invalid )
{
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPrePassed() ).Times( 0U );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kPrepassed );
}

/// Test functionality of ReportMonitorAction on Counter Based Debouncing configured monitor in case of MonitorAction kPrefailed.
/// Verify that reportPrefailed is invoked once.
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrefailed_Success )
{
   EXPECT_CALL( *( m_Obj_CntrBasedMonitor_sp->impl ), reportPreFailed() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_CntrBasedMonitor_sp->ReportMonitorAction( MonitorAction::kPrefailed );
}

/// Test functionality of ReportMonitorAction on Internal Debouncing configured monitor in case of MonitorAction kPrefailed.
/// Verify that reportPrefailed is never invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_kPrefailed_Invalid )
{
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPreFailed() ).Times( 0U );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kPrefailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFailed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFailed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFailed() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kFailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFdcThresholdReached
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFdcThresholdReached
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFdcThresholdReached() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kFdcThresholdReached );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kResetTestFailed
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kResetTestFailed
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), resetTestFailed() ).Times( 1U ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kResetTestFailed );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kFreezeDebouncing
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kFreezeDebouncing
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPassed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFailed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFdcThresholdReached() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), resetTestFailed() ).Times( 0U );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kFreezeDebouncing );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_kResetDebouncing
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_kResetDebouncing
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPassed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFailed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFdcThresholdReached() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), resetTestFailed() ).Times( 0U );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kResetDebouncing );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_unsupportedMonitorAction
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_unsupportedMonitorAction
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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

   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportPassed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFailed() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), reportFdcThresholdReached() ).Times( 0U );
   EXPECT_CALL( *( m_Obj_Monitor_sp->impl ), resetTestFailed() ).Times( 0U );
   m_Obj_Monitor_sp->ReportMonitorAction( static_cast<MonitorAction>( MONITORACTION_UNSUPPORTED ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::ReportMonitorAction_MonitorAction_nullptr
///     :id: TS_UT_Monitor_UT_ReportMonitorAction_MonitorAction_nullptr
///     :status: accepted
///     :tests: SWS_DM_00542, SWS_DM_00548, SWS_DM_00543, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   m_Obj_Monitor_sp->impl = nullptr;
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kResetTestFailed );
}

/// Test that m_initMonitorCallbackFlag remains false in case of Monitor's initMonitor is called with other reason than kRestart
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_false )
{
   EXPECT_NE( nullptr, m_Obj_Monitor_sp->impl->m_initMonitor );
   m_Obj_Monitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kResetTestFailed );

   EXPECT_EQ( false, m_Obj_Monitor_sp->m_initMonitorCallbackFlag );
}

/// Test that m_initMonitorCallbackFlag is set to true, initMonitor is called with kRestart
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_true )
{
   EXPECT_NE( nullptr, m_Obj_Monitor_sp->impl->m_initMonitor );
   m_Obj_Monitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart );
   m_Obj_Monitor_sp->ReportMonitorAction( MonitorAction::kResetTestFailed );

   EXPECT_EQ( true, m_Obj_Monitor_sp->m_initMonitorCallbackFlag );
}

/// Test that for Counter Based Devouncing Monitor m_initMonitorCallbackFlag is set to true, initMonitor is called with kRestart
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, CntrBasedDebouncing_ReportMonitorAction_MonitorAction_initMonitorCallbackFlag_true )
{
   EXPECT_NE( nullptr, m_Obj_CntrBasedMonitor_sp->impl->m_initMonitor );
   m_Obj_CntrBasedMonitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart );
   m_Obj_CntrBasedMonitor_sp->ReportMonitorAction( MonitorAction::kResetTestFailed );

   EXPECT_EQ( true, m_Obj_CntrBasedMonitor_sp->m_initMonitorCallbackFlag );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::Offer
///     :id: TS_UT_Monitor_UT_Offer
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based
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
   auto status = m_Obj_Monitor_sp->Offer();

   ASSERT_TRUE( status.HasValue() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::StopOffer
///     :id: TS_UT_Monitor_UT_StopOffer
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based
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
   m_Obj_Monitor_sp->StopOffer();
}

/// Test that initMonitor callback gets called properly
/// Verify that mock method myInitMonitoringForEvent called
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, testInitMonitorCallBack_success )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 1U );
   m_Obj_Monitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
}

/// Test that initMonitor callback gets called properly for Counter Based Debouncing monitor instance
/// Verify that mock method myInitMonitoringForEvent called
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, testInitMonitorCallBack_CounterBasedDebouncing_success )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 1U );
   m_Obj_CntrBasedMonitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
}

/// Test that initMonitor call back not called when function pointer is nullptr
/// Verify that no call to mock method myInitMonitoringForEvent happens
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, testInitMonitorCallBack_noCallBack )
{
   auto                                                                               instance = ara::core::InstanceSpecifier( "get_instance_successfully" ); // to set valid OutputGetMonitorInstance value
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );

   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );
   auto func_pointer2 = std::bind( &Monitor_UT::myGetFdc, this );

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );

   m_Obj_Monitor_sp = std::make_shared<ara::diag::Monitor>( ara::core::InstanceSpecifier( instance ), nullptr, func_pointer2 );

   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 0U );

   m_Obj_Monitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::testInitMonitor_kDisabled
///     :id: TS_UT_Monitor_UT_testInitMonitor_kDisabled
///     :status: accepted
///     :tests: SWS_DM_00540, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
   EXPECT_CALL( *this, myInitMonitoringForEvent( InitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_Monitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Monitor_UT::CntrBasedDebouncing_testInitMonitor_kDisabled
///     :id: TS_UT_Monitor_UT_CntrBasedDebouncing_testInitMonitor_kDisabled
///     :status: accepted
///     :tests: SWS_DM_00540, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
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
TEST_F( Monitor_UT, CntrBasedDebouncing_testInitMonitor_kDisabled )
{
   EXPECT_CALL( *this, myInitMonitoringForEvent( _ ) ).Times( 1U );
   m_Obj_CntrBasedMonitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear );

   EXPECT_CALL( *this, myInitMonitoringForEvent( InitMonitorReason::kDisabled ) ).Times( 1U );
   m_Obj_CntrBasedMonitor_sp->impl->m_initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled );
}

/// Test that getCounterBasedDebouncingConfig returns a pointer to counter based debouncing configuration of the specified monitor
/// Verify that the function returns the counter based debouncing configuration of the specified monitor
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getCounterBasedDebouncingConfig )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::CounterBasedDebouncing*> cntrBasedDebouncingVec;
   LIBARADIAGFlatBuffer::CounterBasedDebouncing                                            cntrBasedDebouncing;

   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( &cntrBasedDebouncingVec ) );
   cntrBasedDebouncingVec.push_back( &cntrBasedDebouncing );

   EXPECT_EQ( &cntrBasedDebouncing, &( *m_Obj_Monitor_sp->getCounterBasedDebouncingConfig( m_monitorFromFlatBuffer_sp.get() ) ) );
}

/// Test that getCounterBasedDebouncingConfig returns nullptr when the monitor is nullptr
/// Verify that nullptr is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getCounterBasedDebouncingConfig_Monitor_Nullptr )
{
   m_monitorFromFlatBuffer_sp = nullptr;
   EXPECT_EQ( nullptr, m_Obj_Monitor_sp->getCounterBasedDebouncingConfig( m_monitorFromFlatBuffer_sp.get() ) );
}

/// Test that getCounterBasedDebouncingConfig returns nullptr when the monitor is not configured with counter based debouncing
/// Verify that nullptr is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getCounterBasedDebouncingConfig_NotConfigured )
{
   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( nullptr, m_Obj_Monitor_sp->getCounterBasedDebouncingConfig( m_monitorFromFlatBuffer_sp.get() ) );
}

/// Test that getCounterBasedDebouncingConfig returns nullptr when the counter based debouncing configuration is nullptr
/// Verify that nullptr is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getCounterBasedDebouncingConfig_NullPtr_Debouncing )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::CounterBasedDebouncing*> cntrBasedDebouncingVec;

   EXPECT_CALL( *m_monitorFromFlatBuffer_sp.get(), counterBasedDebouncing() ).WillOnce( Return( &cntrBasedDebouncingVec ) );
   cntrBasedDebouncingVec.push_back( nullptr );

   EXPECT_EQ( nullptr, m_Obj_Monitor_sp->getCounterBasedDebouncingConfig( m_monitorFromFlatBuffer_sp.get() ) );
}

/// Test that fillCntrBasedDebouncingParams returns a structure filled with values of the flatbuffer given parameter
/// Verify that the returned structure is filled with the expected values
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_fillCntrBasedDebouncingParams_FromFlatBuffer )
{
   LIBARADIAGFlatBuffer::CounterBasedDebouncing debouncingParamsFromFlatBuffer;

   EXPECT_CALL( debouncingParamsFromFlatBuffer, failedThreshold() ).WillOnce( Return( 5 ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, passedThreshold() ).WillOnce( Return( -5 ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, failedStepsize() ).WillOnce( Return( 1U ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, passedStepsize() ).WillOnce( Return( 1U ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, failedJumpValue() ).WillOnce( Return( 2 ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, passedJumpValue() ).WillOnce( Return( -2 ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, useJumpToFailed() ).WillOnce( Return( true ) );
   EXPECT_CALL( debouncingParamsFromFlatBuffer, useJumpToPassed() ).WillOnce( Return( true ) );

   auto debouncingParams = m_Obj_Monitor_sp->fillCntrBasedDebouncingParams( debouncingParamsFromFlatBuffer );

   EXPECT_EQ( 5, debouncingParams.failedThreshold );
   EXPECT_EQ( -5, debouncingParams.passedThreshold );
   EXPECT_EQ( 1U, debouncingParams.failedStepsize );
   EXPECT_EQ( 1U, debouncingParams.passedStepsize );
   EXPECT_EQ( 2, debouncingParams.failedJumpValue );
   EXPECT_EQ( -2, debouncingParams.passedJumpValue );
   EXPECT_EQ( true, debouncingParams.useJumpToFailed );
   EXPECT_EQ( true, debouncingParams.useJumpToPassed );
}

/// Test that fillCntrBasedDebouncingParams returns a structure filled with values of the given parameter
/// Verify that the returned structure is filled with the expected values
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_fillCntrBasedDebouncingParams_fromConstructor )
{
   ara::diag::Monitor::CounterBased debouncingParamsDefault {
      debouncingParamsDefault.failedThreshold = 5,
      debouncingParamsDefault.passedThreshold = -5,
      debouncingParamsDefault.failedStepsize  = 1U,
      debouncingParamsDefault.passedStepsize  = 1U,
      debouncingParamsDefault.failedJumpValue = 2,
      debouncingParamsDefault.passedJumpValue = -2,
      debouncingParamsDefault.useJumpToFailed = true,
      debouncingParamsDefault.useJumpToPassed = true
   };

   auto debouncingParams = m_Obj_Monitor_sp->fillCntrBasedDebouncingParams( debouncingParamsDefault );

   EXPECT_EQ( 5, debouncingParams.failedThreshold );
   EXPECT_EQ( -5, debouncingParams.passedThreshold );
   EXPECT_EQ( 1U, debouncingParams.failedStepsize );
   EXPECT_EQ( 1U, debouncingParams.passedStepsize );
   EXPECT_EQ( 2, debouncingParams.failedJumpValue );
   EXPECT_EQ( -2, debouncingParams.passedJumpValue );
   EXPECT_EQ( true, debouncingParams.useJumpToFailed );
   EXPECT_EQ( true, debouncingParams.useJumpToPassed );
}

/// Test that fillCntrBasedDebouncingParams aborts when counter based debouncing values are invalid
/// Verify abort because failedJumpValue is beyond thresholds interval
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_fillCntrBasedDebouncingParams_Invalid_Values )
{
   ara::diag::Monitor::CounterBased debouncingParamsDefault {
      debouncingParamsDefault.failedThreshold = 5,
      debouncingParamsDefault.passedThreshold = -5,
      debouncingParamsDefault.failedStepsize  = 1U,
      debouncingParamsDefault.passedStepsize  = 1U,
      debouncingParamsDefault.failedJumpValue = 7,
      debouncingParamsDefault.passedJumpValue = -2,
      debouncingParamsDefault.useJumpToFailed = true,
      debouncingParamsDefault.useJumpToPassed = true
   };

   EXPECT_DEATH( { m_Obj_Monitor_sp->fillCntrBasedDebouncingParams( debouncingParamsDefault ); },
                 "Abort! Invalid CounterBasedDebouncing parameters received in monitor constructor!" );
}

/// Test that getMonitorSkeleton aborts when Process Identifier is empty
/// Verify abort
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorSkeleton_ProcessIdentifier_Empty )
{
   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );

   EXPECT_DEATH( {
      EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "" ) );
      m_Obj_Monitor_sp->getMonitorSkeleton( instance, nullptr ); }, _ );
}

/// Test that getMonitorSkeleton returns nullptr when monitor is nullptr
/// Verify that nullptr is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorSkeleton_Monitor_Nullptr )
{
   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );

   EXPECT_EQ( nullptr, m_Obj_Monitor_sp->getMonitorSkeleton( instance, nullptr ) );
}

/// Test that getMonitorSkeleton returns a pointer with the specified values
/// Verify that variables of the returned pointer are as expected
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorSkeleton )
{
   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );

   auto monitorSkeleton = m_Obj_Monitor_sp->getMonitorSkeleton( instance, m_monitorFromFlatBuffer_sp.get() );

   EXPECT_EQ( instance, monitorSkeleton->m_instanceSpecifier );
   EXPECT_EQ( &( *m_monitorFromFlatBuffer_sp ), &( *monitorSkeleton->m_monitor_p ) );
}

/// Test that getMonitorPtrFromFlatbuffer aborts when flatBuffer is nullptr
/// Verify abort
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorPtrFromFlatbuffer_flatBuffer_nullptr )
{
   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );

   EXPECT_DEATH( {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );

      m_Obj_Monitor_sp->getMonitorPtrFromFlatbuffer( instance );
   }, "Abort! Configuration error, no monitors" );
}

/// Test that getMonitorPtrFromFlatbuffer aborts when flatBuffer has no monitors
/// Verify abort
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorPtrFromFlatbuffer_monitorsNullptr )
{
   auto instance = ara::core::InstanceSpecifier( "get_instance_successfully" );
   auto flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatbuffer_sp->DiagnosticMonitorVec_ptr = nullptr;

   EXPECT_DEATH( {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );

      m_Obj_Monitor_sp->getMonitorPtrFromFlatbuffer( instance );
   }, "Abort! Configuration error, no monitors" );
}

/// Test that getMonitorPtrFromFlatbuffer aborts when there is no monitor configured with the designated instance specifier
/// Verify abort
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorPtrFromFlatbuffer_no_monitor_instance_specifiers )
{
   auto                                                                               instance = ara::core::InstanceSpecifier( "get_instance_successfully" );
   auto                                                                               flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );
   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "different_specifier" );

   EXPECT_DEATH( {
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );


      m_Obj_Monitor_sp->getMonitorPtrFromFlatbuffer( instance );
   }, "Abort! No monitor matching given instance specifier" );
}

/// Test that getMonitorPtrFromFlatbuffer returns the monitor from flatBuffer matching the designated instance specifier
/// Verify that the matching monitor is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_getMonitorPtrFromFlatbuffer )
{
   auto                                                                               instance = ara::core::InstanceSpecifier( "get_instance_successfully" );
   auto                                                                               flatbuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticMonitor*> monVec;

   monVec.push_back( m_monitorFromFlatBuffer_sp.get() );
   flatbuffer_sp->DiagnosticMonitorVec_ptr = &monVec;

   LIBARADIAGFlatBuffer::flatbuffer::String monitorInstanceSpecifier( "get_instance_successfully" );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatbuffer_sp ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock, monitorInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &monitorInstanceSpecifier ) );

   EXPECT_EQ( &( *m_monitorFromFlatBuffer_sp ), &( *m_Obj_Monitor_sp->getMonitorPtrFromFlatbuffer( instance ) ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns true in case of valid counter based debouncing parameters
/// Verify that true is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 2,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_TRUE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns true in case of valid counter based debouncing parameters with no jump configured
/// Verify that true is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_NoJumpConfigured )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 2,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = false,
      debouncingParams.useJumpToPassed = false
   };

   EXPECT_TRUE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid failedThreshold parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_failedThreshold_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = -5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 2,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid passedThreshold parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_passedThreshold_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = 5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 2,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid passedJumpValue parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_passedJumpValue_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 2,
      debouncingParams.passedJumpValue = -7,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid failedJumpValue parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_failedJumpValue_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 7,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid passedStepSize parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_passedStepSize_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 1U,
      debouncingParams.passedStepsize  = 0U,
      debouncingParams.failedJumpValue = 7,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}

/// Test that areCntrBasedDebouncingParamsOK returns false in case of invalid failedStepSize parameter
/// Verify that false is returned
///
/// Test Methods:
/// test_equi_class
TEST_F( Monitor_UT, test_areCntrBasedDebouncingParamsOK_failedStepSize_Invalid )
{
   ara::diag::Monitor::CounterBased debouncingParams {
      debouncingParams.failedThreshold = 5,
      debouncingParams.passedThreshold = -5,
      debouncingParams.failedStepsize  = 0U,
      debouncingParams.passedStepsize  = 1U,
      debouncingParams.failedJumpValue = 7,
      debouncingParams.passedJumpValue = -2,
      debouncingParams.useJumpToFailed = true,
      debouncingParams.useJumpToPassed = true
   };

   EXPECT_FALSE( m_Obj_Monitor_sp->areCntrBasedDebouncingParamsOK( debouncingParams ) );
}
