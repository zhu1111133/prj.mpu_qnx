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
/// @file      IpcServer_UT.cpp
/// @brief     This unit test case is to verify the IpcServer implementation.
//===============================================================================

#include "bosch/vrte/saf/ipc/IpcServer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "pipc/MockSocket.hpp"
#include "pipc_sa/utils/StringView.hpp"
#include "posix/MockSharedMemoryLibrary.h"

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
namespace ipcserver_ut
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
int mode = 0777;
using Socket = ipc::MockSocket<MyPayload>;
using IpcServer = ipc::IpcServer<MyPayload, maxNumberElements, Socket>;
}  // namespace

/// @brief Unit Test of IpcServer class
///
/// @page IpcServerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IpcServer_UT
///      :id: TS_UT_IPCSERVER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IPC
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of IpcServer class.
///
///      **Test Design**
///
///          Google test with mocked interface for dependent class pipc_sa::Socket
///
///      **Test Method Rationales**
///
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | Method             | Test Method     | Details                     | Test case reference                |
///        +====================+=================+=============================+====================================+
///        | Constructor        | Interface       | | None                      | | Used in all test cases           |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | Move assignment    | Interface       | | None                      | | `VerifyIpcServerMoveAssignment`_ |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | init()             | Equivalence,    | | - success                 | | `VerifyIpcServerInit`_           |
///        |                    | Fault Injection,| | - failure                 | |                                  |
///        |                    | Interface       | |   - creation failed       | | `VerifyIpcServerInit`_           |
///        |                    |                 | |   - memory already exists | | `VerifyIpcServerInit`_           |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///        | setAccessRights()  | Interface       | | None                      | | `VerifySetAccessRights`_         |
///        | (dummy)            |                 | |                           | |                                  |
///        +--------------------+-----------------+-----------------------------+------------------------------------+
///
///          As there are no dedicated requirements for this ipc abstraction, requirements based testing method is not
///          applicable.
///          The Parameters ipcName and mode of method IpcServer::init() are only forwarded to mocked elements.
///          Therefore, boundary testing is not beneficial here.
///          The inherited methods from base class are not tested here as they are already tested in base class.
///
///      **Test Cases**
///
///      .. doxygenpage:: IpcServerUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
namespace fixture
{
class IpcServer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        // By default, shm_open call shall fail
        mockReturnShmOpen = -1;
    }
};
}  // namespace fixture
using fixture::IpcServer_UT;

/// @page IpcServerUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcServer::init() "IpcServer::init()"
/// implementation differentiates the following cases that are tested below:*
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIpcServerInit`
///
/// ========= ============================== =======================
///   Case    Condition                       expected init() result
/// ========= ============================== =======================
///     1     Socket creation succeeds          true
///
///     2     Socket creation fails             false
///
///     3     Shared memory already exists      false
///
/// ========= ============================== =======================
///
/// .. doxygennamespace:: tests::unittests::ipcserver_ut::init
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
///
/// @}
namespace init
{

TEST_F(IpcServer_UT, init_1_createsSocketSuccessfully)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, create(StrEq(ipcName.c_str()), mode)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(*mySocket, close).Times(1);

    IpcServer server(std::move(mySocket));
    EXPECT_TRUE(server.init(ipcName, mode));
}

TEST_F(IpcServer_UT, init_2_returnsSocketError)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, create(_, _)).WillOnce(Return(pipc_sa::ReturnCode::kGeneralError));

    IpcServer server(std::move(mySocket));
    EXPECT_FALSE(server.init(ipcName, mode));
}

TEST_F(IpcServer_UT, init_3_failsIfSharedMemoryAlreadyExists)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, create(_, _)).Times(0);

    IpcServer server(std::move(mySocket));
    mockReturnShmOpen = 0;
    EXPECT_FALSE(server.init(ipcName, mode));
}
}  // namespace init

/// @page IpcServerUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcServer::setAccessRights() "IpcServer::setAccessRights()"
/// no functionality yet (API only introduced for architecture)*
/// @verbatim embed:rst:leading-slashes
/// _`VerifySetAccessRights`
///
/// ========= ============================== ========================
///   Case    Condition                      setAccessRights() result
/// ========= ============================== ========================
///   Setup   Successful init() of IPC
///     1     Set access rights for uid: 0   false
/// ========= ============================== ========================
///
/// .. doxygennamespace:: tests::unittests::ipcserver_ut::access_rights
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
///
/// @}
namespace access_rights
{
TEST_F(IpcServer_UT, setAccessRights)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, create(StrEq(ipcName.c_str()), mode)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(*mySocket, close).Times(1);

    IpcServer server(std::move(mySocket));
    ASSERT_TRUE(server.init(ipcName, mode));
    EXPECT_FALSE(server.setAccessRights(0));
}
}  // namespace access_rights

/// @page IpcServerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyIpcServerMoveAssignment`
///
/// .. doxygennamespace:: tests::unittests::ipcserver_ut
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
///
/// @}

TEST_F(IpcServer_UT, canBeMoveAssigned)
{
    std::unique_ptr<Socket> socket = std::make_unique<Socket>();
    EXPECT_CALL(*socket, create(_, _)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(*socket, getName()).WillRepeatedly(Return(pipc_sa::utils::StringView(ipcName.c_str())));
    EXPECT_CALL(*socket, close).Times(1);

    IpcServer server(std::move(socket));
    EXPECT_TRUE(server.init(ipcName, mode));

    IpcServer moveCreatedServer;
    moveCreatedServer = std::move(server);
    EXPECT_THAT(moveCreatedServer.getPath(), Eq(ipcName));
}

}  // namespace ipcserver_ut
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
