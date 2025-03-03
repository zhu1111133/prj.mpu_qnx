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

// Unit under Test
#include "pipc/rpc/LoanClient.hpp"

// Other includes
#include "common.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;

/// @defgroup BT_sd_rpc_loan_client_c_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_rpc_loan_client_c
///     :id: TS_BT_sd_rpc_loan_client_c
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Extended Test Method Rationale**
///
///     - ReturnCode LoanClient::sendRequest(const T& request, RequestId& requestId)
///
///         - equivalence class testing method: not applicable, we only test the positive case where clients use
///           sendRequest.
///         - interface testing: applicable, we test the public function *sendRequest* of class LoanClient.
///
///     .. doxygengroup:: BT_sd_rpc_loan_client_c_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_sd_rpc_loan_client_c : public testing::Test
{
public:
    using TestClient = sd::App<rpc::LoanClient<int32_t, int16_t>>;
    using Reply      = int32_t;

    ~BT_sd_rpc_loan_client_c()
    {
        // Do a SD synchronization to ensure that the unregisterUser is processed in the daemon
        sd::Runtime::GetInstance().sdSync(true);

        // check that the shm file is deleted
        PIPC_LOG_VERBOSE() << "check that SHM File is deleted: " << filename;
        EXPECT_EQ(access(filename.c_str(), F_OK), -1);
        Barrier.wait();
    }

    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(10000);
        sd::Runtime::GetInstance("client_c");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }

    std::string filename;
};

/// @addtogroup BT_sd_rpc_loan_client_c_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client C connects to server, creates a share memory file, sends a request and waits for correct
/// response from server**
///
/// **Test Steps**
///
///     #. Set up a callback for client for receiving and verifying response from server.
///     #. Set up a client.
///     #. Block pending until the client is connected to the server.
///     #. Notify when the client has managed to connect.
///     #. Check after connection if the client creates a shared memory file containing the client's SamplePool of loan
///        messages.
///     #. Construct the request: provide requestId(0) and request body(23232).
///     #. Send a request.
///     #. Wait to receive a response.
///     #. Check that the requestID is equal to 0 and the value of the request body is twice the value sent(46464).
///     #. Wait for the client to reach the common point (end of execution) among with the other client/server.
///
/// **Expected Result:**
///
///     #. Client connect to the server.
///     #. Client creates a shared memory file containing the client's SamplePool of loan messages.
///     #. The client successfully sends and receives loan messages.
///     #. The response from server contains requestId equal to 0 and request body equal to 46464.
///
/// @endverbatim
TEST_F(BT_sd_rpc_loan_client_c, Connect_Request_Reply)
{
    auto& sdRuntime = sd::Runtime::GetInstance();

    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    auto replyReceivedCbk = rpc::LoanClient<int32_t, int16_t>::ReplyReceivedCbk::create(
        [](utils::FastSemaphore& signal, loan::SamplePtr<Reply>&& reply, RequestId requestId, bool) {
            EXPECT_TRUE(reply);
            PIPC_LOG_INFO() << "Received a reply with value " << *reply;
            // We send only one request, so requestId must be 0
            EXPECT_EQ(requestId, 0);
            // sent 23232 - expecting to receive the value doubled
            EXPECT_EQ(*reply, 46464);
            signal.post();
        },
        signal);

    /** @brief The client. */
    TestClient client{NegotiationProviderId, std::move(replyReceivedCbk), sdRuntime};

    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge.";
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected
    Barrier.wait();

    // now check that the shm file is created
    filename = PIPC_BASE_DIR;
    filename += NegotiationProviderId.toString(sdRuntime.getNodeId(), client.getPort()).data();
    PIPC_LOG_INFO() << "check that SHM File exist: " << filename;
    EXPECT_EQ(access(filename.c_str(), F_OK), 0);

    // Send a request and wait until our receive callback has been called, then we can quit.
    RequestId requestId;
    int16_t request;
    request = 23232;
    PIPC_LOG_INFO() << "Sending request.";
    ASSERT_EQ(client.sendRequest(request, requestId), ReturnCode::kOk);

    signal.wait();
    // Notify that we have received the reply
    Barrier.wait();
}
