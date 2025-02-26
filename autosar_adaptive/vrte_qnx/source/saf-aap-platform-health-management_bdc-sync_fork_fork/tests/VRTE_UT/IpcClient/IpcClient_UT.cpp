//===============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------
// Copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================
//
/// @file      IpcClient_UT.cpp
/// @brief     This unit test case is to verify the IpcClient implementation.
//===============================================================================

#include "bosch/vrte/saf/ipc/IpcClient.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "pipc/MockSocket.hpp"
#include "pipc_sa/utils/StringView.hpp"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::StrEq;
using namespace bosch::vrte::saf;

namespace tests
{
namespace unittests
{
namespace ipcclient_ut
{

namespace
{
/// @brief Example payload structure
struct MyPayload
{
    int a;
    int b;
    MyPayload() = default;
    MyPayload(int f_a, int f_b) : a(f_a), b(f_b)
    {
    }
};
static constexpr std::uint16_t maxNumberElements = 10;
const std::string ipcName = "my_ipc_name";
using Socket = ipc::MockSocket<MyPayload>;
using IpcClient = ipc::IpcClient<MyPayload, maxNumberElements, Socket>;
}  // namespace

/// @brief Unit Test of IpcClient class
///
/// @page IpcClientUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IpcClient_UT
///      :id: TS_UT_IPCClient
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IPC
///      :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_interface,
///         test_fault_inj
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of IpcClient class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test Method Rationales**
///
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | Method             | Test Method     | Details                     | Test case reference                |
///        +====================+=================+=============================+====================================+
///        | Constructor        | Interface       | | None                      | | Used in all test cases           |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | Move assignment    | Interface       | | None                      | | `VerifyIpcClientMoveAssignment`_ |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | init()             | Equivalence,    | | - connection successful   | | `VerifyIpcClientInit`_           |
///        |                    | Fault Injection,| | - connection failed       | | `VerifyIpcClientInit`_           |
///        |                    | Interface       | |                           | |                                  |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///
///          As there are no dedicated requirements for this ipc abstraction, requirements based testing method is not
///          applicable.
///          The template parameter `MaxNumberElements` is only forwarded to external class `Socket` which is mocked
///          here. Similarly, the ipcName that is passed to IpcClient::init() is only forwarded to external class
///          `Socket`. Therefore, boundary value testing is not beneficial here.
///          The inherited methods from base class are not tested here as they are already tested in base class.
///
///      **Test Cases**
///
///      .. doxygenpage:: IpcClientUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
namespace fixture
{
class IpcClient_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
    }
};
}  // namespace fixture
using fixture::IpcClient_UT;

/// @page IpcClientUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcClient::init() "IpcClient::init()"
/// implementation differentiates the following cases that are tested below:*
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIpcClientInit`
///
/// ========= ============================== =======================
///   Case    Condition                       expected init() result
/// ========= ============================== =======================
///     1     Socket connection succeeds          true
///
///     2     Socket connection fails             false
///
/// ========= ============================== =======================
///
/// .. doxygennamespace:: tests::unittests::ipcclient_ut::init
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
/// @}

namespace init
{

TEST_F(IpcClient_UT, init_1_connectsToSocketSuccessfully)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, connect(StrEq(ipcName.c_str()))).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(*mySocket, close).Times(1);

    IpcClient client(std::move(mySocket));
    EXPECT_TRUE(client.init(ipcName));
}

TEST_F(IpcClient_UT, init_2_returnsSocketError)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, connect(StrEq(ipcName.c_str()))).WillOnce(Return(pipc_sa::ReturnCode::kGeneralError));

    IpcClient client(std::move(mySocket));
    EXPECT_FALSE(client.init(ipcName));
}
}  // namespace init

namespace
{
/// @brief Creates a new IpcClient and connects to the socket
/// @param [in] socket The socket to use for creating IpcClient
/// @return IpcClient
std::unique_ptr<IpcClient> getInitializedClient(std::unique_ptr<Socket> socket)
{
    EXPECT_CALL(*socket, connect(StrEq(ipcName.c_str()))).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(*socket, getName()).WillRepeatedly(Return(pipc_sa::utils::StringView(ipcName.c_str())));
    EXPECT_CALL(*socket, close).Times(1);

    std::unique_ptr<IpcClient> client = std::make_unique<IpcClient>(std::move(socket));
    EXPECT_TRUE(client->init(ipcName));
    return client;
}
}  // namespace

/// @page IpcClientUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIpcClientMoveAssignment`
///
/// .. doxygennamespace:: tests::unittests::ipcclient_ut
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
///
/// @}

TEST_F(IpcClient_UT, canBeMoveAssigned)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    auto client = getInitializedClient(std::move(mySocket));

    ASSERT_THAT(client->getPath(), Eq(ipcName));
    IpcClient moveAssignedClient;
    moveAssignedClient = std::move(*client);
    ASSERT_THAT(moveAssignedClient.getPath(), Eq(ipcName));
}

}  // namespace ipcclient_ut
}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    return retval;
}
