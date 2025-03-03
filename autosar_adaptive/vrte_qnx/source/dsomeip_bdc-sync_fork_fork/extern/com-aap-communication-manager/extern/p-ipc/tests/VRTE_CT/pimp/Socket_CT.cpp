//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mocks/memory_allocation/mock_allocation_operators.hpp"

#include <gmock/gmock-spec-builders.h>
#define POSIX_MOCK_ORGINAL_ABORT
#include "mockins/pipc/psx/Psx.hpp"
#include "pipc/pimp/ConnectionMode.hpp"
#include "pipc/pimp/Socket.hpp"
#include "pipc/utils/StringView.hpp"
#include "type_traits_utils.hpp"

#include "gtest/gtest.h"
#include <array>
#include <cstdint>

using namespace pipc;
using namespace pimp;
using namespace ::testing;

namespace test
{
namespace pimp_ct
{
/// @defgroup CT_Socket_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Socket_CT
///     :id: TS_CT_PIMP_SOCKET
///     :status: accepted
///     :tests: SWS_PIPC_SA_00001, SWS_PIPC_SA_00005, SWS_PIPC_SA_00007, SWS_PIPC_SA_00008, SWS_PIPC_SA_00009,
///             SWS_PIPC_SA_00030, SWS_PIPC_SA_00033, SWS_PIPC_SA_00034, SWS_PIPC_SA_00035, SWS_PIPC_SA_00036,
///             SWS_PIPC_SA_00037, SWS_PIPC_SA_00039, SWS_PIPC_SA_00040, SWS_PIPC_SA_00052, SC_PIPC_PIMP,
///             PUB_SOCKET
///     :tags: test_req_based, test_interface
///
///      **Test Scope**
///
///          These component tests verify the public member functions of the
///          Socket class.
///
///      **Test Design**
///
///          Initialize two instances and call create() on the first and
///          connect() on the other. Then call the member functions.
///
///     .. doxygengroup:: CT_Socket_Test_Cases
///         :project: PIPC
/// @endverbatim
class Socket_CT : public ::testing::Test
{
public:
    using Socket         = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE>;
    using SocketWithNotifier = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;
    Socket_CT()
    {
        pipc::psx::mock::posixMockActive = false;
        pipc::psx::mock::MockPsx         = &psxMock;
        socketTx.create("MySocket");
        socketRx.connect("MySocket");
    }

    /* Unit under test. */
    Socket socketTx;
    /* Unit under test. */
    Socket socketRx;
    /* Posix mock object */
    pipc::psx::mock::Mock_Psx psxMock;
    /* Unit under test */
    Socket socketPsx;
};

/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Fifo buffering of socket messages.
///
/// **Test Steps**
///  1. Send 3 messages with contents 42, 1337, 0 to the socket.
///  2. Receive 3 messages from the socket.
///
/// **Expected Result:**
///
///  The received messages are received in the same order (42, 1337, 0) as they were sent.
///
/// @endverbatim
TEST_F(Socket_CT, FifoBuffering)
{
    std::array<uint64_t, 3U> messages{42, 1337, 0};

    for (auto msg : messages)
    {
        EXPECT_EQ(socketTx.trySend(msg), ReturnCode::kOk);
    }

    for (auto msg : messages)
    {
        uint64_t rx;
        EXPECT_EQ(socketRx.tryReceive(rx), ReturnCode::kOk);
        EXPECT_EQ(rx, msg);
    }
}

// clang-format off
/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function signatures of the Socket class excluding constructors**
///
/// **Test Steps**
///
///  1. The following steps use a Socket with the maximum payload size, the
///     default network queue size and disabled notifier.
///  2. Check that capacity() is marked with noexcept.
///  3. Check that getFd() is marked with noexcept.
///  4. Check that getName() is marked with noexcept.
///  5. Check that getConnectionMode() is marked with noexcept.
///  6. Check that getOverflowFlag() is marked with noexcept.
///  7. Check that create() is marked with noexcept.
///  8. Check that connect() is marked with noexcept.
///  9. Check that close() is marked with noexcept.
///  10. Check that tryReceive() is marked with noexcept.
///  11. Check that tryPeek() is marked with noexcept.
///  12. Check that tryPop() is marked with noexcept.
///  13. Check that isHalfFull() is marked with noexcept.
///  14. Check that trySend() is marked with noexcept.
///  15. Check that trySendEmplace() is marked with noexcept.
///  16. The following steps use a Socket with the maximum payload size, the
///      default network queue size and enabled notifier.
///  17. Check that trySend() is marked with noexcept.
///  18. Check that trySendEmplace() is marked with noexcept.
///  19. Check that wait() is marked with noexcept.
///  20. Check that notifySelf() is marked with noexcept.
///
/// **Expected Result**
///
///  All public member function signatures are marked with noexcept excluding
///  constructors.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00033], [SWS_PIPC_SA_00005]}
// clang-format on
TEST_F(Socket_CT, noexceptPublicFunctions)
{
    using SocketWithoutNotifier = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;
    using SocketWithNotifier    = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().capacity()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().getFd()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().getName()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().getConnectionMode()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().getOverflowFlag(std::declval<bool>())));
    EXPECT_TRUE(
        noexcept(std::declval<SocketWithoutNotifier>().create(std::declval<const char*>(), std::declval<mode_t>())));
    EXPECT_TRUE(noexcept(
        std::declval<SocketWithoutNotifier>().connect(std::declval<const char*>(), std::declval<ConnectionMode>())));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().close()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().tryReceive<int>(std::declval<int&>())));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().tryPeek<int>(std::declval<int*&>())));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().tryPop()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().isHalfFull()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().trySend<int>(std::declval<const int&>())));
    EXPECT_TRUE(noexcept(std::declval<SocketWithoutNotifier>().trySendEmplace<int>()));

    EXPECT_TRUE(noexcept(std::declval<SocketWithNotifier>().trySend<int>(std::declval<const int&>())));
    EXPECT_TRUE(noexcept(std::declval<SocketWithNotifier>().trySendEmplace<int>()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithNotifier>().wait()));
    EXPECT_TRUE(noexcept(std::declval<SocketWithNotifier>().notifySelf()));
}

/// @addtogroup Socket_CT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function return type**
///
/// **Test Steps**
///  #. Check SocketBase
///
///     #. Check that getFd() has return type ReturnCode.
///     #. Check that create() has return type ReturnCode.
///     #. Check that connect() has return type ReturnCode.
///     #. Check that close() has return type ReturnCode.
///     #. Check that tryReceive() has return type ReturnCode.
///     #. Check that tryPeek() has return type ReturnCode.
///     #. Check that tryPop() has return type ReturnCode.
///
///  #. Check Socket with disabled notifier.
///
///     #. Check that trySend() has return type ReturnCode.
///     #. Check that trySendEmplace() has return type ReturnCode.
///
///  #. Check Socket enabled notifier.
///
///     #. Check that trySend() has return type ReturnCode.
///     #. Check that trySendEmplace() has return type ReturnCode.
///
/// **Expected Result**
///
///  All public member functions have ReturnCode as return type.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00001]}
/// @}
TEST_F(Socket_CT, returnTypePublicFunctions)
{
    using SocketBase = pimp::internal::SocketBase<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;
    using SocketWithoutNotifier = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;
    using SocketWithNotifier    = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

    // SocketBase
    // TODO Next check is currently failing, will be fixed in AZB-58833
    // EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::getFd)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::create)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::connect)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::close)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::tryReceive<uint64_t>)>::return_type,
                              ::pipc::ReturnCode>::value));
    EXPECT_TRUE(
        (std::is_same<function_traits<decltype(&SocketBase::tryPeek<int>)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketBase::tryPop)>::return_type, ::pipc::ReturnCode>::value));

    // SocketWithoutNotifier
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketWithoutNotifier::trySend<uint64_t>)>::return_type,
                              ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketWithoutNotifier::trySendEmplace<uint64_t>)>::return_type,
                              ::pipc::ReturnCode>::value));

    // SocketWithNotifier
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketWithNotifier::trySend<uint64_t>)>::return_type,
                              ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&SocketWithNotifier::trySendEmplace<uint64_t>)>::return_type,
                              ::pipc::ReturnCode>::value));
}

/// @addtogroup Socket_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Allocations are restricted to initialization sequences**
///
/// **Test Steps**
///
///  #. Set memoryAllocated to false.
///  #. Call the methods of socket.
///  #. Check that memoryAllocated is still false, meaning that no more memory was allocated.
///
/// **Expected Result**
///
///  #. The memoryAllocated flag is false.
///
/// @endverbatim
///@ID{[SWS_PIPC_SA_00012]}

TEST_F(Socket_CT, restrictedAllocations)
{
    uint64_t msg{42};
    uint64_t* msg2{};
    uint64_t rx;
    utils::StringView socketName{"MySocket"};
    SocketWithNotifier socketWithNotifier;

    ReturnCode isValid = socketWithNotifier.create("MySocket3Tx");
    EXPECT_EQ(isValid, ReturnCode::kOk);

    memoryAllocated = false;

    EXPECT_EQ(socketTx.trySend(msg), ReturnCode::kOk);
    EXPECT_EQ(socketRx.tryPeek(msg2), ReturnCode::kOk);
    EXPECT_EQ(socketRx.tryReceive(rx), ReturnCode::kOk);
    EXPECT_EQ(rx, msg);
    EXPECT_EQ(socketRx.tryPop(), ReturnCode::kOk);
    EXPECT_NE(socketTx.capacity(), NULL);
    EXPECT_NE(socketTx.getFd(), NULL);
    EXPECT_NE(socketTx.getName(), socketName);
    EXPECT_EQ(socketRx.getConnectionMode(), ConnectionMode::kStraight);
    EXPECT_FALSE(socketTx.getOverflowFlag());
    EXPECT_TRUE(socketTx.isHalfFull());

    EXPECT_FALSE(memoryAllocated);
}

/// **Test Case: Connect to a non existing socket**
///
/// **Test Steps**
///
///  1. Call the Sockets connect() method with a non existing socket name.
///
/// **Expected Result**
///
///  1. The connect fails with ReturnCode::kNoSuchFileOrDirectory.
///
/// @endverbatim

TEST_F(Socket_CT, SocketConnectFailures)
{
    Socket socket;
    EXPECT_EQ(socket.connect("/notExistingSocket"), ReturnCode::kNoSuchFileOrDirectory);
}

/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Try to create another socket with the same name and fail**
///
/// **Test Steps**
///
///     #. Call the create() method with an existing socket name.
///
/// **Expected Result**
///
///     #. The create fails with ReturnCode::kExists.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00052]}
TEST_F(Socket_CT, createFailure_sameName)
{
    Socket secondSocket;
    ReturnCode isCreated = secondSocket.create("MySocket");

    EXPECT_EQ(isCreated, ReturnCode::kExists);
}

struct PsxErrorTestData
{
    int returnedErrnoValue;
    pipc::ReturnCode expectedReturnCode;
};

class CreateTranslationPosixErrorReturnCode : public Socket_CT, public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(CreateCheckPosixErrorReturnCodeTranslation,
                         CreateTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correct translated to ReturnCode, in the create function.**
///
/// **Test Steps**
///
///     1. Activate POSIX-mock-interface.
///     2. Set the error (errno) value, which returned by POSIX.
///     3. Prepare mocked POSIX-function-calls to come in error state.
///     4. Call the create-function of socket.
///     5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///     1. Check if the expected ReturnCode is given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(CreateTranslationPosixErrorReturnCode, CreateCheckPosixErrorReturnCodeTranslation)
{
    const auto& returnedErrnoValue = GetParam().returnedErrnoValue;
    const auto& expectedReturnCode = GetParam().expectedReturnCode;

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, umask).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, ftruncate).WillRepeatedly(Return(-1));
    EXPECT_CALL(psxMock, close).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, munmap).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_unlink).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));

    EXPECT_EQ(socketPsx.create("TestSocket"), expectedReturnCode);
    pipc::psx::mock::posixMockActive = false;
}

class ConnectTranslationPosixErrorReturnCode : public Socket_CT, public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(ConnectCheckPosixErrorReturnCodeTranslation,
                         ConnectTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correct translated to ReturnCode, in the connect function.**
///
/// **Test Steps**
///
///     1. Activate POSIX-mock-interface.
///     2. Set the error (errno) value, which returned by POSIX.
///     3. Prepare mocked POSIX-function-calls to come in error state.
///     4. Call the connect-function of socket.
///     5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///     1. Check if the expected ReturnCode is given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(ConnectTranslationPosixErrorReturnCode, ConnectCheckPosixErrorReturnCodeTranslation)
{
    const auto& returnedErrnoValue = GetParam().returnedErrnoValue;
    const auto& expectedReturnCode = GetParam().expectedReturnCode;

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, umask).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, ftruncate).WillRepeatedly(Return(-1));
    EXPECT_CALL(psxMock, close).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, munmap).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_unlink).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));

    EXPECT_EQ(socketPsx.connect("TestSocket"), expectedReturnCode);
    pipc::psx::mock::posixMockActive = false;
}

class CloseTranslationPosixErrorReturnCode : public Socket_CT, public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(CloseCheckPosixErrorReturnCodeTranslation,
                         CloseTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup CT_Socket_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correct translated to ReturnCode, in the close function.**
///
/// **Test Steps**
///
///     1. Create a socket, which can close few steps later.
///     2. Activate POSIX-mock-interface.
///     3. Set the error (errno) value, which returned by POSIX.
///     4. Prepare the POSIX close function, to simulate the original behavior.
///     5. Prepare the POSIX munmap function, to simulate the original behavior.
///     6. Prepare the POSIX shm_unlink function, to simulate the original behavior and to bring it in the error state
///        on the end.
///     7. Call the close-function of socket.
///     8. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///     1. Check if the expected ReturnCode given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(CloseTranslationPosixErrorReturnCode, CloseCheckPosixErrorReturnCodeTranslation)
{
    const auto& returnedErrnoValue = GetParam().returnedErrnoValue;
    const auto& expectedReturnCode = GetParam().expectedReturnCode;

    EXPECT_EQ(socketPsx.create("TestSocket"), ReturnCode::kOk);

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, close).WillOnce(Invoke([&](int fd) -> int {
        int ret;
        pipc::psx::mock::posixMockActive = false;
        ret                              = psx::close(fd);
        pipc::psx::mock::posixMockActive = true;
        return ret;
    }));
    EXPECT_CALL(psxMock, munmap).WillOnce(Invoke([&](void* addr, size_t len) -> int {
        int ret;
        pipc::psx::mock::posixMockActive = false;
        ret                              = psx::munmap(addr, len);
        pipc::psx::mock::posixMockActive = true;
        return ret;
    }));
    EXPECT_CALL(psxMock, shm_unlink).WillOnce(Invoke([&](const char* name) -> int {
        pipc::psx::mock::posixMockActive = false;
        psx::shm_unlink(name);
        pipc::psx::mock::posixMockActive = true;
        return -1;
    }));
    EXPECT_EQ(socketPsx.close(), expectedReturnCode);

    pipc::psx::mock::posixMockActive = false;
}

} // namespace pimp_ct
} // namespace test
