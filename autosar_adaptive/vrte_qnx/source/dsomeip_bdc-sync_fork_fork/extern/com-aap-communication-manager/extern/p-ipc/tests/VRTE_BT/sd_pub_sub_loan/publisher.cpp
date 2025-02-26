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

// clang-format off
/// @defgroup BT_SD_Pub_Sub_Loan_Publisher_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SD_Pub_Sub_Loan_Publisher
///     :id: TS_BT_SD_Pub_Sub_Loan_Publisher
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Extended Test Method Rationale**
///
///     - ReturnCode startOffer()
///         - interface testing: is applicable, tested method for the publisher to start offering services.
///
///     - inline ReturnCode send(const T& value)
///         - interface testing: is applicable, the tested methods are to verify the sending of messages from the publisher to the subscribers.
///
///     .. doxygengroup:: SD_Pub_Sub_Loan_Publisher_Test_Case
///         :project: PIPC
/// @endverbatim
// clang-format on
class SD_Pub_Sub_Loan_Publisher : public testing::Test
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

/// @addtogroup SD_Pub_Sub_Loan_Publisher_Test_Case
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The publisher starts to offer services and send loan messages to the subscriber**
///
/// **Test Steps**
///     #. Initialize a publisher.
///     #. Publisher starts to offer services.
///     #. Wait until publisher has active subscribers.
///     #. Publisher sends multiple loan messages to subscriber.
///     #. Publisher waits for all restitutions for loan messages.
///
/// **Expected Result**
///     The publisher receives the restitution for all loan messages.
/// @endverbatim
TEST_F(SD_Pub_Sub_Loan_Publisher, Subscribe_Send_Receive)
{
    // The publisher
    sd::App<LoanPublisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    while (!publisher.hasSubscribers())
    {
        usleep(100000);
    }

    PIPC_LOG_DEBUG() << "Publisher: Publishing data";
    for (size_t i = 0; i < N_MSGS; i++)
    {
        publisher.send({i});
    }

    PIPC_LOG_DEBUG() << "Publisher: Waiting for all restitutions";
    do
    {
    } while (!publisher.samplePool_.freeList_.full());
}
