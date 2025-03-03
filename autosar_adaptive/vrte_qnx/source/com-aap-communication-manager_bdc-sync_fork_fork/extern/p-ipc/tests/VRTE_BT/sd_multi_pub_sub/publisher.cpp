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
#define protected public
#include "pipc/pub_sub/Publisher.hpp"
#undef protected
#undef private

#include "common.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"

/// @defgroup BT_SD_Multi_Pub_Sub_Publisher_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_SD_Multi_Pub_Sub_Publisher
///     :id: TS_BT_SD_Multi_Pub_Sub_Publisher
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - Runtime& pipc::sd::Runtime::GetInstance(const char* name)
///
///         - equivalence classes testing: applicable, identified partitions are *valid* and *invalid* values for *name*
///           parameter, *valid* values are in scope
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable *GetInstance* is a public function of the Runtime class
///
///     - ReturnCode pipc::rte::Provider::startOffer()
///
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *startOffer* is a public function of the class Provider, which is one of
///           the base classes of Publisher class
///
///     - constexpr TAppPtmpLayer& pipc::rte::Provider::getAppLayer()
///
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *getAppLayer* is a public function of the class
///           Provider, which is one of the base classes of Publisher class
///
///     - ReturnCode pipc::pub_sub::Publisher::send(const T& value)
///
///         - equivalence classes testing: applicable, sending of two values (42 and 43), as such, only partition that
///           is in scope of this BT is *valid values are sent*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *send* is a public function of the class Publisher and it is used here
///
///     .. doxygengroup:: BT_SD_Multi_Pub_Sub_Publisher_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_SD_Multi_Pub_Sub_Publisher : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("Publisher_1");
    }
};

/// @addtogroup BT_SD_Multi_Pub_Sub_Publisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe, send and receive**
///
/// **Test Steps**
///
///     #. Get current instance of publisher which has current id publisherId{12, 10, 1}
///     #. Start offering services
///     #. Wait for Subscribers
///     #. Send 42 under DATA_CONTAINER type
///     #. Send plain 42
///     #. Wait for the test to finish
///
/// **Expected Result:**
///
///     #. Publisher is able to send values to multiple subscribers
///     #. Clients are able to receive the values that the publisher sent
///
/// @endverbatim
TEST_F(BT_SD_Multi_Pub_Sub_Publisher, Subscribe_Send_Receive)
{
    // The publisher
    sd::App<pub_sub::Publisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    // wait for 5 subscribers
    while (publisher.getAppLayer().activeSubscribers_ != 0b11111)
    {
        PIPC_LOG_DEBUG() << publisher.getAppLayer().activeSubscribers_;
        usleep(100000);
    }

    PIPC_LOG_DEBUG() << "Publisher_1 Sending data";
    DATA_CONTAINER valTx{42};
    publisher.send(valTx);
    publisher.send({43});

    endTestBarrier.wait();
}
