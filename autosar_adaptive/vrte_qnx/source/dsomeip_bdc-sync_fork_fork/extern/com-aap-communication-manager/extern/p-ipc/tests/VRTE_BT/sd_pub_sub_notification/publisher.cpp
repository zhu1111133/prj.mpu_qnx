//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private

#include "common.hpp"

#include "gtest/gtest.h"

using namespace pub_sub;

namespace test
{
namespace sd_pub_sub_notification
{
/// @defgroup BT_SD_Pub_Sub_Notification_Publisher_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_SD_Pub_Sub_Notification_Publisher
///     :id: TS_BT_SD_Pub_Sub_Notification_Publisher
///     :status: accepted
///     :tests: SB_LIB_PIPC, SB_EXE_PIPC_DAEMON
///     :tags: test_interface
///
///     **Extended Test Method Rationale**
///
///     - ReturnCode startOffer()
///         - equivalence class testing method: not applicable, we are testing startOffer() method for a single publisher with return value(ReturnCode::kOk).
///         - interface testing: is applicable, tested method for the publisher to start offering services.
///              
///     .. doxygengroup:: BT_SD_Pub_Sub_Notification_Publisher_Test_Cases
///         :project: PIPC
/// @endverbatim
class BT_SD_Pub_Sub_Notification_Publisher : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9998);
        sd::Runtime::GetInstance("Publisher_1");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }
};

/// @addtogroup BT_SD_Pub_Sub_Notification_Publisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Publisher starts offering services to a subscriber**
///
/// **Test Steps**
///     #. Publisher registers.
///     #. Publisher starts offering.
///
/// **Expected Result:**
///     Publisher stats offering services.
/// @endverbatim
TEST_F(BT_SD_Pub_Sub_Notification_Publisher, Send_Online_Notification)
{
    sd::App<LoanPublisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};
    sd::Runtime::GetInstance().registerProvider(publisher);
    Barrier.wait();
    Barrier.wait();
    publisher.startOffer();
    Barrier.wait();
}
} // namespace sd_pub_sub_notification
} // namespace test
