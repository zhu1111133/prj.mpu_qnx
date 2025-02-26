/**
 * \file       CMonitorInternalDebouncing_UT.cpp
 *
 * \brief      Contains unit tests for class CMonitorInternalDebouncing
 *
 * \details   Component Testing for CMonitorInternalDebouncing Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */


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

bool bosch::vrte::dia::rb_diag_eventmanagement::CMonitor::CMonitorConstructorCall = false;


class CMonitorInternalDebouncing_UT
   : public Test
{
public:
   virtual ~CMonitorInternalDebouncing_UT()
   {
   }

   MOCK_METHOD1( myCMonitorInternalDebouncingEvent, void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason) );
   MOCK_METHOD0( myGetFdc, int8_t() );

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing> cMonitorInternalDebauncing_pntr;
protected:
   virtual void SetUp()
   {
      auto skeleton      = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton>( "Instance_Specifier", std::move( "Process_Identifier" ) );
      auto func_pointer1 = std::bind( &CMonitorInternalDebouncing_UT::myCMonitorInternalDebouncingEvent, this, std::placeholders::_1 );
      auto func_pointer2 = std::bind( &CMonitorInternalDebouncing_UT::myGetFdc, this );

      EXPECT_CALL( *skeleton, updateEventStatus( _ ) ).Times( 1 );
      EXPECT_CALL( *skeleton, offer( _ ) ).Times( 1 );
      cMonitorInternalDebauncing_pntr = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing>( std::move( skeleton ), func_pointer1, func_pointer2 );
      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::CMonitor::CMonitorConstructorCall );
      bosch::vrte::dia::rb_diag_eventmanagement::CMonitor::CMonitorConstructorCall = false;
   }

   virtual void TearDown()
   {
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::Constructor
///     :id: TS_UT_CMonitorInternalDebouncing_UT_Constructor
///     :status: accepted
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
/// .. test_spec:: CMonitorInternalDebouncing_UT::reportFailed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_reportFailed
///     :status: accepted
///
///     Test functionality of reportFailed in case of ERbDiagMonitorAction kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Verify that reportFailed() returns the value which is returned by reportMonitorAction().
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, reportFailed )
{
   cMonitorInternalDebauncing_pntr->m_isDisabled = true;
   auto retVal = cMonitorInternalDebauncing_pntr->reportFailed();

   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored );

   cMonitorInternalDebauncing_pntr->m_isDisabled = false;
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( _ ) ).Times( 1 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kFailed ) ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   retVal = cMonitorInternalDebauncing_pntr->reportFailed();
   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::reportFdcThresholdReached
///     :id: TS_UT_CMonitorInternalDebouncing_UT_reportFdcThresholdReached
///     :status: accepted
///
///     Test functionality of reportFdcThresholdReached in case of ERbDiagMonitorAction kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Verify that reportFailed() returns the value which is returned by reportMonitorAction().
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, reportFdcThresholdReached )
{
   cMonitorInternalDebauncing_pntr->m_isDisabled = true;
   auto retVal = cMonitorInternalDebauncing_pntr->reportFdcThresholdReached();

   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored );

   cMonitorInternalDebauncing_pntr->m_isDisabled = false;
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kFdcThreshodReached ) ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   retVal = cMonitorInternalDebauncing_pntr->reportFdcThresholdReached();
   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::reportPassed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_reportPassed
///     :status: accepted
///
///     Test functionality of reportPassed in case of ERbDiagMonitorAction kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Verify that reportFailed() returns the value which is returned by reportMonitorAction().
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, reportPassed )
{
   cMonitorInternalDebauncing_pntr->m_isDisabled = true;
   auto retVal = cMonitorInternalDebauncing_pntr->reportPassed();

   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored );

   cMonitorInternalDebauncing_pntr->m_isDisabled = false;
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, updateEventStatus( _ ) ).Times( 1 );
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kPassed ) ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   retVal = cMonitorInternalDebauncing_pntr->reportPassed();
   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::resetTestFailed
///     :id: TS_UT_CMonitorInternalDebouncing_UT_resetTestFailed
///     :status: accepted
///
///     Test functionality of resetTestFailed in case of ERbDiagMonitorAction kReportIgnored.
///
///     Test Steps
///     ----------
///
///     1. Verify that reportFailed() returns the value which is returned by reportMonitorAction().
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, resetTestFailed )
{
   cMonitorInternalDebauncing_pntr->m_isDisabled = true;
   auto retVal = cMonitorInternalDebauncing_pntr->resetTestFailed();

   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored );

   cMonitorInternalDebauncing_pntr->m_isDisabled = false;
   EXPECT_CALL( *cMonitorInternalDebauncing_pntr->m_skeleton, reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction::kResetTestFailed ) ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );
   retVal = cMonitorInternalDebauncing_pntr->resetTestFailed();
   EXPECT_EQ( retVal, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CMonitorInternalDebouncing_UT::initMonitor
///     :id: TS_UT_CMonitorInternalDebouncing_UT_initMonitor
///     :status: accepted
///
///     Test functionality of initMonitor for all cases.
///
///     Test Steps
///     ----------
///
///     1. Verify that myCMonitorInternalDebouncingEvent() is invoked to delegate the EInitMonitorReason.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( CMonitorInternalDebouncing_UT, initMonitor )
{
   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason;

   f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart;
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( false, cMonitorInternalDebauncing_pntr->m_isDisabled );

   f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled;
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( true, cMonitorInternalDebauncing_pntr->m_isDisabled );

   f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear;
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( true, cMonitorInternalDebauncing_pntr->m_isDisabled );

   f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart;
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( false, cMonitorInternalDebauncing_pntr->m_isDisabled );

   f_reason = bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled;
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( false, cMonitorInternalDebauncing_pntr->m_isDisabled );

   // satisfy code coverage - test the initMonitor() function with a monitorReason that is out of bounds (not defined in the EInitMonitorReason enum)
   f_reason = static_cast<bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason>( 4U );
   EXPECT_CALL( *this, myCMonitorInternalDebouncingEvent( f_reason ) ).Times( 1 );
   cMonitorInternalDebauncing_pntr->initMonitor( f_reason );
   EXPECT_EQ( false, cMonitorInternalDebauncing_pntr->m_isDisabled );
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
