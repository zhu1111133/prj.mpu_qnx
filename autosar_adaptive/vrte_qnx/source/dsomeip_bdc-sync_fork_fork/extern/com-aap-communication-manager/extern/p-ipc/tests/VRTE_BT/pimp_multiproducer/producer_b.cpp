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

#include "common.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;

/// @defgroup T_PimpMultiProducer_Producer_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: T_PimpMultiProducer_Producer_b
///     :id: TS_BT_T_PimpMultiProducer_Producer_b
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - ReturnCode pipc::pimp::Socket::connect(const char* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
///         - equivalence class testing: not applicable, multiple partitions can be identified here, such as invalid values, valid values, but only the valid values for socket name are in scope of this BT, more extensive testing in Pimp_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, not requirements traced here, they are tested in COM
///         - interface testing: applicable, because *connect* is a public function of the class Socket, and it is tested here
///
///     - ReturnCode pipc::pimp::Socket::trySend(const T& val) noexcept
///         - equivalence class testing: applicable, different partitions of values that are sent, unsigned integers from 1000000 to 2000000
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, not requirements traced here, they are tested in COM
///         - interface testing: applicable, because *trySend* is a public function of the class Socket, and it is tested here
///
///     .. doxygengroup:: T_PimpMultiProducer_Producer_b_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class T_PimpMultiProducer_Producer_b : public testing::Test
{
public:
    T_PimpMultiProducer_Producer_b()
    {
        ConnectBarrier.wait();
        EXPECT_EQ(socketABC.connect("socketABC"), ReturnCode::kOk);
    }

    ~T_PimpMultiProducer_Producer_b()
    {
    }

    pimp::Socket<sizeof(uint64_t), INT16_MAX + 1, true> socketABC;
};

/// @addtogroup T_PimpMultiProducer_Producer_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test produce data**
///
/// **Test Steps**
///     #. Wait for the client to be available
///     #. While the number of sent messages is smaller than 1000000, trySend
///     #. Check that the return code for trySend is kOk (successful receive) or kQueueFull (message queue is full and no more messages can be sent)
///     #. Increment the counter of successful sends or increment the counter of failures depending on the return code
///
/// **Expected Result:**
///     #. Number of failures to send is smaller than UINT32_MAX (4294967295U)
/// @endverbatim
TEST_F(T_PimpMultiProducer_Producer_b, ProduceData)
{
    StartTestBarrier.wait();

    uint64_t acceptableFailureCount = 0;
    uint64_t i                      = 0;

    while (i != nrOfSendValues)
    {
        auto sentReturn = socketABC.trySend(1000000 + i);
        ASSERT_TRUE((sentReturn == ReturnCode::kOk) || (sentReturn == ReturnCode::kQueueFull));

        if (sentReturn == ReturnCode::kOk)
        {
            i++;
        }
        else
        {
            acceptableFailureCount++;
        }

        ASSERT_LT(acceptableFailureCount, UINT32_MAX);
    }
}
