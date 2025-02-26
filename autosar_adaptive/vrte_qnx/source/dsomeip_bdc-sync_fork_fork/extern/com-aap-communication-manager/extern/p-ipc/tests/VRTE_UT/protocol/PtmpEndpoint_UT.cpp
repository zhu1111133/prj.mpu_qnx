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
#include "pipc/protocol/PtmpEndpoint.hpp"
#undef private
#include "Layers.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace protocol;

class MyTransportPtmpLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        uint16_t a;
        uint16_t b;
    };

    constexpr void prepare(Header&)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const MyTransportPtmpLayer&) const
    {
        return (true);
    }

    template<size_t NLayer, typename TMsg, size_t NEndpoints, typename... TArgs>
    constexpr ReturnCode receive(PtmpEndpoint<NEndpoints, TArgs...>& endpoint, TMsg& msg, EndpointId idx)
    {
        // PIPC_LOG_DEBUG() << "In MyTransportPtmpLayer..." ;
        // Check the values set in test "Demultiplexing"
        EXPECT_EQ(idx, 0);
        EXPECT_EQ(msg.header().a, 42);
        auto ptpEndpoint = endpoint.get(idx);
        // The endpoint has been allocated before, so it should be available
        EXPECT_NE(ptpEndpoint, nullptr);
        // Sending should work through the PTP layers
        static_cast<void>(ptpEndpoint->template send<int32_t>(0));

        // For completeness also forward the message
        return protocol::Forward<NLayer>(endpoint, msg, idx);
    }
};

// clang-format off
/// @defgroup PtmpEndpoint_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PtmpEndpoint_UT
///     :id: TS_UT_PtmpEndpoint
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_interface, test_equi_class, test_boundary
///
///     - PtpEndpoint* pipc::protocol::PtmpEndpoint::allocate(EndpointId& idx)
///         - equivalence classes testing: not applicable, function modifies the given idx value to be the index of the newly allocated PtpEndpoint entry
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, *allocate* is a public function of PtmpEndpoint class and it is tested
///
///     - void pipc::protocol::PtmpEndpoint::invalidate(EndpointId idx)
///         - equivalence classes testing: not applicable, function invalidates a PtpEndpoint based on the given index
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, boundary testing is not in scope of this function
///         - interface testing: applicable, *invalidate* is a public function of PtmpEndpoint class and it is tested
///
///     - inline PtpEndpoint* pipc::protocol::PtmpEndpoint::find(PtpEndpoint& endpoint, EndpointId& idx) noexcept
///         - equivalence classes testing: applicable, different cases tested
///             - using SessionLayer
///             - using TransportLayer
///
///         - boundary testing: applicable, tested in cases mentioned above but by modifying internal values of PtpEndpoint so that finding fails in these cases: different sessionId (SessionLayer), different dstPort (Transport/Network Layer)
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *find* is a public function of the PtmpEndpoint class and it is tested
///
///     - inline ReturnCode pipc::protocol::PtmpEndpoint::receive(TMsg& msg, TArgs&&... args)
///         - equivalence classes testing: not applicable, function is used to receive a message and forward it to the next layer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *receive* is a public function of the PtmpEndpoint class and it is tested
///
///     - inline ReturnCode pipc::protocol::PtmpEndpoint::receive(TMsg&& msg, TArgs&&... args)
///         - equivalence classes testing: not applicable, function is used to receive a message using std::move() and forward it to the next layer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *receive* is a public function of the PtmpEndpoint class and it is tested
///
///     - PtpEndpoint* pipc::protocol::PtmpEndpoint::get(EndpointId idx)
///         - equivalence classes testing: applicable, *valid* and *invalid* values can be used for idx parameter, only *valid* values are in scope
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *get* is a public function of the PtmpEndpoint class and it is tested
///
///     - std::array<PtpEndpointEntry, NEndpoints>& pipc::protocol::PtmpEndpoint::getEndpointEntries()
///         - equivalence classes testing: not applicable, function return an array of the stored PtpEndpoint entries in the current PtmpEndpoint
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getEndpointEntries* is a public function of the PtmpEndpoint class and it is tested
///
///     - size_t pipc::protocol::PtmpEndpoint::getValidEndpoints()
///         - equivalence classes testing: not applicable, function returns the number of valid PtpEndpoint entries stored in the current PtmpEndpoint
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getValidEndpoints* is a public function of the PtmpEndpoint class and it is tested
///
///     .. doxygengroup:: PtmpEndpoint_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class PtmpEndpoint_UT : public testing::Test
{
public:
    using PtmpEndpoint = protocol::PtmpEndpoint<2U,
                                                NetworkLayer,
                                                TransportLayer,
                                                UserLayer,
                                                DefaultLayer,
                                                DefaultLayer,
                                                MyTransportPtmpLayer,
                                                DefaultLayer,
                                                DefaultLayer>;

    /** @brief Unit under test. */
    PtmpEndpoint ptmpEndpoint;
};

// clang-format off
/// @addtogroup PtmpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Allocate and deallocate test**
///
/// **Test Steps**
///     #. Declare EndpointId idx
///     #. Try to allocate first endpoint, expect the allocation was successful and idx is 0
///     #. Try to allocate second endpoint, expect the allocation was successful and idx is 1
///     #. Try to allocate third endpoint, expect the allocation was not successful because the PtmpEndpoint used in
///        constructor of the test only allows a maximum of 2 endpoints to be allocated
///     #. Invalidate first endpoint
///     #. Try to allocate a new endpoint, expect the the allocation was successful and the idx was reused and for this endpoint is 0
///
/// **Expected Result**
///     #. Test passes and the ptmpEndpoint works as described in test steps above
///
/// @endverbatim
// clang-format on
TEST_F(PtmpEndpoint_UT, Allocate_Deallocate)
{
    // Allocate a new entry
    EndpointId idx;
    auto endpoint = ptmpEndpoint.allocate(idx);
    ASSERT_TRUE(endpoint);
    ASSERT_EQ(idx, 0);

    // Allocate another entry
    auto endpoint2 = ptmpEndpoint.allocate(idx);
    ASSERT_TRUE(endpoint2);
    ASSERT_EQ(idx, 1);
    ASSERT_NE(endpoint, endpoint2);

    // Allocating a third one should fail
    auto endpoint3 = ptmpEndpoint.allocate(idx);
    ASSERT_FALSE(endpoint3);

    // Deallocate the first entry
    ptmpEndpoint.invalidate(0);

    // Allocate something again and make sure the first entry is re-used
    endpoint = ptmpEndpoint.allocate(idx);
    ASSERT_TRUE(endpoint);
    ASSERT_EQ(idx, 0);
}

// clang-format off
/// @addtogroup PtmpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: correct find**
///
/// **Test Steps**
///     #. Declare PtpEndpoint *ep*
///     #. Set *ep* socket fd to 1
///     #. Set *ep* dstPort to 42, srcPort to 43 and sessionId to 3
///     #. Allocate an endpoint
///     #. Set the allocated endpoint to point to *ep*
///     #. Change *ep* session id to 5
///     #. Find *ep* in ptmpEndpoint using TransportLayer declared in ut constructor and save the idx
///     #. Assert that the index returned from the find is the same one used when allocating
///     #. Find *ep* in ptmpEndpoint using SessionLayer declared in ut constructor, expect the finding fails because of the change of session id
///     #. Change *ep* dstPort to 43
///     #. Find *ep* in ptmpEndpoint using TransportLayer declared in ut constructor, expect the finding fails because of the change of dstPort
///
/// **Expected Result**
///     #. Test passes and the ptmpEndpoint works as described in test steps above
///
/// @endverbatim
// clang-format on
TEST_F(PtmpEndpoint_UT, Find)
{
    // Create some endpoint with meaningful data
    PtmpEndpoint::PtpEndpoint ep;
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().socket_    = 1;
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort_ = 42;
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort_ = 43;
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_ = 3;

    // Allocate a new entry and assign something to it
    EndpointId idx;
    auto endpoint = ptmpEndpoint.allocate(idx);
    ASSERT_TRUE(endpoint);
    ASSERT_EQ(idx, 0);
    *endpoint = ep;

    // Now change the SessionId
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_ = 5;

    // Finding out shall work and return the index
    ASSERT_TRUE(ptmpEndpoint.template find<static_cast<size_t>(protocol::LayerType::kTransport)>(ep, idx));
    ASSERT_EQ(idx, 0);
    // Finding something including the SessionId shall fail, as it
    // wasn't set
    ASSERT_FALSE(ptmpEndpoint.template find<static_cast<size_t>(protocol::LayerType::kSession)>(ep, idx));

    // Finding something with a different port shall also fail
    ep.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort_ = 43;
    ASSERT_FALSE(ptmpEndpoint.template find<static_cast<size_t>(protocol::LayerType::kTransport)>(ep, idx));
}

/// @addtogroup PtmpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Demultiplexing**
///
/// **Test Steps**
///     #. Declare and initialise PtmpEndpoit::Message\<uint32_t\> msg header *a* value being 42
///     #. Allocate an endpoint
///     #. Expect that the allocated endpoint has index 0
///     #. Call receive() which does the following
///         #. Checks that the index is 0
///         #. Expects that the msg header *a* value is 42
///         #. Get ptpEndpoint using ptmpEndpoint.get(idx)
///         #. Expect that ptpEndpoint is not nullptr
///         #. Send through ptp layers
///         #. For completeness, forward the message
///
/// **Expected Result**
///     #. Test passes and demultiplexing works as intended (as described in test steps above)
///
/// @endverbatim
TEST_F(PtmpEndpoint_UT, Demultiplexing)
{
    PtmpEndpoint::Message<uint32_t> msg;
    msg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().a = 42;

    EndpointId idx;
    ASSERT_TRUE(ptmpEndpoint.allocate(idx));
    ASSERT_EQ(idx, 0);
    ptmpEndpoint.receive(msg, idx);
}

/// @addtogroup PtmpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Iterating test**
///
/// **Test Steps**
///     #. Declare a bigger PtmpEndpoint that can handle up to 5 endpoints
///     #. Allocate 5 new endpoints and check that the endpoints were allocated correctly
///     #. Invalidate endpoints that have index value 2 and 3
///     #. Iterate through endpoint entries using a for loop and getEndpointEntries() which returns an iterator
///     #. Call isValid() on all endpoints, expect all endpoints are valid except for the ones with index 2 and 3
///     #. When iterating through the entries is finished, check that the number of valid entries is 3 by calling
///        getValidEndpoints()
///
/// **Expected Result**
///     #. Test passes and iterating through the endpoints works as intended (as described above in test steps)
///
/// @endverbatim
TEST_F(PtmpEndpoint_UT, Iterate)
{
    using BiggerEndpoint = protocol::PtmpEndpoint<5U,
                                                  NetworkLayer,
                                                  TransportLayer,
                                                  UserLayer,
                                                  DefaultLayer,
                                                  MyTransportPtmpLayer,
                                                  DefaultLayer,
                                                  DefaultLayer,
                                                  DefaultLayer>;

    BiggerEndpoint endpoint;

    EndpointId idx;
    ASSERT_TRUE(endpoint.allocate(idx));
    ASSERT_TRUE(endpoint.allocate(idx));
    ASSERT_TRUE(endpoint.allocate(idx));
    ASSERT_TRUE(endpoint.allocate(idx));
    ASSERT_TRUE(endpoint.allocate(idx));
    endpoint.invalidate(2);
    endpoint.invalidate(3);

    // Iterating over the endpoint shall give values at idx 0,1,4
    size_t i = 0;
    for (auto& entry : endpoint.getEndpointEntries())
    {
        switch (i)
        {
        case 0:
            ASSERT_TRUE(entry.isValid());
            break;
        case 1:
            ASSERT_TRUE(entry.isValid());
            break;
        case 2:
            ASSERT_FALSE(entry.isValid());
            break;
        case 3:
            ASSERT_FALSE(entry.isValid());
            break;
        case 4:
            ASSERT_TRUE(entry.isValid());
            break;
        }
        i++;
    }
    EXPECT_EQ(endpoint.getValidEndpoints(), 3);
}

/// @addtogroup PtmpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive msg and Receive a msg using move**
///
/// **Test Steps**
///     #. Declare and initialise PtmpEndpoit::Message\<uint32_t\> msg header *a* value being 42
///     #. Allocate an endpoint and assert that the allocated endpoint has index with value 0
///     #. Try to receive the message without using move
///     #. Assert that the message was received successfully (ReturnCode is kOk)
///     #. Try to receive the message using move
///     #. Assert that the message was received successfully (ReturnCode is kOk)
///
/// **Expected Result**
///     #. Test passes and receiving works as intended (as described above in test steps)
///
/// @endverbatim
TEST_F(PtmpEndpoint_UT, receiveMsgMove)
{
    PtmpEndpoint::Message<uint32_t> msg;
    msg.getHeader<static_cast<size_t>(LayerType::kTransport)>().a = 42;

    EndpointId idx;
    ASSERT_TRUE(ptmpEndpoint.allocate(idx));
    ASSERT_EQ(idx, 0);
    auto ret = ptmpEndpoint.receive(msg, idx);
    EXPECT_EQ(ret, ReturnCode::kOk);
    ret = ptmpEndpoint.receive(std::move(msg), idx);
    EXPECT_EQ(ret, ReturnCode::kOk);
}
