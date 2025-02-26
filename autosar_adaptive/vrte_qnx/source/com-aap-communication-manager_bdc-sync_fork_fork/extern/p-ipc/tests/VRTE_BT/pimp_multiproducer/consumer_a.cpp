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

/// @defgroup T_PimpMultiProducer_Consumer_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: T_PimpMultiProducer_Consumer_a
///     :id: TS_BT_T_PimpMultiProducer_Consumer_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - ReturnCode pipc::pimp::Socket::ReturnCode create(const char* name, mode_t mode = 0600U) noexcept
///         - equivalence class testing: not applicable, multiple partitions can be identified here, such as invalid values, valid values, but only the valid values for socket name are in scope of this BT, more extensive testing in Pimp_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, not requirements traced here, they are tested in COM
///         - interface testing: applicable, because *create* is a public function of the class Socket, and it is tested here
///
///     - ReturnCode pipc::pimp::Socket::tryReceive(T& val) noexcept
///         - equivalence class testing: applicable, different partitions of values that are sent, unsigned integers from 0 to 3000000 (more detailed in producers extended rationale)
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, not requirements traced here, they are tested in COM
///         - interface testing: applicable, because *tryReceive* is a public function of the class Socket, and it is tested here
///
///     .. doxygengroup:: T_PimpMultiProducer_Consumer_a_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class T_PimpMultiProducer_Consumer_a : public testing::Test
{
public:
    T_PimpMultiProducer_Consumer_a()
    {
        EXPECT_EQ(socketABC.create("socketABC"), ReturnCode::kOk);
        ConnectBarrier.wait();
    }

    ~T_PimpMultiProducer_Consumer_a()
    {
    }

    static const uint16_t NrOfCounters  = 30000;
    const uint16_t expectedCounterValue = 100;
    const uint32_t nrOfReceivedValues   = 3 * nrOfSendValues;

    pimp::Socket<sizeof(uint64_t), INT16_MAX + 1, true> socketABC;
    uint16_t counters[NrOfCounters]{0};
};

/// @addtogroup T_PimpMultiProducer_Consumer_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test consume data**
///
/// **Test Steps**
///     #. Wait for the server to be available
///     #. While the number of received messages is smaller than 3 * 1000000 (each producer sends 1000000 values) tryReceive
///     #. Check that the return code for tryReceive is kOk (successful receive) or kQueueEmpty (no more data incoming or failure to read)
///     #. Increment the counter of successful reads or increment the counter of read failures depending on the return code
///
/// **Expected Result:**
///     #. The consumer (client in this case) can successfully receive data from 3 different producers
///     #. Number of failures to read is smaller than UINT32_MAX (4294967295U)
/// @endverbatim
TEST_F(T_PimpMultiProducer_Consumer_a, ConsumeData)
{
    StartTestBarrier.wait();

    uint64_t acceptableFailureCount = 0;
    uint32_t i                      = 0;

    while (i != nrOfReceivedValues)
    {
        uint64_t recvValue = 0;
        auto recvReturn    = socketABC.tryReceive(recvValue);

        ASSERT_TRUE((recvReturn == ReturnCode::kOk) || (recvReturn == ReturnCode::kQueueEmpty));

        if (recvReturn == ReturnCode::kOk)
        {
            i++;
            counters[recvValue % NrOfCounters]++;
        }
        else
        {
            acceptableFailureCount++;
        }

        ASSERT_LT(acceptableFailureCount, UINT32_MAX);
    }

    for (uint16_t i = 0; i < NrOfCounters; i++)
    {
        EXPECT_EQ(counters[i], expectedCounterValue) << "Failure at i=" << i;
    }
}
