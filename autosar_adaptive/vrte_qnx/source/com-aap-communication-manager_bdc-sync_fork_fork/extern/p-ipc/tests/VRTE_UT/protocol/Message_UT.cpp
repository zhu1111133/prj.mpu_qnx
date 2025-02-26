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

namespace test
{
namespace protocol_ut
{
// clang-format off
/// @defgroup Protocol_Message_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Protocol_Message_UT
///     :id: TS_UT_Protocol_Message
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_equi_class, test_interface
///
///     - constexpr Header\<NLayer\>& pipc::protocol::Message::header() const
///         - equivalence classes testing: applicable, checked with uint32_t and uint16_t payload size, TransportLayer, full TransportLayer SessionLayer, full SessionLayer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, *header* is a public function of the Message class and it is tested
///
///     - constexpr typename std::enable\_if\<(alignof(TPayload) != 1), T\>::type& pipc::protocol::Message::payload() const
///         - equivalence classes testing: applicable, checked with uint32_t and uint16_t payload size, TransportLayer, full TransportLayer SessionLayer, full SessionLayer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, *payload* is a public function of the Message class and it is tested
///
///     - constexpr typename std::enable\_if\<(alignof(TPayload) == 1), T\>::type& pipc::protocol::Message::payload() const
///         - equivalence classes testing: applicable, checked with uint32_t and uint16_t payload size, TransportLayer, full TransportLayer SessionLayer, full SessionLayer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, *payload* is a public function of the Message class and it is tested
///
///     - explicit constexpr operator Message\<TOtherPayload, NOtherLayer, TLayers\.\.\.\>&()
///         - equivalence classes testing: applicable, tested different conversions
///             - from SessionLayer to TransportLayer
///             - from SessionLayer to NetworkLayer
///             - from uint32 to uint64
///             - from SessionLayer to AppLayer
///             - from SessionLayer to NetworkLayer and payload from uint32 to uint64
///             - from const SessionLayer to NetworkLayer
///
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, this function is part of the Message class and it is tested
///
///     - explicit constexpr operator const Message\<TOtherPayload, NOtherLayer, TLayers\.\.\.\>&() const
///         - equivalence classes testing: applicable, tested different conversions
///             - from SessionLayer to TransportLayer
///             - from SessionLayer to NetworkLayer
///             - from uint32 to uint64
///             - from SessionLayer to AppLayer
///             - from SessionLayer to NetworkLayer and payload from uint32 to uint64
///             - from const SessionLayer to NetworkLayer
///
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, this public function is part of the Message class and it is tested
///
///     - inline bool operator==(const Message\<TPayload, NLayer, TLayers\.\.\.\>& other) const
///         - equivalence classes testing: applicable, as this is the function that compares to objects of Message type, tested with same and different payload value
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - interface testing: applicable, this public function is part of the Message class and it is tested
///
///     .. doxygengroup:: Protocol_Message_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class Protocol_Message_UT : public testing::Test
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

/// @addtogroup Protocol_Message_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SizeAndOffsets**
///
/// **Test Steps**
///     #. Create Message objects in cases 1 to 6.
///         #. Case 1: Transport layer message with uint32_t payload.
///         #. Case 2: Transport layer message with uint16_t payload.
///         #. Case 3: Full transport layer message with uint16_t payload.
///         #. Case 4: Session layer message with uint32_t payload.
///         #. Case 5: Full session layer message with uint8_t payload.
///         #. Case 6: Full session layer message with UserMsg payload.
///
/// **Expected Result**
///     #. The sizes of object, header and payload are correct.
///
/// @endverbatim
TEST_F(Protocol_Message_UT, SizeAndOffsets)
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
        // Full session layer message with UserMsg payload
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

/// @addtogroup Protocol_Message_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ConversionOperator**
///
/// **Test Steps**
///     #. Convert to different layer & payload in cases 1 to 6.
///         #. Case 1: Convert to different layer (SessionLayer -> NetworkLayer)
///         #. Case 2: Convert to different layer (SessionLayer -> TransportLayer)
///         #. Case 3: Convert to different payload (uint32 -> uint64)
///         #. Case 4: Convert to different layer (SessionLayer -> AppLayer)
///         #. Case 5: Convert to different layer & payload (SessionLayer -> NetworkLayer, uint32 -> uint64)
///         #. Case 6: Convert to different layer (const SessionLayer -> NetworkLayer)
///
/// **Expected Result**
///     #. Converted to the assigned object.
///
/// @endverbatim
TEST_F(Protocol_Message_UT, ConversionOperator)
{
    Message<uint32_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer> uint32UserMsg;

    // Case 1: Convert to different layer (SessionLayer -> NetworkLayer)
    Message<uint32_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint32NetworkMsg
        = static_cast<Message<uint32_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg);
    static_cast<void>(uint32NetworkMsg);

    // Case 2: Convert to different layer (SessionLayer -> TransportLayer)
    Message<uint32_t, 1, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint32TransportkMsg
        = static_cast<Message<uint32_t, 1, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg);
    static_cast<void>(uint32TransportkMsg);

    // Case 3: Convert to different payload (uint32 -> uint64)
    Message<uint64_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint64UserMsg
        = static_cast<Message<uint64_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg);
    static_cast<void>(uint64UserMsg);

    // Case 4: Convert to different layer (SessionLayer -> AppLayer)
    Message<uint32_t, 3, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint32AppkMsg
        = static_cast<Message<uint32_t, 3, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg);
    static_cast<void>(uint32AppkMsg);

    // Case 5: Convert to different layer & payload (SessionLayer -> NetworkLayer, uint32 -> uint64)
    Message<uint64_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint64NetworkMsg
        = static_cast<Message<uint64_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg);
    static_cast<void>(uint64NetworkMsg);

    // Case 6: Convert to different layer (const SessionLayer -> NetworkLayer)
    const Message<uint32_t, 2, NetworkLayer, TransportLayer, UserLayer, DefaultLayer> uint32UserMsg2;
    const Message<uint32_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>& uint32NetworkMsg2
        = static_cast<const Message<uint32_t, 0, NetworkLayer, TransportLayer, UserLayer, DefaultLayer>&>(uint32UserMsg2);
    static_cast<void>(uint32NetworkMsg2);
}

/// @addtogroup Protocol_Message_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Alignment**
///
/// **Test Steps**
///     #. Check the size of Message object with alignof.
///
/// **Expected Result**
///     #. Message object is 8 bytes or more.
///
/// @endverbatim
TEST_F(Protocol_Message_UT, Alignment)
{
    ASSERT_GE(alignof(Message<uint8_t, static_cast<size_t>(protocol::LayerType::kNetwork), NetworkLayer>), 8);
}

/// @addtogroup Protocol_Message_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Equality**
///
/// **Test Steps**
///     #. Create Message objects.
///     #. Fill all objects with similar data.
///     #. Change one value between object 1 and 3.
///
/// **Expected Result**
///     #. For objects with similar data, the result is true.
///     #. For objects with different data, the result is false.
///
/// @endverbatim
TEST_F(Protocol_Message_UT, Equality)
{
    Message<UserMsg, static_cast<size_t>(LayerType::kSession), NetworkLayer, TransportLayer, UserLayer, DefaultLayer>
        uint32UserMsg_1;
    Message<UserMsg, static_cast<size_t>(LayerType::kSession), NetworkLayer, TransportLayer, UserLayer, DefaultLayer>
        uint32UserMsg_2;
    Message<UserMsg, static_cast<size_t>(LayerType::kSession), NetworkLayer, TransportLayer, UserLayer, DefaultLayer>
        uint32UserMsg_3;

    // Fill all messages with similar data
    uint32UserMsg_2 = uint32UserMsg_1;
    uint32UserMsg_3 = uint32UserMsg_1;

    // Change one value between Message 1 and 3
    uint32UserMsg_1.payload().value = 1;
    uint32UserMsg_2.payload().value = 1;
    uint32UserMsg_3.payload().value = 2;

    EXPECT_TRUE(uint32UserMsg_1 == uint32UserMsg_2);
    EXPECT_FALSE(uint32UserMsg_1 == uint32UserMsg_3);
}
} // namespace protocol_ut
} // namespace test
