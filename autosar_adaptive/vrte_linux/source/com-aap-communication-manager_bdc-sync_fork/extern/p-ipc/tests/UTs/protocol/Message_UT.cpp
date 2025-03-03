#include "Layers.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Message.hpp"

#include "gtest/gtest.h"
#include <atomic>
#include <iostream>
#include <time.h>
#include <variant>

using namespace pipc;
using namespace protocol;

class Message_UT : public testing::Test
{
public:
    /**
     * @brief Adapter for rounding up the size to a multiple of 8 Byte.
     *
     * Due to the PIMP queue's E2E protection message must be a multiple of 8 Byte.
     * Maybe we don't need this later...
     */
    static constexpr size_t RoundUp(size_t size)
    {
        return (((size + 7) / 8) * 8);
    }
};

/**
 * @test Correct message sizes and offsets.
 */
TEST_F(Message_UT, SizeAndOffsets)
{
    {
        // Transport layer message with uint32_t payload
        using Msg = Message<uint32_t, 0, TransportLayer>;
        Msg msg;
        ASSERT_EQ(sizeof(Msg), RoundUp(8)); // 2+2+4
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 4);
    }
    {
        // Transport layer message with uint16_t payload
        using Msg = Message<uint16_t, 0, TransportLayer>;
        Msg msg;
        ASSERT_EQ(sizeof(Msg), RoundUp(6)); // 2+2+2
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 4);
    }
    {
        // Full transport layer message with uint16_t payload
        using Msg = Message<uint16_t, 1, NetworkLayer, TransportLayer>;
        Msg msg;
        ASSERT_EQ(sizeof(Msg), RoundUp(6)); // 2+2+2
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 4);
    }

    {
        // Session layer message with uint32_t payload
        using Msg = Message<uint32_t, 1, TransportLayer, UserLayer>;
        Msg msg;
        ASSERT_EQ(sizeof(Msg), RoundUp(12)); // 2+2+1+(3)+4
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 4);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 8);
    }
    {
        // Full session layer message with uint8_t payload
        using Msg = Message<uint8_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>;
        Msg msg;
        ASSERT_EQ(sizeof(Msg), RoundUp(6)); // 2+2+1+1
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 4);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 5);
    }
    {
        // Full session layer message with uint8_t payload
        using Msg = Message<UserMsg, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>;
        Msg msg;
        // Pro tip: Call the internal function for debugging...
        ASSERT_EQ((protocol::internal::MsgSize<UserMsg, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>()),
                  RoundUp(14));
        ASSERT_EQ(sizeof(Msg), RoundUp(14)); // 2+2+1+(1)+2+2+2+1+(1)
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.header()) - reinterpret_cast<size_t>(&msg), 4);
        ASSERT_EQ(reinterpret_cast<size_t>(&msg.payload()) - reinterpret_cast<size_t>(&msg), 6);
    }
}

/**
 * @test Implicit conversions.
 */
TEST_F(Message_UT, ConversionOperator)
{
    Message<uint32_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer> uint32UserMsg;

    // Convert to different layer
    Message<uint32_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint32networkMsg = uint32UserMsg;
    static_cast<void>(uint32networkMsg);

    // Convert to different payload
    Message<uint64_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint64UserMsg = uint32UserMsg;
    static_cast<void>(uint64UserMsg);

    // Convert to different layer & payload
    Message<uint64_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint64NetworkMsg = uint32UserMsg;
    static_cast<void>(uint64NetworkMsg);
}

/**
 * @test Alignment (minimum 8).
 */
TEST_F(Message_UT, Alignment)
{
    ASSERT_GE(alignof(Message<uint8_t, protocol::kNetwork, NetworkLayer>), 8);
}
