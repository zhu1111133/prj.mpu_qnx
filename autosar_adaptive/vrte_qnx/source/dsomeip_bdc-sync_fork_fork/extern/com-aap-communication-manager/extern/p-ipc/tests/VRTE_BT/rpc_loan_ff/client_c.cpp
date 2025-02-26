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
#include "pipc/rpc/LoanClientFireAndForget.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;
using namespace pipc::pimp;

// clang-format off
/// @defgroup BT_client_c_rpc_loan_ff_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_client_c_rpc_loan_ff
///     :id: TS_BT_client_c_rpc_loan_ff
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     - ReturnCode LoanClientFireAndForget::sendRequest(const TRequest& request)
///         - equivalence class testing: not applicable, since we only use one single value for the request and we dont expect a reply from the server, more extensive testing in LoanClientFireAndForget_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and expected behaviour of the function)
///
///     .. doxygengroup:: BT_client_c_rpc_loan_ff_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on
class BT_client_c_rpc_loan_ff : public testing::Test
{
public:
    using TestClient = rte::App<rpc::LoanClientFireAndForget<int16_t>>;

    BT_client_c_rpc_loan_ff()
    {
        // Connected sockets need to be available at the beginning of the test case
        Barrier.wait();
        EXPECT_EQ(socket_c_a.connect("sock_a_c", ConnectionMode::kStraight, 0), ReturnCode::kOk);
        listener_b_a.start();
    }

    ~BT_client_c_rpc_loan_ff()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_a.stop();
    }

    /** @brief The standalone runtime. */
    rte::StandaloneRuntime& runtime = rte::StandaloneRuntime::GetInstance(2);

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_c_a;
    network::Listener<transport::MsgDispatcher> listener_b_a{socket_c_a, runtime.getDispatcher()};

    /** @brief The client. */
    TestClient client{NegotiationProviderId};
};

/// @addtogroup BT_client_c_rpc_loan_ff_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Connect, request, no reply test**
///
/// **Test Steps**
///     #. Create client C socket in the constructor of the test
///     #. Wait for the server (provider) to be online
///     #. Loop until we are connected to the server
///     #. Send a request (23232) to the server
///     #. Check that the request was sent successfully
///     #. Wait for the server to finish
///
/// **Expected Result:**
///     Client is able to send a request to the server alongside another client
/// @endverbatim
TEST_F(BT_client_c_rpc_loan_ff, Connect_Request_No_Reply)
{
    client.onProviderOnline(socket_c_a, ServerPort);
    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge.";
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected
    Barrier.wait();

    // Send a request
    int16_t request;
    request = 23232;
    PIPC_LOG_INFO() << "Sending request.";
    ASSERT_EQ(client.sendRequest(request), ReturnCode::kOk);

    // Wait until the server is finished.
    Barrier.wait();
}
