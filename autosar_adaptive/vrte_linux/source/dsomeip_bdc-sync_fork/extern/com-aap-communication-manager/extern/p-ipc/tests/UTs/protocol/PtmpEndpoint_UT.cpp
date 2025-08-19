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
        // std::cout << "In MyTransportPtmpLayer..." << std::endl;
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

/**
 * @test Correct Allocation & deallocation.
 */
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

/**
 * @test Correct Find.
 */
TEST_F(PtmpEndpoint_UT, Find)
{
    // Create some endpoint with meaningful data
    PtmpEndpoint::PtpEndpoint ep;
    ep.getLayer<protocol::kNetwork>().socket_    = 1;
    ep.getLayer<protocol::kTransport>().dstPort_ = 42;
    ep.getLayer<protocol::kTransport>().srcPort_ = 43;
    ep.getLayer<protocol::kSession>().sessionId_ = 3;

    // Allocate a new entry and assign something to it
    EndpointId idx;
    auto endpoint = ptmpEndpoint.allocate(idx);
    ASSERT_TRUE(endpoint);
    ASSERT_EQ(idx, 0);
    *endpoint = ep;

    // Now change the SessionId
    ep.getLayer<protocol::kSession>().sessionId_ = 5;

    // Finding out shall work and return the index
    ASSERT_TRUE(ptmpEndpoint.template find<kTransport>(ep, idx));
    ASSERT_EQ(idx, 0);
    // Finding something including the SessionId shall fail, as it
    // wasn't set
    ASSERT_FALSE(ptmpEndpoint.template find<kSession>(ep, idx));

    // Finding something with a different port shall also fail
    ep.getLayer<protocol::kTransport>().dstPort_ = 43;
    ASSERT_FALSE(ptmpEndpoint.template find<kTransport>(ep, idx));
}

/** @test Reception and demultiplexing works as expected. */
TEST_F(PtmpEndpoint_UT, Demultiplexing)
{
    PtmpEndpoint::Message<uint32_t> msg;
    msg.getHeader<kTransport>().a = 42;

    EndpointId idx;
    ASSERT_TRUE(ptmpEndpoint.allocate(idx));
    ASSERT_EQ(idx, 0);
    ptmpEndpoint.receive(msg, idx);
}

/** @test Iterate through all valid endpoints. */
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
}
