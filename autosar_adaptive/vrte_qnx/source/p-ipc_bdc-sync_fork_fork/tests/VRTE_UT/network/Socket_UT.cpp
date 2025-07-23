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

// PIPC mockins
#include "mockins/pipc/shmem/Mapping.hpp"
//
#include "DataContainer.hpp"

#include <iostream>
#define private public
#define protected public
#include "pipc/network/Socket.hpp"
#undef private
#undef protected

#include "pipc/utils/FixedString.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), ReturnCode::kGeneralError)

using namespace pipc;
using namespace network;
using namespace ::testing;

namespace test
{
namespace network_ut
{
/// @defgroup Socket_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Socket_UT
///     :id: TS_UT_Socket
///     :status: accepted
///     :tests: SC_PIPC_NETWORK
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The main goal of the test is to check the correct behavior of the Socket class object.
///         It tests some operations under basic scenarios, namely:
///
///         - the creation of the socket
///         - connecting the socket in different modes (straight, crossover, loopback and invalid)
///         - closing the socket
///         - setting and getting the peer's UID
///         - the type conversion operator of the class.
///
///     *Extended test techniques rationale*:
///
///         - pipc::ReturnCode pipc::network::internal::Socket<MaxPayload, N, HasNotifier>::create(const char \*name, mode\_t mode = 384U, pipc::network::NodeId nodeId = 0U)
///             - equi class testing: applicable. Identified equi classes:
///                 - name{nullptr}, ...
///                 - name{...}, mode{invalidMode}, ...
///                 - name{...}, mode{...}, nodeId{invalidNodeId}
///                 - create with all parameters set correctly
///
///             The first 3 cases will lead to an error while trying to create the socket while last case
///             is the case when creation should succeed (if there are no other internal specific errors).
///             In this UT, only the first 3 cases are being covered, testing that the return code of the creation
///             is kGeneralError.
///             - interface testing: applicable. the return code of the operation is being checked.
///
///         - pipc::ReturnCode pipc::network::internal::Socket<...>::connect(const char \*name, pipc::pimp::ConnectionMode connectionMode = pipc::pimp::ConnectionMode::kStraight, pipc::network::NodeId nodeId = 0U)
///             - equi class testing: applicable. Following equi classes identified:
///                 - name{nullptr}, ...
///                 - name{invalid}, ...
///                 - name{...}, connectionMode{invalid}, ...
///                 - name{...}, connectionMode{...}, nodeId{invalid}
///                 - name{...}, connectionMode{...}, nodeId{...} (assuming that object is properly initialised until this step)
///                     - name{...}, connectionMode{kStraight}, nodeId{...}
///                     - name{...}, connectionMode{kCrossover}, nodeId{...}
///                     - name{...}, connectionMode{kLoopBack}, nodeId{...}
///
///                 - name{...}, connectionMode{...}, nodeId{...} (assuming that object is NOT properly initialised until this step. example: failure in opening the object's mapping)
///
///             For the current test, only the third and the last 2 equi classes are applicable (the case when
///             connection mode is invalid and the case when all parameters are valid, covering all connection modes
///             enumerated above).
///             - interface testing: applicable. the return code of the operation is being checked. In the case of last and third equi class, the kGeneralError code will be returned. In the second last equi class group (where the connection types are enumerated), the kOk code will be returned.
///
///         - void pipc::network::internal::Socket<MaxPayload, N, HasNotifier>::close()
///             - equi class testing: applicable. All identified equi classes are tested:
///                 - close happens successfully, so the returned code is kSuccess
///                 - close ends abnormally, because of some internal errors, thus the return code is kGeneralError
///
///             - interface testing: applicable. the return code of the operation is being checked.
///
///         - uid_t pipc::network::internal::Socket<MaxPayload, N, HasNotifier>::getPeerUID()
///             - equi class testing: not applicable. This is a getter of the class which just fetches the internal value of a private member.
///             - interface testing: applicable. The function serves for testing the internal value further.
///
///
///     .. doxygengroup:: Socket_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Socket_UT : public testing::Test
{
public:
    Socket_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.data(), 0600, nodeId);
    }

    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true> channelPair;
    /** @brief Node id of the socket. */
    NodeId nodeId = 43;
    /** @brief Name of the socket. */
    utils::FixedString<16> name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call create**
///
/// **Test Steps**
///     #. Call create.
///
/// **Expected Result**
///     #. Called \_mapping.create and returns ReturnCode::kGeneralError.
///
/// @endverbatim
TEST_F(Socket_UT, create)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.data()));
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call connect**
///
/// **Test Steps**
///     #. Call get and open.
///     #. Call connect with ConnectionMode::kStraight.
///     #. Call connect with ConnectionMode::kCrossover.
///     #. Call connect with ConnectionMode::kLoopBack.
///     #. Call connect with static_cast<ConnectionMode>(42U).
///     #. Call connect after open fails.
///
/// **Expected Result**
///     #. Called \_mapping.connect and returns ReturnCode::kOk.
///     #. Called \_mapping.connect and returns ReturnCode::kOk.
///     #. Called \_mapping.connect and returns ReturnCode::kOk.
///     #. Called \_mapping.connect and returns ReturnCode::kGeneralError.
///     #. Called \_mapping.connect and returns ReturnCode::kGeneralError.
///
/// @endverbatim
TEST_F(Socket_UT, connect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kStraight, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kCrossover, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.data(), ConnectionMode::kLoopBack, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), static_cast<ConnectionMode>(42U), nodeId));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.data(), ConnectionMode::kLoopBack, nodeId));
    }
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call close.**
///
/// **Test Steps**
///     #. Call close (no error in this case).
///     #. Call close (internal error occurs).
///
/// **Expected Result**
///     #. Called \_mapping.close and returns ReturnCode::kOk.
///     #. Called \_mapping.close and returns ReturnCode::kGeneralError.
///
/// @endverbatim
TEST_F(Socket_UT, close)
{
    EXPECT_CALL(socket.mapping_, close()).WillOnce(Return(ReturnCode::kOk)).WillOnce(Return(ReturnCode::kGeneralError));
    // socket.mapping_.close() returns ReturnCode::kOk
    socket.close();
    // socket.mapping_.close() returns ReturnCode::kGeneralError
    socket.close();
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check setter and getter for peerUID**
///
/// **Test Steps**
///     #. Call setPeerUID.
///     #. Call getPeerUID.
///
/// **Expected Result**
///     #. getPeerUID shall return the value set by setPeerUID.
///
/// @endverbatim
TEST_F(Socket_UT, setAndGetPeerUID)
{
    uid_t peerUID = static_cast<uid_t>(123);
    socket.setPeerUID(peerUID);
    EXPECT_EQ(socket.getPeerUID(), peerUID);
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call Type Conversion Operator**
///
/// **Test Steps**
///     #. Call Type Conversion Operator.
///
/// **Expected Result**
///     #. It completes without error.
///
/// @endverbatim
TEST_F(Socket_UT, typeConversionOperator)
{
    static_cast<void>(static_cast<TISocket<Socket>&>(socket));
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call resetTxChannel**
///
/// **Test Steps**
///     #. Call resetTxChannel.
///
/// **Expected Result**
///     #. Tx channel is reset.
///
/// @endverbatim
TEST_F(Socket_UT, resetTxChannel)
{
    uint64_t value = 99U;
    socket.tx_->queue.try_push(value);
    socket.resetTxChannel();
    EXPECT_EQ(socket.tx_->queue.try_pop(value), ReturnCode::kQueueEmpty);
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call setTxDirtyFlag**
///
/// **Test Steps**
///     #. Call setTxDirtyFlag.
///
/// **Expected Result**
///     #. Dirty flag is set correctly.
///
/// @endverbatim
TEST_F(Socket_UT, setTxDirtyFlag)
{
    EXPECT_EQ(socket.isTxDirty(), false);
    socket.setTxDirtyFlag(true);
    EXPECT_EQ(socket.isTxDirty(), true);
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call resetRxChannel**
///
/// **Test Steps**
///     #. Call resetRxChannel.
///
/// **Expected Result**
///     #. Rx channel is reset.
///
/// @endverbatim
TEST_F(Socket_UT, resetRxChannel)
{
    uint64_t value = 99U;
    socket.rx_->queue.try_push(value);
    socket.resetRxChannel();
    EXPECT_EQ(socket.rx_->queue.try_pop(value), ReturnCode::kQueueEmpty);
}

/// @addtogroup Socket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call setRxDirtyFlag**
///
/// **Test Steps**
///     #. Call setRxDirtyFlag.
///
/// **Expected Result**
///     #. Dirty flag is set correctly.
///
/// @endverbatim
TEST_F(Socket_UT, setRxDirtyFlag)
{
    EXPECT_EQ(socket.isRxDirty(), false);
    socket.setRxDirtyFlag(true);
    EXPECT_EQ(socket.isRxDirty(), true);
}

} // namespace network_ut
} // namespace test
