//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/ipc/IpcBase.hpp"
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
namespace ipcbase_ut
{

namespace
{
/// @brief Example payload structure
struct MyPayload
{
    int a;
    int b;
    MyPayload() = default;
    MyPayload(int f_a, int f_b) noexcept(true) : a(f_a), b(f_b)
    {
    }
};

static constexpr std::uint16_t maxNumberElements = 10;
using Socket = ipc::MockSocket<MyPayload>;
std::string ipcName = "myipcname";

class IpcSubclass : public ipc::IpcBase<MyPayload, maxNumberElements, Socket>
{
public:
    /// @brief Take over definitions from base class
    using Base = ipc::IpcBase<MyPayload, maxNumberElements, Socket>;
    using Base::isInitialized;
    using typename Base::EIpcPeekResult;
    IpcSubclass(std::unique_ptr<Socket> f_socket) : Base(std::move(f_socket))
    {
    }
    ~IpcSubclass() = default;
};

}  // namespace

/// @brief Unit Test of IpcBase class
///
/// @page IpcBaseUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IpcBase_UT
///      :id: TS_UT_IPCBASE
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
///          This unit test case is to verify the functionalities of IpcBase class.
///
///          Since the payload type and the maximum number of elements are only used by the pipc_sa::Socket class
///          (that is replaced here with a mock), those template parameters are fixed to a specific value as they have
///          no influence on the IpcBase class.
///
///      **Test Design**
///
///          Google test with mocked interface for dependent class pipc_sa::Socket.
///          Since IpcBase class has a protected constructor, it cannot be instantiated directly.
///          A subclass (here 'IpcSubclass') is created to test IpcBase.
///
///      **Test Method Rationales**
///
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | Method             | Test Method     | Details                           | Test case reference          |
///        +====================+=================+===================================+==============================+
///        | Constructor        | Interface       | | Private default constructor     | | Used in all test cases     |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | sendEmplace()      | Equivalence,    | | - success                       | | `VerifySendEmplace`_       |
///        |                    | Fault Injection,| | - failure                       | |                            |
///        |                    | Interface       | |   - socket not initialized      | | `VerifySendEmplace`_       |
///        |                    |                 | |   - socket returned error       | | `VerifySendEmplace`_       |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | peek()             | Equivalence,    | | - success                       | |                            |
///        |                    | Fault Injection,| |   - no data available           | | `VerifyPeek`_              |
///        |                    | Interface       | |   - data is available in Socket | | `VerifyPeek`_              |
///        |                    |                 | |   - socket not initialized      | | `VerifyPeek`_              |
///        |                    |                 | | - failure                       | |                            |
///        |                    |                 | |   - socket returns error        | | `VerifyPeek`_              |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | pop()              | Equivalence,    | | - success                       | | `VerifyPop`_               |
///        |                    | Fault Injection,| | - failure                       | |                            |
///        |                    | Interface       | |   - socket not initialized      | | `VerifyPop`_               |
///        |                    |                 | |   - socket returned error       | | `VerifyPop`_               |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | hasOverflow()      | Equivalence,    | | - has overflow                  | | `VerifyHasOverflow`_       |
///        |                    | Fault Injection,| | - has no overflow               | | `VerifyHasOverflow`_       |
///        |                    | Interface       | | - socket not initialized        | | `VerifyHasOverflow`_       |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///        | getPath()          | Interface       | | Forward to socket               | | `getPath_returnsIpcPath`_  |
///        +--------------------+-----------------+-----------------------------------+------------------------------+
///
///          As there are no dedicated requirements for IPC communication, requirements based testing method is not
///          applicable. Methods do not use numeric input values, therefore boundary testing is not applicable.
///          The template parameter `MaxNumberElements` is only forwarded to external class `Socket` which is mocked
///          here.
///
///      .. doxygenpage:: IpcBaseUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
namespace fixture
{
class IpcBase_UT : public ::testing::Test
{
};
}  // namespace fixture
using fixture::IpcBase_UT;

namespace
{
/// @brief Creates a new initialized IpcSubclass
/// @param [in] socket The socket to use for creating IpcSubclass
/// @return IpcSubclass
std::unique_ptr<IpcSubclass> getInitializedIpc(std::unique_ptr<Socket> socket)
{
    EXPECT_CALL(*socket, close).Times(1);

    std::unique_ptr<IpcSubclass> server = std::make_unique<IpcSubclass>(std::move(socket));
    server->isInitialized = true;

    return server;
}
}  // namespace

/// @page IpcBaseUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`destructor_closesInitializedSocket`
/// _`getPath_returnsIpcPath`
///
/// ========= ============================== ===============================
///   Case    Condition                      expected result
/// ========= ============================== ===============================
///     1     Invoke destructor              given socket is closed().
///     2     Invoke getPath()               given socket getName is called.
/// ========= ============================== ===============================
///
/// .. doxygennamespace:: tests::unittests::ipcbase_ut
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
///
/// @}

TEST_F(IpcBase_UT, destructor_closesInitializedSocket)
{
    std::unique_ptr<Socket> socket = std::make_unique<Socket>();
    EXPECT_CALL(*socket, close).Times(1);
    {
        IpcSubclass server{std::move(socket)};
        server.isInitialized = true;
    }
}

TEST_F(IpcBase_UT, getPath_returnsIpcPath)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, getName()).WillOnce(Return(pipc_sa::utils::StringView(ipcName.c_str())));

    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));
    EXPECT_THAT(server->getPath(), Eq(ipcName));
}

/// @page IpcBaseUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcBase::hasOverflow() "IpcBase::hasOverflow()"
/// implementation differentiates the following cases that are tested below:*
///
/// @verbatim embed:rst:leading-slashes
/// _`VerifyHasOverflow`
///
/// ========= ============================== ==============================
///   Case    Condition                       expected hasOverflow() result
/// ========= ============================== ==============================
///     1     Socket not initialized            false
///
///     2     Socket has overflow               true
///
///     3     Socket has no overflow            false
///
/// ========= ============================== ==============================
///
/// .. doxygennamespace:: tests::unittests::ipcbase_ut::overflow
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
/// @}

namespace overflow
{

TEST_F(IpcBase_UT, hasOverflow_1_returnsFalseIfSocketNotInitialized)
{
    std::unique_ptr<Socket> socket = std::make_unique<Socket>();
    EXPECT_CALL(*socket, getOverflowFlag()).Times(0);
    std::unique_ptr<IpcSubclass> server = std::make_unique<IpcSubclass>(std::move(socket));

    EXPECT_FALSE(server->hasOverflow());
}

TEST_F(IpcBase_UT, hasOverflow_2_3_returnsSocketOverflow)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, getOverflowFlag()).WillOnce(Return(false)).WillOnce(Return(true));
    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));

    EXPECT_FALSE(server->hasOverflow());
    EXPECT_TRUE(server->hasOverflow());
}
}  // namespace overflow

/// @page IpcBaseUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcBase::peek() "IpcBase::peek()"
/// implementation differentiates the following cases that are tested below:*
/// @verbatim embed:rst:leading-slashes
/// _`VerifyPeek`
///
/// ========= ============================== =======================
///   Case    Condition                       expected peek() result
/// ========= ============================== =======================
///     1     Socket not initialized            kNoDataToRead
///
///     2     No data available in Socket       kNoDataToRead
///
///     3     Data is available in Socket       kOk, Data returned
///
///     4     Socket returns an error           kIpcError
///
/// ========= ============================== =======================
///
/// .. doxygenenum:: bosch::vrte::saf::ipc::IpcBase::EIpcPeekResult
///    :project: Platform_Health_Management
///
/// .. doxygennamespace:: tests::unittests::ipcbase_ut::peek
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
/// @}

namespace peek
{

TEST_F(IpcBase_UT, peek_1_ReturnsNoDataWhenSocketNotInitialized)
{
    std::unique_ptr<Socket> socket = std::make_unique<Socket>();
    EXPECT_CALL(*socket, tryPeek).Times(0);
    std::unique_ptr<IpcSubclass> server = std::make_unique<IpcSubclass>(std::move(socket));

    MyPayload* payload;
    EXPECT_THAT(server->peek(payload), Eq(IpcSubclass::EIpcPeekResult::kNoDataToRead));
}

TEST_F(IpcBase_UT, peek_2_ReturnsNoDataWhenSocketEmpty)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, tryPeek).WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));
    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));

    MyPayload* payload;
    EXPECT_THAT(server->peek(payload), Eq(IpcSubclass::EIpcPeekResult::kNoDataToRead));
}

TEST_F(IpcBase_UT, peek_3_ReturnsElementWhenSocketReady)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    MyPayload returnedPayload;
    returnedPayload.a = 1;
    returnedPayload.b = 2;
    EXPECT_CALL(*mySocket, tryPeek)
        .WillOnce(Invoke(
            [&](auto& a, auto& b)
            {
                a = returnedPayload.a;
                b = returnedPayload.b;
                return pipc_sa::ReturnCode::kOk;
            }));
    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));

    MyPayload* payload{nullptr};
    EXPECT_THAT(server->peek(payload), Eq(IpcSubclass::EIpcPeekResult::kOk));
    EXPECT_THAT(payload->a, Eq(returnedPayload.a));
    EXPECT_THAT(payload->b, Eq(returnedPayload.b));
}

TEST_F(IpcBase_UT, peek_4_ReturnsErrorWhenSocketReturnsError)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, tryPeek).WillOnce(Return(pipc_sa::ReturnCode::kQueueStateCorrupt));
    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));

    MyPayload* payload;
    EXPECT_THAT(server->peek(payload), Eq(IpcSubclass::EIpcPeekResult::kIpcError));
}

}  // namespace peek

/// @page IpcBaseUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcBase::pop() "IpcBase::pop()"
/// implementation differentiates the following cases that are tested below:*
/// @verbatim embed:rst:leading-slashes
/// _`VerifyPop`
///
/// ========= ============================== =======================
///   Case    Condition                       expected pop() result
/// ========= ============================== =======================
///     1     Socket not initialized            false
///
///     2     Element successfully removed      true
///
///     3     Socket returned an error          false
///
/// ========= ============================== =======================
///
/// .. doxygennamespace:: tests::unittests::ipcbase_ut::pop
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
/// @}

namespace pop
{

TEST_F(IpcBase_UT, pop_1_ReturnsFalseWhenSocketNotInitialized)
{
    std::unique_ptr<Socket> socket = std::make_unique<Socket>();
    EXPECT_CALL(*socket, tryPop).Times(0);
    std::unique_ptr<IpcSubclass> server = std::make_unique<IpcSubclass>(std::move(socket));

    ASSERT_FALSE(server->pop());
}

TEST_F(IpcBase_UT, pop_2_3_ForwardsSocketResult)
{
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, tryPop)
        .WillOnce(Return(pipc_sa::ReturnCode::kOk))
        .WillOnce(Return(pipc_sa::ReturnCode::kGeneralError));

    std::unique_ptr<IpcSubclass> server = getInitializedIpc(std::move(mySocket));
    EXPECT_THAT(server->pop(), Eq(true));
    EXPECT_THAT(server->pop(), Eq(false));
}

}  // namespace pop

/// @page IpcBaseUnitTestCases
/// @{
/// *@ref bosch::vrte::saf::ipc::IpcBase::sendEmplace() "IpcBase::sendEmplace()"
/// implementation differentiates the following cases that are tested below:*
/// @verbatim embed:rst:leading-slashes
/// _`VerifySendEmplace`
///
/// ========= ============================== ===============================
///   Case    Condition                       expected sendEmplace() result
/// ========= ============================== ===============================
///     1     Socket not initialized            false
///
///     2     Element successfully sent         true
///
///     3     Socket returned an error          false
///
/// ========= ============================== ===============================
///
/// .. doxygennamespace:: tests::unittests::ipcbase_ut::send
///     :project: Platform_Health_Management
///     :content-only:
///
/// @endverbatim
/// @}

namespace send
{

TEST_F(IpcBase_UT, sendEmplace_1_ReturnsFalseIfUninitialized)
{
    const int a = 10;
    const int b = 20;
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, trySendEmplace_redirect(a, b)).Times(0);
    std::unique_ptr<IpcSubclass> client = std::make_unique<IpcSubclass>(std::move(mySocket));

    EXPECT_FALSE(client->sendEmplace(a, b));
}

TEST_F(IpcBase_UT, sendEmplace_2_3_forwardsPayloadToSocket)
{
    const int a = 10;
    const int b = 20;
    std::unique_ptr<Socket> mySocket = std::make_unique<Socket>();
    EXPECT_CALL(*mySocket, trySendEmplace_redirect(a, b))
        .WillOnce(Return(pipc_sa::ReturnCode::kOk))
        .WillOnce(Return(pipc_sa::ReturnCode::kGeneralError));

    auto client = getInitializedIpc(std::move(mySocket));
    EXPECT_TRUE(client->sendEmplace(a, b));
    EXPECT_FALSE(client->sendEmplace(a, b));
}

}  // namespace send

}  // namespace ipcbase_ut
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
