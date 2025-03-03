//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <libaradiag_flatcfg_generated.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>
#undef private
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.h>
#include <ara/diag/monitor.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ara/core/future.h"
#include <limits.h>
#include <memory>
#include <ara/core/string.h>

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
using namespace bosch::vrte::dia::rb_diag_eventmanagement;
using EInitMonitorReason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason;


///@verbatim embed:rst:leading-slashes
///.. test_spec:: CMonitorInternalDebouncing_UT
///    :id: CMonitorInternalDebouncing_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CMonitorInternalDebouncing::CMonitorInternalDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton, CInitMonitorCallback f_init_monitor, CGetFdcCallback f_get_fault_detection_counter )
///         * Input: f_skeleton[std::unique_ptr<IRbDiagMonitorSkeleton>]
///            * nullptr: Constructor_MonitorSkeletonNullptr
///            * validPtr: Constructor
///         * Input: f_init_monitor[CInitMonitorCallback]
///            * Any: Constructor
///         * Input: f_get_fault_detection_counter[CGetFdcCallback]
///            * Any: Constructor
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CMonitorInternalDebouncing::~CMonitorInternalDebouncing()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * ERbDiagErrc CMonitorInternalDebouncing::implReportFailed()
///         * Input: m_eventStatus[ERbDiagEventStatus]
///            * kTestFailed is not set
///               * kTestNotCompletedThisOperationCycle: implReportFailed
///            * kTestFailed is set
///               * kTestFailed|kTestFailedThisOperationCycle: implReportFailed
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagErrc CMonitorInternalDebouncing::implReportFdcThresholdReached()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///      * ERbDiagErrc CMonitorInternalDebouncing::implReportPassed()
///         * Input: m_eventStatus[ERbDiagEventStatus]
///            * kTestFailed is not set
///               * 0: implReportPassed
///               * kTestFailedThisOperationCycle: implReportPassedFromFailed
///               * kTestNotCompletedThisOperationCycle: implReportPassed
///            * kTestFailed is set
///               * kTestFailed|kTestNotCompletedThisOperationCycle: implReportPassedFromFailed
///               * kTestFailed|kTestFailedThisOperationCycle: implReportPassedFromFailed
///            * kTestNotCompletedThisOperationCycle is not set
///               * 0: implReportPassed
///               * kTestFailed|kTestFailedThisOperationCycle: implReportPassedFromFailed
///               * kTestFailedThisOperationCycle: implReportPassedFromFailed
///            * kTestNotCompletedThisOperationCycle is set
///               * kTestNotCompletedThisOperationCycle: implReportPassed
///               * kTestFailed|kTestNotCompletedThisOperationCycle: implReportPassedFromFailed
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagErrc CMonitorInternalDebouncing::implResetTestFailed()
///         * Input: m_eventStatus[ERbDiagEventStatus]
///            * kTestFailed is not set
///               * kTestFailedThisOperationCycle: implResetTestFailed
///            * kTestFailed is set
///               * kTestFailed|kTestFailedThisOperationCycle: implResetTestFailed
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * DebouncingAlgorithm CMonitorInternalDebouncing::getDebouncingAlgorithm()
///         *Test techniques rationale:*
///            * the method does not have any input, it just returns, therefore equivalence classes/boundary test
///              technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorInternalDebouncing::initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
///         * Input: f_reason[EInitMonitorReason]
///            * kRestart: initMonitor_kRestart
///            * kClear: initMonitor_kClear
///            * Any other
///               * kDisabled: initMonitor_kDisabled
///
///         * Input: m_eventStatus[ERbDiagEventStatus]
///            * kTestNotCompletedThisOperationCycle is not set
///               * kTestFailed|kTestFailedThisOperationCycle: initMonitor_kRestart, initMonitor_kClear
///            * kTestNotCompletedThisOperationCycle is set
///               * kTestFailed|kTestNotCompletedThisOperationCycle: initMonitor_kRestart
///               * kTestNotCompletedThisOperationCycle: initMonitor_kClear
///            * kTestFailedThisOperationCycle is not set
///               * kTestFailed|kTestNotCompletedThisOperationCycle: initMonitor_kRestart
///            * kTestFailedThisOperationCycle is set
///               * kTestFailed|kTestFailedThisOperationCycle: initMonitor_kRestart, initMonitor_kClear
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * std::int8_t CMonitorInternalDebouncing::getFaultDetectionCounter()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///      * CMonitorInternalDebouncing::updateEventStatus( ERbDiagEventStatus f_newStatus )
///         * Input: f_newStatus[ERbDiagEventStatus]
///            * [1..2, 64]
///               * 1: reportFailed
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void CMonitorInternalDebouncing::initMonitor_kClear()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///      * void CMonitorInternalDebouncing::initMonitor_kRestart()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///@endverbatim

class CMonitorInternalDebouncing_UT
   : public Test
{
public:
   virtual ~CMonitorInternalDebouncing_UT()
   {
   }

   MOCK_METHOD1( myCMonitorInternalDebouncingEvent, void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason) );
   MOCK_METHOD0( myGetFdc, int8_t() );

   std::unique_ptr<CMonitorInternalDebouncing> cMonitorInternalDebauncing_pntr {};
   IRbDiagMonitorSkeletonCallback*             m_skeletonCallback_p { nullptr };
protected:
   virtual void SetUp()
   {
      auto monitor_sp    = std::make_shared<const LIBARADIAGFlatBuffer::DiagnosticMonitor>();
      auto skeleton      = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( ara::core::InstanceSpecifier( "Instance_Specifier" ), std::move( "Process_Identifier" ), monitor_sp.get() );
      auto func_pointer1 = std::bind( &CMonitorInternalDebouncing_UT::myCMonitorInternalDebouncingEvent, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &CMonitorInternalDebouncing_UT::myGetFdc, this );

      EXPECT_CALL( *skeleton, updateEventStatus( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ) ).Times( 1 );

      EXPECT_CALL( *skeleton, offer ).WillOnce( [&](IRbDiagMonitorSkeletonCallback& f_callback)
      {
         m_skeletonCallback_p = &f_callback;
      } );
      EXPECT_CALL( CMonitorMockHelper::getInstance(), ctor );
      cMonitorInternalDebauncing_pntr = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing>( std::move( skeleton ), func_pointer1, func_pointer2 );

      ASSERT_EQ( m_skeletonCallback_p, cMonitorInternalDebauncing_pntr.get() );
   }

   virtual void TearDown()
   {
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::Constructor
///     :id: TS_UT_CMonitorInternalDebouncing_UT_Constructor
///     :status: accepted
///     :tags: test_equi_class
///
///     Test constructor call of ara::diag::Monitor class
///
///     Test Steps
///     ----------
///
///     1. Verify that CAraComRbDiagMonitorSkeleton offer() is invoked and contructor of CMonitor is invoked.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, Constructor )
{
   // All the mentioned steps are verified in setup call and hence this is a blank test case.
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::Constructor_MonitorSkeletonNullptr
///     :id: TS_UT_CMonitorInternalDebouncing_UT_Constructor_MonitorSkeletonNullptr
///     :status: accepted
///     :tags: test_equi_class
///
///     Test constructor call of ara::diag::Monitor class
///
///     Test Steps
///     ----------
///
///     1. Verify that CAraComRbDiagMonitorSkeleton offer() is not invoked and contructor of CMonitor is invoked.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, Constructor_MonitorSkeletonNullptr )
{
   EXPECT_DEATH(
   {
      std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton> skeleton{ nullptr };
      auto func_pointer1 = std::bind( &CMonitorInternalDebouncing_UT::myCMonitorInternalDebouncingEvent, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &CMonitorInternalDebouncing_UT::myGetFdc, this );

      EXPECT_CALL( CMonitorMockHelper::getInstance(), ctor );
      cMonitorInternalDebauncing_pntr = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing>( std::move( skeleton ), func_pointer1, func_pointer2 );
   }, "Abort! MonitorSkeleton cannot be nullptr!" );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::implReportFailed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_implReportFailed
///     :status: accepted
///     :tags: test_equi_class
///
///     Test that implReportFailed() is reporting the status via the skeleton.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed()
///
///         **Expected Result:**
///         EventStatus is updated and MonitorAction is reported
///
///     2. Call implReportFailed() again
///
///         **Expected Result:**
///         EventStatus is not updated again but MonitorAction is reported again
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, implReportFailed )
{
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kFailed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );

   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );


   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kFailed ) )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::implReportFdcThresholdReached
///     :id: TS_UT_CMonitorInternalDebouncing_UT_implReportFdcThresholdReached
///     :status: accepted
///
///     Test that implReportFdcThresholdReached() is reporting the status via the skeleton.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFdcThresholdReached().
///
///         **Expected Result:**
///         MonitorAction is reported.
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, implReportFdcThresholdReached )
{
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kFdcThreshodReached ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );

   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportFdcThresholdReached(), ERbDiagErrc::kNoError );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::implReportPassed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_implReportPassed
///     :status: accepted
///     :tags: test_equi_class
///
///     Test that implReportPassed() is reporting the status via the skeleton.
///
///     Test Steps
///     ----------
///
///     1. Call implReportPassed()
///
///         **Expected Result:**
///         EventStatus is updated to 0 and MonitorAction is reported
///
///     2. Call implReportPassed() again
///
///         **Expected Result:**
///         EventStatus is not updated again but MonitorAction is reported again
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, implReportPassed )
{
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( static_cast<ERbDiagEventStatus>( 0 ) ) )
   .Times( 1 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kPassed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportPassed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kPassed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportPassed(), ERbDiagErrc::kNoError );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::implReportPassedFromFailed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_implReportPassedFromFailed
///     :status: accepted
///     :tags: test_equi_class
///
///     Test that implReportPassed() after implReportFailed() is reporting the status via the skeleton.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed() to set the EventStatus to kTestFailed.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle
///
///     1. Call initMonitor( EInitMonitorReason::kRestart ) to restart operation cycle.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestNotCompletedThisOperationCycle
///
///     1. Call implReportPassed()
///
///         **Expected Result:**
///         EventStatus is updated to 0 and MonitorAction is reported
///
///     1. Call implReportFailed()
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle and MonitorAction is reported
///
///     1. Call implReportPassed()
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailedThisOperationCycle and MonitorAction is reported
///
///     2. Call implReportPassed() again
///
///         **Expected Result:**
///         EventStatus is not updated again but MonitorAction is reported again
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, implReportPassedFromFailed )
{
   // With all those expectations we better make sure they are fulfilled in the sequence that we expect.
   ::testing::InSequence sequence;

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   ASSERT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ) );
   // Restart operation cycle
   m_skeletonCallback_p->initMonitor( EInitMonitorReason::kRestart );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( static_cast<ERbDiagEventStatus>( 0 ) ) );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kPassed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportPassed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kFailed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kPassed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportPassed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kPassed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implReportPassed(), ERbDiagErrc::kNoError );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::implResetTestFailed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_implResetTestFailed
///     :status: accepted
///     :tags: test_equi_class
///
///     Test that implResetTestFailed() is reporting the status via the skeleton.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed() to set the EventStatus to kTestFailed.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle
///
///     1. Call implResetTestFailed()
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailedThisOperationCycle and MonitorAction is reported
///
///     2. Call implResetTestFailed() again
///
///         **Expected Result:**
///         EventStatus is not updated again but MonitorAction is reported again
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, implResetTestFailed )
{
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   ASSERT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kResetTestFailed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implResetTestFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailedThisOperationCycle ) )
   .Times( 0 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( ERbDiagMonitorAction::kResetTestFailed ) )
   .WillOnce( Return( ERbDiagErrc::kNoError ) );
   EXPECT_EQ( cMonitorInternalDebauncing_pntr->implResetTestFailed(), ERbDiagErrc::kNoError );
}

/// Verify the functionality of getDebouncingAlgorithm().
TEST_F( CMonitorInternalDebouncing_UT, test_getDebouncingAlgorithm )
{
   EXPECT_EQ( DebouncingAlgorithm::INTERNAL_DEBOUNCING, cMonitorInternalDebauncing_pntr->getDebouncingAlgorithm() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::initMonitor_kRestart
///     :id: TS_UT_CMonitorInternalDebouncing_UT_initMonitor_kRestart
///     :status: accepted
///     :tags: test_equi_class
///
///     Test functionality of initMonitor for kRestart.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed() to set the EventStatus to kTestFailedThisOperationCycle.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle
///
///     1. Call initMonitor(kRestart).
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestNotCompletedThisOperationCycle and
///         initMonitor callback that was passed to constructor is called with kRestart.
///
///     1. Call initMonitor(kRestart) again.
///
///         **Expected Result:**
///         EventStatus not updated again but initMonitor callback that was passed to constructor is called with kRestart.
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, initMonitor_kRestart )
{
   // With all those expectations we better make sure they are fulfilled in the sequence that we expect.
   ::testing::InSequence sequence;

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   ASSERT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ) );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( EInitMonitorReason::kRestart ) );
   m_skeletonCallback_p->initMonitor( EInitMonitorReason::kRestart );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( EInitMonitorReason::kRestart ) );
   m_skeletonCallback_p->initMonitor( EInitMonitorReason::kRestart );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::initMonitor_kClear
///     :id: TS_UT_CMonitorInternalDebouncing_UT_initMonitor_kClear
///     :status: accepted
///     :tags: test_equi_class
///
///     Test functionality of initMonitor for kClear.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed() to set the EventStatus to kTestFailedThisOperationCycle.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle
///
///     1. Call initMonitor(kClear).
///
///         **Expected Result:**
///         EventStatus is updated to kTestNotCompletedThisOperationCycle and
///         initMonitor callback that was passed to constructor is called with kClear.
///
///     1. Call initMonitor(kClear) again.
///
///         **Expected Result:**
///         EventStatus not updated again but initMonitor callback that was passed to constructor is called with kClear.
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, initMonitor_kClear )
{
   // With all those expectations we better make sure they are fulfilled in the sequence that we expect.
   ::testing::InSequence sequence;

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   ASSERT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ) );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( EInitMonitorReason::kClear ) );
   cMonitorInternalDebauncing_pntr->initMonitor( EInitMonitorReason::kClear );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( EInitMonitorReason::kClear ) );
   cMonitorInternalDebauncing_pntr->initMonitor( EInitMonitorReason::kClear );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::initMonitor_kDisabled
///     :id: TS_UT_CMonitorInternalDebouncing_UT_initMonitor_kDisabled
///     :status: accepted
///     :tags: test_equi_class
///
///     Test functionality of initMonitor for kDisabled.
///
///     Test Steps
///     ----------
///
///     1. Call implReportFailed() to set the EventStatus to kTestFailedThisOperationCycle.
///
///         **Expected Result:**
///         EventStatus is updated to kTestFailed|kTestFailedThisOperationCycle
///
///     1. Call initMonitor(kDisabled).
///
///         **Expected Result:**
///         EventStatus not updated but initMonitor callback that was passed to constructor is called with kDisabled.
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, initMonitor_kDisabled )
{
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ) );
   ASSERT_EQ( cMonitorInternalDebauncing_pntr->implReportFailed(), ERbDiagErrc::kNoError );

   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus )
   .Times( 0 );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( EInitMonitorReason::kDisabled ) );
   cMonitorInternalDebauncing_pntr->initMonitor( EInitMonitorReason::kDisabled );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::getFaultDetectionCounter
///     :id: TS_UT_CMonitorInternalDebouncing_UT_getFaultDetectionCounter
///     :status: accepted
///
///     This function is not yet implemented and hence added test case for statement coverage
///
///     Test Steps
///     ----------
///
///     1. Validate default return value.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, getFaultDetectionCounter )
{
   EXPECT_CALL( *this, myGetFdc() ).Times( 1 ).WillOnce( Return( 0 ) );

   auto retVal = cMonitorInternalDebauncing_pntr->getFaultDetectionCounter();

   EXPECT_EQ( retVal, 0 );
}
