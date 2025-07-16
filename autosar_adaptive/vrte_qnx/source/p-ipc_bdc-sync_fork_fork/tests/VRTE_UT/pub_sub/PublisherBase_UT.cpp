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

// Mockins
#include "mockins/pipc/pub_sub/PublisherPtmpLayer.hpp"
// Stubbing the provider should be after the stubbed PublisherPtmpLayer
#include "mockins/pipc/rte/Provider.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherBase.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/// @defgroup PublisherBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PublisherBase_UT
///     :id: TS_UT_PublisherBase
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_interface
///
///     **Test Design**
///         The purpose of this test is to verify the behavior of the PublisherBase class to provide subscription handling.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is not applicable, methods do not use different categories of input that lead to different results.
///         - **boundary testing** not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, the return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///     - bool pipc::pub\_sub::internal::PublisherBase<>::hasSubscribers()         
///         - interface testing: applicable, *hasSubscribers* is a public method of PublisherBase class and it is tested.
///
///     - void pipc::pub\_sub::internal::PublisherBase<>::registerHasSubscribersCbk(pipc::utils::Command<void \*, void (void \*, bool)> callback)         
///         - interface testing: applicable, *registerHasSubscribersCbk* is a public method of PublisherBase class and it is tested.
///
///     - void pipc::pub\_sub::internal::PublisherBase<>::unregisterHasSubscribersCbk()
///         - interface testing: applicable, *unregisterHasSubscribersCbk* is a public method of PublisherBase class and it is tested.
///
///     - void pipc::pub\_sub::internal::PublisherBase<>::startOfferSubscription()
///         - interface testing: applicable, *startOfferSubscription* is a public method of PublisherBase class and it is tested.
///
///     - void pipc::pub\_sub::internal::PublisherBase<>::stopOfferSubscription()
///         - interface testing: applicable, *stopOfferSubscription* is a public method of PublisherBase class and it is tested.
///
///     .. doxygengroup:: PublisherBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

class PublisherBase_UT : public ::testing::Test
{
public:
    /**
     * @brief Unit under test.
     */
    pub_sub::internal::PublisherBase<> publisher;
};

/// @addtogroup PublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check hasSubscribers for positive case**
///
/// **Test Steps**
///     #. Call hasSubscribers and state that the return code is true.
///
/// **Expected Result**
///     #. Expectation is that the publisher has at least one active subscriber
///
/// @endverbatim
TEST_F(PublisherBase_UT, hasSubscribers)
{
    EXPECT_CALL(publisher.getAppLayer(), hasSubscribers()).WillOnce(Return(true));
    publisher.hasSubscribers();
}

/// @addtogroup PublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check registerHasSubscribersCbk**
///
/// **Test Steps**
///     #. Verify if the registerHasSubscribersCbk is called on the publisher's app layer.
///     #. Set registerHasSubscribersCbk for publisher.
///
/// **Expected Result**
///     #. RegisterHasSubscribersCbk is called on the publisher's app layer.
///
/// @endverbatim
TEST_F(PublisherBase_UT, registerHasSubscribersCbk)
{
    EXPECT_CALL(publisher.getAppLayer(), registerHasSubscribersCbk);
    publisher.registerHasSubscribersCbk({});
}

/// @addtogroup PublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check unregisterHasSubscribersCbk**
///
/// **Test Steps**
///     #. Verify if the unregisterHasSubscribersCbk is called on the publisher's app layer.
///     #. Set unregisterHasSubscribersCbk for publisher.
///
/// **Expected Result**
///     #. UnregisterHasSubscribersCbk is called on the publisher's app layer.
///
/// @endverbatim
TEST_F(PublisherBase_UT, unregisterHasSubscribersCbk)
{
    EXPECT_CALL(publisher.getAppLayer(), unregisterHasSubscribersCbk);
    publisher.unregisterHasSubscribersCbk();
}

/// @addtogroup PublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check startOfferSubscription**
///
/// **Test Steps**
///     #. Verify if the startOfferSubscription\_ is called on the publisher's app layer.
///     #. Call startOfferSubscription for publisher.
///
/// **Expected Result**
///     #. StartOfferSubscription is called on the publisher's app layer.
///
/// @endverbatim
TEST_F(PublisherBase_UT, startOfferSubscription)
{
    EXPECT_CALL(publisher.getAppLayer(), startOfferSubscription_);
    publisher.startOfferSubscription();
}

/// @addtogroup PublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check stopOfferSubscription**
///
/// **Test Steps**
///     #. Verify if the stopOfferSubscription is called on the publisher's app layer.
///     #. Call stopOfferSubscription for publisher.
///
/// **Expected Result**
///     #. StopOfferSubscription is called on the publisher's app layer.
///
/// @endverbatim
TEST_F(PublisherBase_UT, stopOfferSubscription)
{
    EXPECT_CALL(publisher.getAppLayer(), stopOfferSubscription_);
    publisher.stopOfferSubscription();
}

} // namespace pub_sub_ut
} // namespace test
