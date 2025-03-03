//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// PIPC mockins
#include "mockins/pipc/shmem/Mapping.hpp"
//
#include "DataContainer.hpp"

#define private public
#define protected public
#include "pipc/pimp/Socket.hpp"
#undef private
#undef protected
// #include "pipc/transport/Message.hpp"

#include "pipc/utils/FixedString.hpp"

#include "gtest/gtest.h"
#include <iostream>

#define DATA_CONTAINER DataContainer<16>

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), ReturnCode::kGeneralError)

using namespace pipc;
using namespace pimp;
using namespace ::testing;

namespace test
{
namespace pimp_ut
{
/// @defgroup Socket_With_Notifier_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SocketWithNotifier_UT
///     :id: TS_UT_SocketWithNotifier
///     :status: accepted
///     :tests: SWS_PIPC_SA_00004, SWS_PIPC_SA_00017, SWS_PIPC_SA_00021, SWS_PIPC_SA_00030, SWS_PIPC_SA_00033,
///             SWS_PIPC_SA_00034, SWS_PIPC_SA_00035, SWS_PIPC_SA_00036, SWS_PIPC_SA_00037, SWS_PIPC_SA_00038,
///             SWS_PIPC_SA_00040, SWS_PIPC_SA_00039, SC_PIPC_PIMP
///     :tags: test_equi_class, test_req_based, test_boundary, test_interface
///
///     - int pipc::pimp::internal::SocketBase::getFd() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getFd* is a public function of the SocketBase class and it is tested
///
///     - utils::StringView pipc::pimp::internal::SocketBase::getName() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getName* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::create(const char\* name, mode_t mode = 0600U) noexcept
///         - equivalence classes testing: applicable, *valid* values are in scope
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *create* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::close() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *close* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::connect(const char\* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
///         - equivalence classes testing: applicable, all connection modes tested (kStraight, kCrossover, kLoopback)
///         - boundary testing: applicable, tested corner case with invalid connection mode
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *connect* is a public function of SocketBase class and it is tested
///
///     - ConnectionMode pipc::pimp::internal::SocketBase::getConnectionMode() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getConnectionMode* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryPeek(T\*& val) noexcept
///         - equivalence classes testing: applicable, only *valid* values and *size_t \** type values tested
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *tryPeek* is a public function of the SocketBase class and it is tested
///
///     -  ReturnCode pipc::pimp::Socket\<MaxPayload, N, true\>::trySend(const T& val) noexcept
///         - equivalence classes testing: applicable, only *valid* values and *size_t* type values tested
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *trySend* is a public function of the Socket\<MaxPayload, N, true\> class and it is tested
///
///     - bool pipc::pimp::internal::SocketBase::getOverflowFlag(bool reset = false) noexcept
///         - equivalence classes testing: applicable, both true and false values used and tested
///         - boundary testing: applicable, tested in different scenarios
///             - socket queue empty
///             - socket queue almost full
///             - socket queue full
///             - socket queue overflown
///
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getOverflowFlag* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryReceive(T& val) noexcept
///         - equivalence classes testing: applicable, ony *valid* and *size_t* type values tested
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *tryReceive* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryPop() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements presents, extensive testing in COM
///         - interface testing: applicable, *tryPop* is a public function of the SocketBase class and it is tested
///
///     - bool pipc::pimp::internal::SocketBase::isHalfFull() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: applicable, tested in different scenarios
///             - socket queue empty
///             - socket queue almost half full
///             - socket queue half full
///             - socket queue tail \> head
///
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *isHalfFull* is a public function of the SocketBase class and it is tested
///
///     - void pipc::pimp::internal::SocketBase::notifySelf() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testingL applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *notifySelf* is a public function of the SocketBase class and it is tested
///
///     - void pipc::pimp::internal::SocketBase::wait() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testingL applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *wait* is a public function of the SocketBase class and it is tested
///
///     .. doxygengroup:: Socket_With_Notifier_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SocketWithNotifier_UT : public testing::Test
{
public:
    using Socket = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

    SocketWithNotifier_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.data(), 0600);
    }

    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true> channelPair;
    /** @brief Name of the socket. */
    utils::FixedString<16> name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getFd**
///
/// **Test Steps**
///     #. Call getFd()
///
/// **Expected Result:**
///     #. Call of getFd() was successful
///     #. Returned value is 42
///
/// @endverbatim
TEST_F(SocketWithNotifier_UT, getFd)
{
    EXPECT_CALL(socket.mapping_, getFd).WillOnce(Return(42));
    EXPECT_EQ(socket.getFd(), 42);
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getName.**
///
/// **Test Steps**
///     #. Call getName()
///
/// **Expected Result:**
///     #. Call of getName() was successful
///     #. Returned value is \"MySocket\"
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, getName)
{
    EXPECT_CALL(socket.mapping_, getName).WillOnce(Return(utils::StringView(name.data())));
    EXPECT_EQ(socket.getName(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to create.**
///
/// **Test Steps**
///     #. Call create(name.data()) the name beeing \"MySocket\" 
///
/// **Expected Result:**
///     #. Call was unsuccessful, due to the expect call settings, returning kGeneralError
///     #. Returned value is kGeneralError
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, create)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.data()));
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to close.**
///
/// **Test Steps**
///     #. Call close()
///
/// **Expected Result:**
///     #. Call was successful, socket is closed
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, close)
{
    EXPECT_CALL(socket.mapping_, close());
    socket.close();
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to connect.**
///
/// **Test Steps**
///     #. Declare another socket variable named otherSocket
///     #. Connect to the main socket and set connectionMode to kStraight
///     #. Check that the connectionMode is kStraight and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to kCrossover
///     #. Check that the connectionMode is kCrossover and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to kLoopback
///     #. Check that the connectionMode is kLoopback and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to an invalid value
///     #. Check that the connection was not successful and the returnCode is kGeneralError
///     #. Connect to the main socket and set connectionMode to kLoopback
///     #. Check that the connection was not successful due to failure in Mapping::open() and the returnCode is kGeneralError
///        
/// **Expected Result:**
///     #. The test passes and the behaviour of the socket is the expected one detailed in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, connect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kStraight));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kCrossover));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kLoopBack));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), static_cast<ConnectionMode>(42U)));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), ConnectionMode::kLoopBack));
    }
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls related to sending and receiving messages**
///
/// **Test Steps**
///     #. Declare and initialize size_t *msg* with value 0
///     #. Declare size_t\* *msgPtr*
///     #. Try to peek, expect the returnCode to be kQueueEmpty
///     #. Emplace the *msg* in the channelPair.ch1.queue
///     #. Try to send the message without notifying, expect the returnCode to be kOk
///     #. Fill the socket to the maximum capacity (128 elements)
///     #. Call getOverflowFlag(), expect the return to be false
///     #. Add one more element to the socket, overflowing it
///     #. Call getOverflowFlag(), expect the return to be true
///     #. Call tryPeek() saving the valued in *msgPtr*, expect the value of *msgPtr* to be 0
///     #. Call tryReceive(), saving the value in *msg*, expect the valued of *msg* to be 0
///     #. Call getOverflowFlag(), expect the return to still be true
///     #. Call tryPop() without saving the value, expect te returnCode to be kOk
///     #. Call tryReceive(), saving the value in *msg*, expect the value of *msg* to be 2 since we skipped one value
///     #. Call getOverflowFlag(), expect the return to still be true
///     #. Call getOverflowFlag(true), resetting the overflowFlag, expect the return to be true
///     #. Call getOverflowFlag(), expect te return to be false
///
/// **Expected Result:**
///     #. The test passes and the behaviour of the socket is the expected one detailed in test steps
///
/// @endverbatim
TEST_F(SocketWithNotifier_UT, SendAndReceive)
{
    size_t msg = 0;
    size_t* msgPtr;

    ASSERT_EQ(socket.tryPeek(msgPtr), ReturnCode::kQueueEmpty);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    // Send one message without notifying
    PIPC_EXPECT_OK(socket.trySend(msg));

    // Fill the socket until it overflows
    for (size_t i = 1; i < socket.capacity(); i++)
    {
        msg = i;
        PIPC_EXPECT_OK(socket.trySend(msg));
        ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    }

    ASSERT_FALSE(socket.getOverflowFlag());
    ASSERT_EQ(socket.trySend(msg), ReturnCode::kQueueFull);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kQueueFull);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Peeking should reveal the first message
    PIPC_EXPECT_OK(socket.tryPeek(msgPtr));
    ASSERT_EQ(*msgPtr, 0);

    // Receive one message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 0U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Pop without looking and check next received message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryPop());
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 2U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Double-check that the overflow flag gets read and reset properly
    ASSERT_TRUE(socket.getOverflowFlag(true));
    ASSERT_FALSE(socket.getOverflowFlag());
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call notifySelf and then immediately wait.**
///
/// **Test Steps**
///     #. Call notifySelf()
///     #. Call wait()
///
/// **Expected Result:**
///     #. The test succeeds if it finishes, otherwise it would be blocked forever.     
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, NotifySelfAndWait)
{
    socket.notifySelf();
    socket.wait();
}

/// @addtogroup Socket_With_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call isHalfFull**
///
/// **Test Steps**
///     #. Call isHalfFull() with no elements in the socket queue, expect the return to be false
///     #. Fill the socket queue with elements (128/2 elements) to be almost half full
///     #. Call isHalfFull() with almost half of the capacity filled, expect the return to be false
///     #. Add one more element to the socket queue so that the socket queue is half full
///     #. Call isHalfFull() with half of the capacity filled, expect the return to be true
///     #. Pop one element from the socket queue so that the socket queue is almost half full
///     #. Call isHalfFull() with almost half of the capacity filled, expect the return to be false
///     #. Pop 50 elements from the queue and push 70 element into the queue so that tail \> head
///     #. Call isHalfFull(), expect the return to be true
///
/// **Expected Result:**
///     #. The test passes and the behaviour of the socket is the expected one detailed in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithNotifier_UT, isHalfFull)
{
    EXPECT_FALSE(socket.isHalfFull());
    for (size_t i = 0; i < PIPC_NETWORK_QUEUE_SIZE / 2; i++)
    {
        channelPair.ch0.queue.try_emplace<size_t>(i);
    }
    // isHalfFull should still return false
    EXPECT_FALSE(socket.isHalfFull());

    // push one more element; isHalfFull should now return true
    channelPair.ch0.queue.try_emplace<size_t>(1);
    EXPECT_TRUE(socket.isHalfFull());

    // pop one element; isHalfFull should now return false
    channelPair.ch0.queue.try_pop();
    EXPECT_FALSE(socket.isHalfFull());

    // pop 50 elements and push 70 elements, so that tail > head
    for (size_t i = 0; i < 50; i++)
    {
        channelPair.ch0.queue.try_pop();
    }
    for (size_t i = 0; i < 70; i++)
    {
        channelPair.ch0.queue.try_emplace<size_t>(i);
    }
    EXPECT_TRUE(socket.isHalfFull());
}

/// @defgroup Socket_Without_Notifier_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SocketWithoutNotifier_UT
///     :id: TS_UT_SocketWithoutNotifier
///     :status: accepted
///     :tests: SWS_PIPC_SA_00006, SWS_PIPC_SA_00017, SWS_PIPC_SA_00030
///     :tags: test_equi_class, test_req_based, test_boundary, test_interface
///
///     - int pipc::pimp::internal::SocketBase::getFd() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getFd* is a public function of the SocketBase class and it is tested
///
///     - utils::StringView pipc::pimp::internal::SocketBase::getName() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getName* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::create(const char\* name, mode_t mode = 0600U) noexcept
///         - equivalence classes testing: applicable, *valid* values are in scope
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *create* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::close() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *close* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::connect(const char\* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
///         - equivalence classes testing: applicable, all connection modes tested (kStraight, kCrossover, kLoopback)
///         - boundary testing: applicable, tested corner case with invalid connection mode
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *connect* is a public function of SocketBase class and it is tested
///
///     - ConnectionMode pipc::pimp::internal::SocketBase::getConnectionMode() const noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getConnectionMode* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryPeek(T\*& val) noexcept
///         - equivalence classes testing: applicable, only *valid* values and *size_t \** type values tested
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *tryPeek* is a public function of the SocketBase class and it is tested
///
///     -  ReturnCode pipc::pimp::Socket\<MaxPayload, N, false\>::trySend(const T& val) noexcept
///         - equivalence classes testing: applicable, only *valid* values and *size_t* type values tested
///         - boundary testing: not applicable, boundary testing is not in scope for this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *trySend* is a public function of the Socket\<MaxPayload, N, false\> class and it is tested
///
///     - bool pipc::pimp::internal::SocketBase::getOverflowFlag(bool reset = false) noexcept
///         - equivalence classes testing: applicable, both true and false values used and tested
///         - boundary testing: applicable, tested in different scenarios
///             - socket queue empty
///             - socket queue almost full
///             - socket queue full
///             - socket queue overflown
///
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *getOverflowFlag* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryReceive(T& val) noexcept
///         - equivalence classes testing: applicable, ony *valid* and *size_t* type values tested
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements present, extensive testing in COM
///         - interface testing: applicable, *tryReceive* is a public function of the SocketBase class and it is tested
///
///     - ReturnCode pipc::pimp::internal::SocketBase::tryPop() noexcept
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements presents, extensive testing in COM
///         - interface testing: applicable, *tryPop* is a public function of the SocketBase class and it is tested
///
///     .. doxygengroup:: Socket_Without_Notifier_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SocketWithoutNotifier_UT : public testing::Test
{
public:
    using Socket = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;

    SocketWithoutNotifier_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.data(), 0600);
    }
    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false> channelPair;
    /** @brief Name of the socket. */
    utils::FixedString<16> name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getFd**
///
/// **Test Steps**
///     #. Call getFd()
///
/// **Expected Result:**
///     #. Call of getFd() was successful
///     #. Returned value is 42
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithoutNotifier_UT, voidGetFd)
{
    EXPECT_CALL(socket.mapping_, getFd).WillOnce(Return(42));
    EXPECT_EQ(socket.getFd(), 42);
}

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to getName.**
///
/// **Test Steps**
///     #. Call getName()
///
/// **Expected Result:**
///     #. Call of getName() was successful
///     #. Returned value is \"MySocket\"
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithoutNotifier_UT, voidGetName)
{
    EXPECT_CALL(socket.mapping_, getName).WillOnce(Return(utils::StringView(name.data())));
    EXPECT_EQ(socket.getName(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to create.**
///
/// **Test Steps**
///     #. Call create(name.data()) the name beeing \"MySocket\" 
///
/// **Expected Result:**
///     #. Call was unsuccessful, due to the expect call settings, returning kGeneralError
///     #. Returned value is kGeneralError
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithoutNotifier_UT, voidCreate)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.data()));
}

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to close.**
///
/// **Test Steps**
///     #. Call close()
///
/// **Expected Result:**
///     #. Call was successful, socket is closed
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithoutNotifier_UT, voidClose)
{
    EXPECT_CALL(socket.mapping_, close());
    socket.close();
}

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to connect.**
///
/// **Test Steps**
///     #. Declare another socket variable named otherSocket
///     #. Connect to the main socket and set connectionMode to kStraight
///     #. Check that the connectionMode is kStraight and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to kCrossover
///     #. Check that the connectionMode is kCrossover and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to kLoopback
///     #. Check that the connectionMode is kLoopback and channels for sending/receiving are the expected ones
///     #. Connect to the main socket and set connectionMode to an invalid value
///     #. Check that the connection was not successful and the returnCode is kGeneralError
///     #. Connect to the main socket and set connectionMode to kLoopback
///     #. Check that the connection was not successful due to failure in Mapping::open() and the returnCode is kGeneralError
///        
/// **Expected Result:**
///     #. The test passes and the behaviour of the socket is the expected one detailed in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(SocketWithoutNotifier_UT, voidConnect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kStraight));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kCrossover));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kLoopBack));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), static_cast<ConnectionMode>(42U)));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), ConnectionMode::kLoopBack));
    }
}

/// @addtogroup Socket_Without_Notifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls related to sending and receiving messages.**
///
/// **Test Steps**
///     #. Declare and initialize size_t *msg* with value 0
///     #. Declare size_t\* *msgPtr*
///     #. Try to peek, expect the returnCode to be kQueueEmpty
///     #. Emplace the *msg* in the channelPair.ch1.queue
///     #. Try to send the message without notifying, expect the returnCode to be kOk
///     #. Fill the socket to the maximum capacity (128 elements)
///     #. Call getOverflowFlag(), expect the return to be false
///     #. Add one more element to the socket, overflowing it
///     #. Call getOverflowFlag(), expect the return to be true
///     #. Call tryPeek() saving the valued in *msgPtr*, expect the value of *msgPtr* to be 0
///     #. Call tryReceive(), saving the value in *msg*, expect the valued of *msg* to be 0
///     #. Call getOverflowFlag(), expect the return to still be true
///     #. Call tryPop() without saving the value, expect te returnCode to be kOk
///     #. Call tryReceive(), saving the value in *msg*, expect the value of *msg* to be 2 since we skipped one value
///     #. Call getOverflowFlag(), expect the return to still be true
///     #. Call getOverflowFlag(true), resetting the overflowFlag, expect the return to be true
///     #. Call getOverflowFlag(), expect te return to be false
///
/// **Expected Result:**
///     #. The test passes and the behaviour of the socket is the expected one detailed in test steps
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, VoidSendAndReceive)
{
    size_t msg = 0;
    size_t* msgPtr;

    ASSERT_EQ(socket.tryPeek(msgPtr), ReturnCode::kQueueEmpty);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    // Send one message without notifying
    PIPC_EXPECT_OK(socket.trySend(msg));

    // Fill the socket until it overflows
    for (size_t i = 1; i < socket.capacity(); i++)
    {
        msg = i;
        PIPC_EXPECT_OK(socket.trySend(msg));
        ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    }

    ASSERT_FALSE(socket.getOverflowFlag());
    ASSERT_EQ(socket.trySend(msg), ReturnCode::kQueueFull);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kQueueFull);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Peeking should reveal the first message
    PIPC_EXPECT_OK(socket.tryPeek(msgPtr));
    ASSERT_EQ(*msgPtr, 0);

    // Receive one message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 0U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Pop without looking and check next received message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryPop());
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 2U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Double-check that the overflow flag gets read and reset properly
    ASSERT_TRUE(socket.getOverflowFlag(true));
    ASSERT_FALSE(socket.getOverflowFlag());
}

} // namespace pimp_ut
} // namespace test
