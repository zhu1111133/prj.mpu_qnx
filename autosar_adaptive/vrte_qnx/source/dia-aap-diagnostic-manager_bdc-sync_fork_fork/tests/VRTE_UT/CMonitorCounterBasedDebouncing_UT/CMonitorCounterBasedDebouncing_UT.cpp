//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorCounterBasedDebouncing.h>
#undef private

using ::testing::Eq;
using ::testing::Return;
using ::testing::Test;

bool bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::m_monitorInternalDebouncingConstructorCalled = false;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CMonitorCounterBasedDebouncing_UT
///    :id: CMonitorCounterBasedDebouncing_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CMonitorCounterBasedDebouncing::CMonitorCounterBasedDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton, CInitMonitorCallback f_initMonitor, CounterBasedDebouncing f_counterBasedDebouncing )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just updates some members and calls the constructors of other classes,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::reportFailed()
///         *Test techniques rationale:*
///            * the method does not have any input, it just updates some members and forwards the call to MonitorInternalDebouncing,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::reportPassed()
///         *Test techniques rationale:*
///            * the method does not have any input, it just updates some members and forwards the call to MonitorInternalDebouncing,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::resetTestFailed()
///         *Test techniques rationale:*
///            * the method does not have any input, it just updates some members and forwards the call to MonitorInternalDebouncing,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::reportPreFailed()
///         * Input: m_counter[int32_t but never greater than int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPreFailed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPreFailed_noJumpUp_lastCounterDirectionUp
///               * INT16_MAX: test_reportPreFailed_params_to_max
///         * Input: m_counterBasedParams.failedThreshold[int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPreFailed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPreFailed_thresholdPreviouslyReached
///               * INT16_MAX: test_reportPreFailed_params_to_max
///         * Input: m_counterBasedParams.useJumpToFailed[bool]
///            * true: test_reportPreFailed_noJumpUp_counterIsGreater_thresholdReached
///            * false: test_reportPreFailed_jumpUpBehavior_notConfigured
///         * Input: m_lastCounterDirection[ECounterDirection]
///            * [0, 1, 2]: test_reportPreFailed_noJumpUp_counterIsGreater_thresholdReached
///            * [3..INT8_MAX]: test_reportPreFailed_noJumpUp_wrongCounterDirection
///         * Input: m_counterBasedParams.failedJumpValue[int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPreFailed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPreFailed_jumpUp_thresholdNotReached
///               * INT16_MAX: test_reportPreFailed_params_to_max
///         * Input: m_counterBasedParams.failedStepsize[uint16_t]
///            * [0..UINT16_MAX]:
///               * [0, UINT16_MAX-1]: test_reportPreFailed_params_to_min
///               * UINT16_MAX: test_reportPreFailed_params_to_max
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::reportPrePassed()
///         * Input: m_counter[int32_t but never greater than int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPrePassed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPrePassed_noJumpDown_lastCounterDirectionDown
///               * INT16_MAX: test_reportPrePassed_params_to_max
///         * Input: m_counterBasedParams.passedThreshold[int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPrePassed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPrePassed_thresholdPreviouslyReached
///               * INT16_MAX: test_reportPrePassed_params_to_max
///         * Input: m_counterBasedParams.useJumpToPassed[bool]
///            * true: test_reportPrePassed_noJumpDown_counterIsSmaller_thresholdReached
///            * false: test_reportPrePassed_jumpDownBehavior_notConfigured
///         * Input: m_lastCounterDirection[int8_t]
///            * [0, 1, 2]: test_reportPrePassed_noJumpDown_counterIsSmaller_thresholdReached
///            * [3..INT8_MAX]: test_reportPrePassed_noJumpDown_wrongCounterDirection
///         * Input: m_counterBasedParams.passedJumpValue[int16_t]
///            * [INT16_MIN..INT16_MAX]:
///               * INT16_MIN: test_reportPrePassed_params_to_min
///               * [INT16_MIN+1...INT16_MAX-1]: test_reportPrePassed_jumpDown_thresholdNotReached
///               * INT16_MAX: test_reportPrePassed_params_to_max
///         * Input: m_counterBasedParams.passedStepsize[uint16_t]
///            * [0..UINT16_MAX]:
///               * [0, UINT16_MAX-1]: test_reportPrePassed_params_to_min
///               * UINT16_MAX: test_reportPrePassed_params_to_max
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::resetDebouncing()
///         *Test techniques rationale:*
///            * the method does not have any input, it just updates some members and returns, therefore equivalence classes/boundary test
///              technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::getDebouncingAlgorithm()
///         *Test techniques rationale:*
///            * the method does not have any input, it just returns, therefore equivalence classes/boundary test
///              technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::getFaultDetectionCounter()
///         * Input: m_counter[int32_t but never greater than int16_t]
///            * 0: test_getFaultDetectionCounter
///            * failedThreshold: test_getFaultDetectionCounter
///            * passedThreshold: test_getFaultDetectionCounter
///            * [1...failedThreshold-1]: test_getFaultDetectionCounter
///               * failedThreshold-1: test_getFaultDetectionCounter
///            * [passedThreshold+1..-1]: test_getFaultDetectionCounter
///               * passedThreshold+1: test_getFaultDetectionCounter
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CMonitorCounterBasedDebouncing::initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
///         * Input: f_reason[IRbDiagMonitorSkeletonCallback::EInitMonitorReason]
///            * [0..3]
///               * 0: test_initMonitor
///
///         *Test techniques rationale:*
///            * the method does nothing with its input, it just pass it to initMonitorInternal(), therefore boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

class CMonitorCounterBasedDebouncing_UT
   : public Test
{
public:
   MOCK_METHOD1( mock_initMonitorCallback, void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason) );

   void SetUp() override
   {
      auto initMonitor_funcPointer = std::bind( &CMonitorCounterBasedDebouncing_UT::mock_initMonitorCallback, this, std::placeholders::_1 );

      m_counterBasedDebouncing_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>( nullptr, initMonitor_funcPointer, m_debouncingParams );

      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::m_monitorInternalDebouncingConstructorCalled );

      bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing::m_monitorInternalDebouncingConstructorCalled = false;
   }

   void TearDown() override
   {
      m_counterBasedDebouncing_up.reset();
      m_counterBasedDebouncing_up = nullptr;
   }

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing m_debouncingParams {
      m_debouncingParams.failedThreshold = 5,
      m_debouncingParams.passedThreshold = -5,
      m_debouncingParams.failedStepsize  = 1,
      m_debouncingParams.passedStepsize  = 1,
      m_debouncingParams.failedJumpValue = 2,
      m_debouncingParams.passedJumpValue = -2,
      m_debouncingParams.useJumpToFailed = true,
      m_debouncingParams.useJumpToPassed = true
   };

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing> m_counterBasedDebouncing_up { nullptr };
};

/// Verify the constructor call of CMonitorCounterBasedDebouncing.
TEST_F( CMonitorCounterBasedDebouncing_UT, test_constructor )
{
   // Successfull construction of a CMonitorCounterBasedDebouncing object is already verified in setup call and hence this is a blank test case.
}

/// Verify the functionality of reportFailed().
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportFailed )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPassed().
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPassed )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of resetTestFailed().
TEST_F( CMonitorCounterBasedDebouncing_UT, test_resetTestFailed )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter              = m_debouncingParams.failedThreshold;
   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, resetTestFailed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implResetTestFailed() );
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::RESET, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPreFailed() when the debounce counter has previously reached the failed threshold.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_thresholdPreviouslyReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter = m_debouncingParams.failedThreshold;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of reportPreFailed() when the jump up behavior is not configured.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_jumpUpBehavior_notConfigured )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter + m_debouncingParams.failedStepsize };

   m_counterBasedDebouncing_up->m_counterBasedParams.useJumpToFailed = false;
   m_counterBasedDebouncing_up->m_lastCounterDirection               = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPreFailed() when the jump up behavior is not applied because last counter direction was UP.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_noJumpUp_lastCounterDirectionUp )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter + m_debouncingParams.failedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPreFailed() when the jump up behavior is not applied because the debounce counter is greater than the jumpUp value.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_noJumpUp_counterIsGreater_thresholdReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter              = m_debouncingParams.failedThreshold - m_debouncingParams.failedStepsize;
   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPreFailed() when the jump up behavior is not applied because a wrong counter direction was used.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_noJumpUp_wrongCounterDirection )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter + m_debouncingParams.failedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = static_cast<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection>( 3U );

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPreFailed() when all debouncing parameters are set to their maximum allowed value.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_params_to_max )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing debouncingParams_Max {
      m_debouncingParams.failedThreshold = INT16_MAX,
      m_debouncingParams.passedThreshold = INT16_MAX,
      m_debouncingParams.failedStepsize  = UINT16_MAX,
      m_debouncingParams.passedStepsize  = UINT16_MAX,
      m_debouncingParams.failedJumpValue = INT16_MAX,
      m_debouncingParams.passedJumpValue = INT16_MAX,
      m_debouncingParams.useJumpToFailed = true,
      m_debouncingParams.useJumpToPassed = true
   };

   m_counterBasedDebouncing_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>( nullptr, nullptr, debouncingParams_Max );

   // the debounce counter should be first initialized to 0
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored ) );

   // test - counter has reached the failed threshold - INT16_MAX
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );

   // test - threshold already at failed threshold - INT16_MAX (nothing to do)
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of reportPreFailed() when all debouncing parameters are set to their minimum allowed value.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_params_to_min )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing debouncingParams_Min {
      m_debouncingParams.failedThreshold = INT16_MIN,
      m_debouncingParams.passedThreshold = INT16_MIN,
      m_debouncingParams.failedStepsize  = 0, // UINT16_MIN
      m_debouncingParams.passedStepsize  = 0, // UINT16_MIN
      m_debouncingParams.failedJumpValue = INT16_MIN,
      m_debouncingParams.passedJumpValue = INT16_MIN,
      m_debouncingParams.useJumpToFailed = true,
      m_debouncingParams.useJumpToPassed = true
   };

   m_counterBasedDebouncing_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>( nullptr, nullptr, debouncingParams_Min );

   // the debounce counter should be first initialized to 0
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored ) );

   // test - counter has reached the failed threshold - INT16_MIN
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );

   // test - threshold already at failed threshold - INT16_MIN (nothing to do)
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );
   EXPECT_EQ( m_debouncingParams.failedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of reportPreFailed() when the jump up behavior has to be applied and the failed threshold is not reached yet.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPreFailed_jumpUp_thresholdNotReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_debouncingParams.failedJumpValue + m_debouncingParams.failedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportFailed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPreFailed() );

   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when the debounce counter has previously reached the passed threshold.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_thresholdPreviouslyReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter = m_debouncingParams.passedThreshold;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of reportPrePassed() when the jump down behavior is not configured.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_jumpDownBehavior_notConfigured )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter - m_debouncingParams.passedStepsize };

   m_counterBasedDebouncing_up->m_counterBasedParams.useJumpToPassed = false;
   m_counterBasedDebouncing_up->m_lastCounterDirection               = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when the jump down behavior is not applied because last counter direction was DOWN.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_noJumpDown_lastCounterDirectionDown )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter - m_debouncingParams.passedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when the jump down behavior is not applied because the debounce counter is smaller than the jumpDown value.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_noJumpDown_counterIsSmaller_thresholdReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter              = m_debouncingParams.passedThreshold + m_debouncingParams.passedStepsize;
   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError ) );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when the jump down behavior is not applied because a wrong counter direction was used.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_noJumpDown_wrongCounterDirection )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_counterBasedDebouncing_up->m_counter - m_debouncingParams.passedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = static_cast<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection>( 3U );

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when the jump down behavior has to be applied and the passed threshold is not reached yet.
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_jumpDown_thresholdNotReached )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   int32_t const expectedCounterValue { m_debouncingParams.passedJumpValue - m_debouncingParams.passedStepsize };

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() ).Times( 0U );

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );

   EXPECT_EQ( expectedCounterValue, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of reportPrePassed() when all debouncing parameters are set to their maximum allowed value.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_params_to_max )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing debouncingParams_Max {
      m_debouncingParams.failedThreshold = INT16_MAX,
      m_debouncingParams.passedThreshold = INT16_MAX,
      m_debouncingParams.failedStepsize  = UINT16_MAX,
      m_debouncingParams.passedStepsize  = UINT16_MAX,
      m_debouncingParams.failedJumpValue = INT16_MAX,
      m_debouncingParams.passedJumpValue = INT16_MAX,
      m_debouncingParams.useJumpToFailed = true,
      m_debouncingParams.useJumpToPassed = true
   };

   m_counterBasedDebouncing_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>( nullptr, nullptr, debouncingParams_Max );

   // the debounce counter should be first initialized to 0
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored ) );

   // test - counter has reached the passed threshold - INT16_MAX
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );

   // test - threshold already at passed threshold - INT16_MAX (nothing to do)
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of reportPrePassed() when all debouncing parameters are set to their minimum allowed value.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CMonitorCounterBasedDebouncing_UT, test_reportPrePassed_params_to_min )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   bosch::vrte::dia::rb_diag_eventmanagement::CounterBasedDebouncing debouncingParams_Min {
      m_debouncingParams.failedThreshold = INT16_MIN,
      m_debouncingParams.passedThreshold = INT16_MIN,
      m_debouncingParams.failedStepsize  = 0, // UINT16_MIN
      m_debouncingParams.passedStepsize  = 0, // UINT16_MIN
      m_debouncingParams.failedJumpValue = INT16_MIN,
      m_debouncingParams.passedJumpValue = INT16_MIN,
      m_debouncingParams.useJumpToFailed = true,
      m_debouncingParams.useJumpToPassed = true
   };

   m_counterBasedDebouncing_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing>( nullptr, nullptr, debouncingParams_Min );

   // the debounce counter should be first initialized to 0
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );

   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *m_counterBasedDebouncing_up->m_monitorInternalDebouncing_up, reportPassed() )
   .WillOnce( Return( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored ) );

   // test - counter has reached the passed threshold - INT16_MIN
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kReportIgnored, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );

   // test - threshold already at passed threshold - INT16_MIN (nothing to do)
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implReportPrePassed() );
   EXPECT_EQ( m_debouncingParams.passedThreshold, m_counterBasedDebouncing_up->m_counter );
}

/// Verify the functionality of resetDebouncing().
TEST_F( CMonitorCounterBasedDebouncing_UT, test_resetDebouncing )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   m_counterBasedDebouncing_up->m_counter              = m_debouncingParams.passedThreshold;
   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::DOWN;

   // test
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kNoError, m_counterBasedDebouncing_up->implResetDebouncing() );
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::RESET, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify the functionality of getDebouncingAlgorithm().
TEST_F( CMonitorCounterBasedDebouncing_UT, test_getDebouncingAlgorithm )
{
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::DebouncingAlgorithm::COUNTER_BASED_DEBOUNCING, m_counterBasedDebouncing_up->getDebouncingAlgorithm() );
}

/// Verify the functionality of initMonitor().
///
/// Test Methods:
/// test_equi_class
TEST_F( CMonitorCounterBasedDebouncing_UT, test_initMonitor )
{
   using bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback;

   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   IRbDiagMonitorSkeletonCallback::EInitMonitorReason monitorReason { IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear };

   m_counterBasedDebouncing_up->m_counter              = m_debouncingParams.failedThreshold;
   m_counterBasedDebouncing_up->m_lastCounterDirection = bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::UP;

   EXPECT_CALL( *this, mock_initMonitorCallback( monitorReason ) ).Times( 1U );

   // test
   m_counterBasedDebouncing_up->initMonitor( monitorReason );
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->m_counter );
   EXPECT_EQ( bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing::ECounterDirection::RESET, m_counterBasedDebouncing_up->m_lastCounterDirection );
}

/// Verify that getFaultDetectionCounter() returns the proper FDC value (within the range -128...127) according to the debounce counter.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CMonitorCounterBasedDebouncing_UT, test_getFaultDetectionCounter )
{
   ASSERT_NE( nullptr, m_counterBasedDebouncing_up );

   // set the thresholds to max limits to test the boundaries
   m_counterBasedDebouncing_up->m_counterBasedParams.failedThreshold = INT16_MAX;
   m_counterBasedDebouncing_up->m_counterBasedParams.passedThreshold = INT16_MIN;

   // debounce counter == 0
   m_counterBasedDebouncing_up->m_counter = 0;
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   // debounce counter == failed threshold
   m_counterBasedDebouncing_up->m_counter = m_counterBasedDebouncing_up->m_counterBasedParams.failedThreshold;
   EXPECT_EQ( 127, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   // debounce counter == passed threshold
   m_counterBasedDebouncing_up->m_counter = m_counterBasedDebouncing_up->m_counterBasedParams.passedThreshold;
   EXPECT_EQ( -128, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   // debounce counter > 0
   m_counterBasedDebouncing_up->m_counter = 1;
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   m_counterBasedDebouncing_up->m_counter = m_counterBasedDebouncing_up->m_counterBasedParams.failedThreshold - 1;
   EXPECT_EQ( 126, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   // debounce counter < 0
   m_counterBasedDebouncing_up->m_counter = -1;
   EXPECT_EQ( 0, m_counterBasedDebouncing_up->getFaultDetectionCounter() );

   m_counterBasedDebouncing_up->m_counter = m_counterBasedDebouncing_up->m_counterBasedParams.passedThreshold + 1;
   EXPECT_EQ( -127, m_counterBasedDebouncing_up->getFaultDetectionCounter() );
}
