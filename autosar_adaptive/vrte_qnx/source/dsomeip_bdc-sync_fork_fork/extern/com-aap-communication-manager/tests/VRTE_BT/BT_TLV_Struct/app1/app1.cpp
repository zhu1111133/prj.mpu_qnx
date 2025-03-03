// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/tlv/structure/teststructtlvdynamiclengthfield_proxy.h"
#include "com/testing/bt/tlv/structure/teststructtlvfixedlengthfield_proxy.h"
#include "com/testing/bt/tlv/structure/teststructtlvwithoptionalmembers_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <vector>

#define APP_NAME "/app1" /* unique identifier */

namespace tests
{
namespace binarytests
{
namespace bt_tlv_struct
{
namespace
{
using namespace com::testing::bt::tlv::structure::proxy;

std::unique_ptr<sock_utils::ClientSock> controlSocket;

} // namespace

/// @brief Binary tests for COM events' serialization/deserialization with TLV support.
/// @page BT_TLV_Struct
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_TLV_Struct
///     :id: TS_BT_TLV_Struct
///     :status: accepted
///     :tests: SWS_CM_EXT_00254_1, SWS_CM_ARA_90445_1, SWS_CM_ARA_90444_1, PRS_SOMEIP_00217__COM,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_GEN_SERIALIZERS
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that event communication with UDP are working correctly with various tlv struture
///
///         .. doxygenpage:: BT_TLV_Struct_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_TLV_Struct : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        log_init();
        ara::Runtime::GetInstance(APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
    }

    template<typename Event, typename EventType>
    void setEventHandler(Event& e,
                         std::vector<ara::com::SamplePtr<EventType const>>& samples,
                         pipc::utils::Semaphore& sem,
                         uint8_t& malformedMsgCount)
    {
        e.SetReceiveHandler([&]() {
            auto result = e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                samples.push_back(std::move(sample));
                sem.post();
            });
            if (!result.HasValue() && result.Error() == ara::com::ComErrc::kNetworkBindingFailure)
            {
                malformedMsgCount++;
                sem.post();
            }
        });
    }

    void checkTlvStruct(const TlvStruct& recvTlvStruct)
    {
        ASSERT_EQ(tlvStruct.a, recvTlvStruct.a);
        ASSERT_EQ(tlvStruct.b, recvTlvStruct.b);
        ASSERT_EQ(tlvStruct.c.c1, recvTlvStruct.c.c1);
        ASSERT_EQ(tlvStruct.c.c2, recvTlvStruct.c.c2);
        ASSERT_EQ(tlvStruct.c.c3.c31, recvTlvStruct.c.c3.c31);
        ASSERT_EQ(tlvStruct.c.c3.c32.c321, recvTlvStruct.c.c3.c32.c321);
        ASSERT_EQ(tlvStruct.c.c3.c32.c322[0], recvTlvStruct.c.c3.c32.c322[0]);
        ASSERT_EQ(tlvStruct.c.c3.c32.c323, recvTlvStruct.c.c3.c32.c323);
        ASSERT_EQ(tlvStruct.c.c3.c33, recvTlvStruct.c.c3.c33);
        ASSERT_EQ(tlvStruct.c.c4[0], recvTlvStruct.c.c4[0]);
        ASSERT_EQ(tlvStruct.c.c5, recvTlvStruct.c.c5);
        ASSERT_EQ(tlvStruct.d, recvTlvStruct.d);
        ASSERT_EQ(tlvStruct.e.e1, recvTlvStruct.e.e1);
        ASSERT_EQ(tlvStruct.e.e2, recvTlvStruct.e.e2);
        ASSERT_EQ(tlvStruct.f[0], recvTlvStruct.f[0]);
        ASSERT_EQ(*tlvStruct.g.get<int32_t>(), *recvTlvStruct.g.get<int32_t>());
        ASSERT_EQ(tlvStruct.h[5], recvTlvStruct.h[5]);
        ASSERT_EQ(tlvStruct.i[8], recvTlvStruct.i[8]);
    }

    void checkTlvStructWithOptionalMembers(const TlvStructWithOptionalMembers& recvTlvStructWithOptionalMembers)
    {
        ASSERT_TRUE(tlvStructWithOptionalMembers_app1.a.has_value());
        ASSERT_TRUE(recvTlvStructWithOptionalMembers.a.has_value());
        ASSERT_EQ(*tlvStructWithOptionalMembers_app1.a, *recvTlvStructWithOptionalMembers.a);

        ASSERT_TRUE(tlvStructWithOptionalMembers_app1.b.has_value());
        ASSERT_TRUE(recvTlvStructWithOptionalMembers.b.has_value());
        ASSERT_EQ(*tlvStructWithOptionalMembers_app1.b, *recvTlvStructWithOptionalMembers.b);

        ASSERT_TRUE(tlvStructWithOptionalMembers_app1.c.has_value());
        ASSERT_TRUE(recvTlvStructWithOptionalMembers.c.has_value());
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c1, (*recvTlvStructWithOptionalMembers.c).c1);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c2, (*recvTlvStructWithOptionalMembers.c).c2);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c3.c31, (*recvTlvStructWithOptionalMembers.c).c3.c31);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c3.c32.c321, (*recvTlvStructWithOptionalMembers.c).c3.c32.c321);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c3.c32.c322[0],
                  (*recvTlvStructWithOptionalMembers.c).c3.c32.c322[0]);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c3.c32.c323, (*recvTlvStructWithOptionalMembers.c).c3.c32.c323);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c3.c33, (*recvTlvStructWithOptionalMembers.c).c3.c33);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c4[0], (*recvTlvStructWithOptionalMembers.c).c4[0]);
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.c).c5, (*recvTlvStructWithOptionalMembers.c).c5);
        ASSERT_EQ(tlvStructWithOptionalMembers_app1.d, recvTlvStructWithOptionalMembers.d);
        ASSERT_EQ(tlvStructWithOptionalMembers_app1.e.e1, recvTlvStructWithOptionalMembers.e.e1);
        ASSERT_EQ(tlvStructWithOptionalMembers_app1.e.e2, recvTlvStructWithOptionalMembers.e.e2);

        ASSERT_TRUE(tlvStructWithOptionalMembers_app1.f.has_value());
        ASSERT_TRUE(recvTlvStructWithOptionalMembers.f.has_value());
        ASSERT_EQ((*tlvStructWithOptionalMembers_app1.f)[0], (*recvTlvStructWithOptionalMembers.f)[0]);

        ASSERT_TRUE(tlvStructWithOptionalMembers_app1.g.has_value());
        ASSERT_TRUE(recvTlvStructWithOptionalMembers.g.has_value());
        ASSERT_EQ(*(*tlvStructWithOptionalMembers_app1.g).get<int32_t>(),
                  *(*recvTlvStructWithOptionalMembers.g).get<int32_t>());

        /* .h and .i missing*/
        ASSERT_FALSE(recvTlvStructWithOptionalMembers.h.has_value());
        ASSERT_FALSE(recvTlvStructWithOptionalMembers.i.has_value());
    }

    std::vector<ara::com::SamplePtr<TlvStruct const>> tlvStructSamples;
    std::vector<ara::com::SamplePtr<TlvStructWithOptionalMembers const>> tlvStructWithOptionalMembersSamples;

    pipc::utils::Semaphore tlvStructSem{0, false};

    uint8_t tlvStructMalformedMsgCount{0};
};
} // namespace fixture

using fixture::BT_TLV_Struct;

/// @page BT_TLV_Struct_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Event communication in case that TLV structure has a fixed-length field size of 4 bytes and byte order is opaque
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Scapy(Server) offers service                                                |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Find service offered by scapy.                                              | Number of ok samples is as expected.                 |
/// |           | Set Event Receive Handlers.                                                 | Number of malformed events is as expected.           |
/// |           | Subscribe to events.                                                        | The ok samples contains the expected data.           |
/// |           | Notify scapy to start sending ok and malformed events.                      |                                                      |
/// |           | Check number of ok and malformed events received.                           |                                                      |
/// |           | Check content of ok events                                                  |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00254_1, SWS_CM_ARA_90445_1, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_GEN_SERIALIZERS]}
/// @}
TEST_F(BT_TLV_Struct, EventClient_FixedLengthField)
{
    controlSocket->send_message(RequestType::OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD);

    INFO_PRINTF("app1: TestStructTlvFixedLengthFieldProxy - GetProxy");
    auto start = std::chrono::steady_clock::now();
    auto proxy = GetProxy<TestStructTlvFixedLengthFieldProxy>(structtlvfixedlengthfieldInstance);
    ASSERT_TRUE(proxy);
    auto end = std::chrono::steady_clock::now();
    INFO_PRINTF("EventClient_FixedLengthField GetProxy time difference = %ld[ms]",
                std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());

    setEventHandler(proxy->testStructTlvFixedLengthField, tlvStructSamples, tlvStructSem, tlvStructMalformedMsgCount);

    controlSocket->send_message(RequestType::STRUCT_TLV_FIXED_LENGTH_FIELD_SUBSCRIBE);
    // Subscribe
    {
        auto start = std::chrono::steady_clock::now();
        ASSERT_TRUE(SubscribeEvents(proxy->testStructTlvFixedLengthField));
        auto end = std::chrono::steady_clock::now();
        INFO_PRINTF("EventClient_FixedLengthField SubscribeEvents time difference = %ld[ms]",
                    std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());
    }

    controlSocket->send_message(RequestType::SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS);

    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));

    ASSERT_EQ(tlvStructSamples.size(), 2);
    checkTlvStruct(*tlvStructSamples.at(0));
    // Test for part of PRS_SOMEIP_00217__COM
    // Receive Event(TLV Struct with unknow member data)
    checkTlvStruct(*tlvStructSamples.at(1));

    ASSERT_EQ(tlvStructMalformedMsgCount, 3);
}

/// @page BT_TLV_Struct_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Event communication in case that tlv structure uses the dynamic length field size and byte order is opaque
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Scapy(Server) offers service that has multi events                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | App1 subscribes to its events and checks received events different payloads | When App1 receives event from Scapy(Server),         |
/// |           |                                                                             | the payload is the same as expected data.            |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00254_1, SWS_CM_ARA_90444_1, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_GEN_SERIALIZERS]}
/// @}
TEST_F(BT_TLV_Struct, EventClient_DynamicLengthField)
{
    controlSocket->send_message(RequestType::OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD);

    INFO_PRINTF("app1: TestStructTlvDynamicLengthFieldProxy - GetProxy");
    auto start = std::chrono::steady_clock::now();
    auto proxy = GetProxy<TestStructTlvDynamicLengthFieldProxy>(structtlvdynamiclengthfieldInstance);
    ASSERT_TRUE(proxy);
    auto end = std::chrono::steady_clock::now();
    INFO_PRINTF("EventClient_DynamicLengthField GetProxy time difference = %ld[ms]",
                std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());

    setEventHandler(proxy->testStructTlvDynamicLengthField, tlvStructSamples, tlvStructSem, tlvStructMalformedMsgCount);

    controlSocket->send_message(RequestType::STRUCT_TLV_DYNAMIC_LENGTH_FIELD_SUBSCRIBE);
    // Subscribe
    {
        auto start = std::chrono::steady_clock::now();
        ASSERT_TRUE(SubscribeEvents(proxy->testStructTlvDynamicLengthField));
        auto end = std::chrono::steady_clock::now();
        INFO_PRINTF("EventClient_DynamicLengthField SubscribeEvents time difference = %ld[ms]",
                    std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());
    }

    controlSocket->send_message(RequestType::SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS);

    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    checkTlvStruct(*tlvStructSamples.at(0));
}

/// @page BT_TLV_Struct_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Event communication in case that the TLV structure has structure members with dynamically sized lengthfields and
///         optional data elements and byte order is opaque
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Scapy(Server) offers service that has multi events                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | App1 subscribes to its events and checks received events different payloads | When App1 receives event from Scapy(Server),         |
/// |           |                                                                             | the payload is the same as expected data.            |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00254_1, PRS_SOMEIP_00217__COM, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_GEN_SERIALIZERS]}
/// @}
TEST_F(BT_TLV_Struct, EventClient_DynamicLengthFieldAndOptionalMembers)
{
    controlSocket->send_message(RequestType::OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS);

    INFO_PRINTF("app1: TestStructTlvWithOptionalMembers - GetProxy");
    auto start = std::chrono::steady_clock::now();
    auto proxy = GetProxy<TestStructTlvWithOptionalMembersProxy>(structtlvwithoptionalmemberInstance);
    ASSERT_TRUE(proxy);
    auto end = std::chrono::steady_clock::now();
    INFO_PRINTF("EventClient_DynamicLengthFieldAndOptionalMembers GetProxy time difference = %ld[ms]",
                std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());

    setEventHandler(proxy->testStructTlvWithOptionalMembers,
                    tlvStructWithOptionalMembersSamples,
                    tlvStructSem,
                    tlvStructMalformedMsgCount);

    controlSocket->send_message(RequestType::STRUCT_TLV_WITH_OPTIONAL_MEMBERS_SUBSCRIBE);
    // Subscribe
    {
        auto start = std::chrono::steady_clock::now();
        ASSERT_TRUE(SubscribeEvents(proxy->testStructTlvWithOptionalMembers));
        auto end = std::chrono::steady_clock::now();
        INFO_PRINTF("EventClient_DynsmicLengthFieldAndOptionalMembers SubscribeEvents time difference = %ld[ms]",
                    std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());
    }

    controlSocket->send_message(RequestType::SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS);

    ASSERT_TRUE(tlvStructSem.waitFor(std::chrono::seconds(1s)));
    checkTlvStructWithOptionalMembers(*tlvStructWithOptionalMembersSamples.at(0));
}

} // namespace bt_tlv_struct
} // namespace binarytests
} // namespace tests
