#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>

using ::testing::Test;

using bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback;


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
