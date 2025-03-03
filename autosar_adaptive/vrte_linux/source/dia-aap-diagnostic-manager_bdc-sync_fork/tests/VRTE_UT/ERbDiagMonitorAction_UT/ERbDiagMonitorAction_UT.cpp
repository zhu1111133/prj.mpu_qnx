#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>
using ::testing::Test;

using bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction;


class ERbDiagMonitorAction_UT
   : public Test
{
public:
   virtual ~ERbDiagMonitorAction_UT()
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
/// .. test_spec:: ERbDiagMonitorAction_UT::ERbDiagMonitorAction
///     :id: TS_UT_ERbDiagMonitorAction_UT_ERbDiagMonitorAction
///     :status: accepted
///     :tests:
///
///     Test that the ara::diag::ERbDiagMonitorAction enum values are as per specification
///
///     Test Steps
///     ----------
///
///     1. Compare the enum members with the value from the requirement
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( ERbDiagMonitorAction_UT, ERbDiagMonitorAction )
{
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kClearPrestore ), 0x00 );
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kFailed ), 0x01 );
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kFdcThreshodReached ), 0x02 );
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kPassed ), 0x03 );
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kPresore ), 0x04 );
   ASSERT_EQ( static_cast<int>( ERbDiagMonitorAction::kResetTestFailed ), 0x05 );
}
