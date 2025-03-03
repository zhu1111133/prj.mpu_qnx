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

// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit Under Test
#define private public
#include "pipc/pub_sub/LoanSubscriber.hpp"
#undef private
#include "DataContainer.hpp"
#include "pipc/loan/SamplePool.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace ::testing;
using namespace pub_sub;

static constexpr session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/// @defgroup LoanSubscriber_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriber_UT
///     :id: TS_UT_LoanSubscriber
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanSubscriber class, therefore resulting in the following test cases:
///
///         - receiving the sample if
///             - mailbox is empty
///             - mailbox is not empty
///
///         - fetching the maxSampleCount current value
///         - constructing the object
///             - with strides
///             - with both strides and providers number
///
///
///     **Test techniques rationale**
///
///         - **equi class testing**: applicable. For some functions that are being tested, different classes are identified. See extended rationale.
///         - **boundary testing**: applicable. There are involved, for constructing the LoanSubscriber, bigger values than maximum allowed. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///         - size_t pipc::pub_sub::LoanSubscriber<T>::getSubscriptionMaxSampleCount()
///             - equi class testing: not applicable. It is a getter of the class that retrieves the underlying value that is representing the max sample count for the subscription.
///             - boundary testing: not applicable. No superior or inferior limits are tested.
///             - interface testing: applicable. The underlying internal value that is being fetched by the function is further asserted. The internal value is modified after calling subscribe.
///
///         - bool pipc::pub_sub::LoanSubscriber<T>::tryReceive(pipc::loan::LoanedSamplePtr<const T> \&ptr, pipc::utils::NoLock)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - receiving the sample if
///                     - mailbox is empty
///                     - mailbox is not empty
///
///
///               All the equi classes above are being tested in this UT.
///             - boundary testing: not applicable. No superior or inferior limits are tested.
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///         - pipc::pub_sub::LoanSubscriber<T>::LoanSubscriber(pipc::session::ProviderId providerId, pipc::rte::IRuntime \&runtime, size_t stride)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - stride{valid}
///                 - stride{invalid}
///
///  
///               In this UT, only the first equi class is being tested.
///             - boundary testing: not applicable. No superior or inferior limits are tested.
///             - interface testing: not applicable. It is just a constructor of the class, it does not return anything.
///
///         - pipc::pub_sub::LoanSubscriber<T>::LoanSubscriber(pipc::session::ProviderId providerId, pipc::rte::IRuntime \&runtime, const pipc::pub_sub::LoanSubscriberConfiguration \&subscriberConfiguration)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - subscriberConfiguration contains an allowed number of providers{\>0 and \<=*PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS*} (*PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS* is the maximum allowed value)
///                 - subscriberConfiguration contains a bigger number of providers than allowed {\>*PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS*} (*PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS* is the maximum allowed value)
///                 - subscriberConfiguration contains an invalid number of providers{\<=0}
///
///
///               In this UT, only the first 2 classes are being tested.
///             - boundary testing: applicable. In the case of the second equi class, when using a value that is bigger than maximum allowed, the maximum value is being set.
///             - interface testing: not applicable. It is just a constructor of the class, it does not return anything.
///
///        
///     .. doxygengroup:: LoanSubscriber_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanSubscriber_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::LoanedSamplePtr<const utils::Placeholder>;

    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    pub_sub::LoanSubscriber<utils::Placeholder> loanSubscriber{MyProviderId};
};

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceive with an empty mailbox.**
///
/// **Test Steps**
///     #. Initialise an empty loan sample.
///     #. Check that no sample is received due to the empty mailbox.
///
/// **Expected Result**
///     #. Expectation is that, when calling the tryReceive on a loan subscriber with an empty mailbox, the sample is not received (the method is returning false due to the empty mailbox).
///
/// @endverbatim
TEST_F(LoanSubscriber_UT, tryReceive_NoMsg)
{
    SamplePtr ptr;
    ASSERT_FALSE(loanSubscriber.tryReceive(ptr));
}

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call getSubscriptionMaxSampleCount.**
///
/// **Test Steps**
///     #. Subscribe with max sample count of 10.
///     #. Check that subscription max sample count is now set to 10.
///
/// **Expected Result**
///     #. Expectation is that, after subscribing to a loan with a certain id, that id will be the value for the subscription max sample count.
///
/// @endverbatim
TEST_F(LoanSubscriber_UT, getSubscriptionMaxSampleCount)
{
    loanSubscriber.subscribe(10U);
    ASSERT_EQ(loanSubscriber.getSubscriptionMaxSampleCount(), 10U);
}

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceive with a non empty mailbox.**
///
/// **Test Steps**
///     #. Add a loan sample to the mailbox. Expect that the operation succeeds.
///     #. Check that the tryReceive function succeeds, as the mailbox is not empty anymore at this step.
///
/// **Expected Result**
///     #. Expectation is that, when calling the tryReceive on a loan subscriber with a non empty mailbox, the sample is received (the method is returning true due to the non empty mailbox).
///
/// @endverbatim
TEST_F(LoanSubscriber_UT, tryReceive_GotMsg)
{
    SamplePtr ptr1, ptr2;
    // add a message in the mailbox
    ASSERT_EQ(loanSubscriber.getAppLayer().getMailbox().try_push(std::move(ptr1)), ReturnCode::kOk);
    ASSERT_TRUE(loanSubscriber.tryReceive(ptr2));
}

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing the constructor with stride provided.**
///
/// **Test Steps**
///     #. Call the constructor with correct values.
///
/// **Expected Result:**
///     #. Expectation is that the constructor works accordingly and creates the LoanSubscriber correctly.
///
/// @endverbatim
TEST_F(LoanSubscriber_UT, Constructor_SpecificStride)
{
    pub_sub::LoanSubscriber<utils::Placeholder> tmp{MyProviderId, rte::StandaloneRuntime::GetInstance(), 4};
}

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Testing the constructor with strides and number of providers.**
///
/// **Test Steps**
///     #. In the first case, construct the publisher configuration with size set to 4, max publisher slots set to 10 and max subscriber slots set to 10. These are valid values.
///     #. In the second case, construct the publisher configuration with size set to 4, max publisher slots set to bigger than supported, and max subscriber slots set to the maximum value that is being supported.
///
/// **Expected Result:**
///     #. Expectation is:
///         #. if all of the 3 values for configuration are valid, object is being constructed. (first case)
///         #. if at least one of the values for configuration is invalid, object is constructed but the values that are bigger than the limit (*PIPC\_MAX\_CONCURRENT\_PUBLISHER\_MSGS*), they are set to the maximum allowed limit.
///
///
/// @endverbatim
TEST_F(LoanSubscriber_UT, Constructor_CustomSampleConfig)
{
    pub_sub::LoanSubscriberConfiguration subscriberConfig{4U, 10U, 10U};
    pub_sub::LoanSubscriber<utils::Placeholder> tmp{MyProviderId,
                                                    rte::StandaloneRuntime::GetInstance(),
                                                    subscriberConfig};

    // check a configuration with no. of slots bigger than max supported
    pub_sub::LoanSubscriberConfiguration subscriberConfig2{4U,
                                                           PIPC_MAX_CONCURRENT_PUBLISHER_MSGS + 1,
                                                           PIPC_MAX_CONCURRENT_PUBLISHER_MSGS};
    pub_sub::LoanSubscriber<utils::Placeholder> tmp2{MyProviderId,
                                                     rte::StandaloneRuntime::GetInstance(),
                                                     subscriberConfig2};
}

} // namespace pub_sub_ut
} // namespace test
