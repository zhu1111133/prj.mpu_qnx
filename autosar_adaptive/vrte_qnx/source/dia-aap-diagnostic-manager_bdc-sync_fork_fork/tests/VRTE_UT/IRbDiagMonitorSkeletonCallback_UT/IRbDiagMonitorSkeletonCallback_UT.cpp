//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>

using ::testing::Test;

using bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: IInitMonitor_UT
///    :id: IInitMonitor_UT
///    :status: accepted
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      *Test techniques rationale*:
///         * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///         * interfaces testing method is not applicable as there are no dedicated methods.
///         * there is no method that uses numeric input values, therefore boundary and equivalence testing is not applicable.
///
///@endverbatim

class IInitMonitor_UT
   : public Test
{
public:
   virtual ~IInitMonitor_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: IInitMonitor_UT::EInitMonitorReason
///     :id: TS_UT_IInitMonitor_UT_EInitMonitorReason
///     :status: accepted
///     :tests:
///
///     Test that the ara::diag::EInitMonitorReason enum values are as per specification
///
///     Test Steps
///     ----------
///
///     1. Compare the enum members with the value from the requirement
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( IInitMonitor_UT, EInitMonitorReason )
{
   ASSERT_EQ( static_cast<int>( IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear ), 0x00 );
   ASSERT_EQ( static_cast<int>( IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart ), 0x01 );
   ASSERT_EQ( static_cast<int>( IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled ), 0x02 );
   ASSERT_EQ( static_cast<int>( IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled ), 0x03 );
}
