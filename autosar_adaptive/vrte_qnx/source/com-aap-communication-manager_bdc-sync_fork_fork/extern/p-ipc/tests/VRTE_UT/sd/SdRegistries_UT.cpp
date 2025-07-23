
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/ListenerThread.hpp"
#include "mockins/pipc/sd/ProcConnectionListener.hpp"
#include "mockins/pipc/sd/SdThreadPool.hpp"
#include "mocks/pipc/sd/Mock_SdThreadPool.hpp"

#define private public
#define protected public
#include "pipc/sd/ProcConnectionRegistry.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace pipc::pimp;

namespace test
{
namespace sd_ut
{
// clang-format off    
/// @defgroup SdRegistries_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SdRegistries_UT
///     :id: TS_UT_SdRegistries
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Design**
///         The main scope of this test is to check the SD ProcConnectionRegistry class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, normal use case (adding a new connection), adding the same
///           connection, adding same connection but with different socketId.
///         - **boundary testing** is applicable, tested when registry is full and can not accept any new connections.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of sd ProcConnectionRegistry class are tested.
///
///     **Extended test techniques rationale**
///
///         - void pipc::sd::ProcConnectionRegistry::setExpectations(const ReturnCode& connectReturn, uint8_t numConnections) helper function that does the following
///             - for the number of connections (24):
///                 - mock procConnectionRegistry.entries\_[i].socket.connect() to repeatedly return connectReturn
///                 - if connectReturn is ReturnCode::kOk
///                     - expect call of procConnectionRegistry.entries\_[i].socket.setPeerUID()
///                     - expect call of procConnectionRegistry.entries\_[i].listener.start()
///
///         - bool pipc::sd::ProcConnectionRegistry::addConnection(sd::ServerMsgs::SocketOnlineNotification connectionInfo)
///             - equivalence classes testing: applicable, normal use case (adding a new connection), adding the same
///               connection, adding same connection but with different socketId
///             - boundary testing: applicable, tested when registry is full and can not accept any new connections
///             - interface testing: applicable, this is a public function of the ProcConnectionRegistry class and it is
///               tested
///
///         - void pipc::sd::ProcConnectionRegistry::readThreadAllocationMode()
///             - equivalence classes testing: applicable, tested in different scenarios (valid and invalid use cases)
///             - boundary testing: not applicable, no superior nor inferior limits are involved
///             - interface testing: not applicable, this is a private function of the ProcConnectionRegistry
///
///         - void pipc::sd::ProcConnectionRegistry::readThreadStackSize()
///             - equivalence classes testing: applicable, tested in different scenarios (valid and invalid use cases)
///             - boundary testing: not applicable, no superior nor inferior limits are involved
///             - interface testing: not applicable, this is a private function of the ProcConnectionRegistry
///
///     .. doxygengroup:: SdRegistries_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class SdRegistries_UT : public ::testing::Test
{
public:
    SdRegistries_UT()
    {
    }

    void setExpectations(const ReturnCode& connectReturn, uint8_t numConnections)
    {
        EXPECT_CALL(procConnectionRegistry.threadPool_, assignThreadToExecute).WillRepeatedly(Return(true));
        for (uint8_t i = 0; i < numConnections; i++)
        {
            EXPECT_CALL(procConnectionRegistry.entries_[i].socket, connect(_, _, _))
                .WillRepeatedly(Return(connectReturn));
            if (connectReturn == ReturnCode::kOk)
            {
                EXPECT_CALL(procConnectionRegistry.entries_[i].socket, setPeerUID(_));
                EXPECT_CALL(procConnectionRegistry.entries_[i].listener, init());
            }
        }
    }

    /** @brief Unit under test */
    sd::ProcConnectionRegistry procConnectionRegistry;
    /** @brief Number of connections to be used during some tests. */
    const uint8_t nrOfConnections = 24;
};

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test expected behaviour of the registry when it is empty**
///
/// **Test Steps**
///     #. Call procConnectionRegistry.find(0), expect that the return is equal to nullptr because the registry is empty.
///     #. Call procConnectionRegistry.find(0xFFFFU), expect that the return is equal to nullptr because the registry is empty.
///
/// **Expected Result**
///     #. Registry returns nullptr when not finding the given value for find method.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestEmptyRegistry)
{
    EXPECT_EQ(procConnectionRegistry.find(0), nullptr);
    EXPECT_EQ(procConnectionRegistry.find(0xFFFFU), nullptr);
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test addConnection in standard scenario**
///
/// **Test Steps**
///     #. Call setExpectations(ReturnCode::kOk, nrOfConnections) helper function, default value for nrOfConnections is 24.
///     #. For uint8_t i = 0; i < nrOfConnections
///         #. Call procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}).
///         #. Expect that the connection was added successfully.
///
///     #. Check that all connections were added by comparing the registry size with nrOfConnections.
///     #. For all added connections
///         #. Declare and initialize bool created to true.
///         #. Call procConnectionRegistry.get(i, created) and save the result in *entry*, get() should return the entry based on the
///            index or create a new entry and set created to true.
///         #. Check that created is false because the entries were created previously not when calling get().
///         #. Expect that the found entry->socketId is identical to the index in the parent for loop.
///
/// **Expected Result**
///     #. ProcConnectionRegistry::addConnection() works as intended, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestAddConnectionOk)
{
    setExpectations(ReturnCode::kOk, nrOfConnections);

    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        EXPECT_TRUE(procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}));
    }

    // Check number of entries
    EXPECT_EQ(procConnectionRegistry.size_, nrOfConnections);

    // all of the connecitons have been created, bool created should always be false
    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        bool created = true;
        auto entry   = procConnectionRegistry.get(i, created);
        EXPECT_FALSE(created);
        EXPECT_EQ(entry->socketId, i);
    }
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test addConnection multiple times using the same socketId**
///
/// **Test Steps**
///     #. Mock procConnectionRegistry.entries\_[0].socket.connect() to repeatedly return kOk.
///     #. Mock procConnectionRegistry.entries\_[0].socket.getConnectionMode() to repeatedly return ConnectionMode::kCrossover.
///     #. Expect one call of procConnectionRegistry.entries\_[0].listener.start().
///     #. Expect procConnectionRegistry.entries\_[0].listener.stop() is not called.
///     #. Call procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}) three times, expect that the return is true for all calls.
///
/// **Expected Result**
///     #. ProcConnectionRegistry::addConnection() adds the first connection then returns true for the other calls
///        because the connection is already added and ConnectionMode is the same in each case.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestAddConnectionMultipleTimes)
{
    EXPECT_CALL(procConnectionRegistry.threadPool_, assignThreadToExecute).WillRepeatedly(Return(true));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, connect(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, getConnectionMode())
        .WillRepeatedly(Return(ConnectionMode::kCrossover));
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, init()).Times(1);
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, stop()).Times(0);

    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}));
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}));
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}));
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test addConnection failure case**
///
/// **Test Steps**
///     #. Call setExpectations(ReturnCode::kGeneralError, nrOfConnections) helper function.
///     #. For uint8_t i = 0; i < nrOfConnections
///         #. Call procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}).
///         #. Expect that the return is false due to expectations set in step 1.
///
///     #. Check that no connection was added by verifying that the registry size is 0.
///
/// **Expected Result**
///     #. No connection was added
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestAddConnectionNOk)
{
    setExpectations(ReturnCode::kGeneralError, nrOfConnections);

    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        EXPECT_FALSE(procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}));
    }

    // Check number of entries
    EXPECT_EQ(procConnectionRegistry.size_, 0);
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test addConnection for maximum allowed number of connections (64)**
///
/// **Test Steps**
///     #. Call setExpectations(ReturnCode::kGeneralError, *PIPC_MAX_PROC_CONNECTIONS*) helper function, *PIPC_MAX_PROC_CONNECTIONS* is 64.
///     #. For uint8_t i = 0; i < ARBITRARY_VALUE (which is greater than *PIPC_MAX_PROC_CONNECTIONS*)
///         #. Call procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}).
///         #. Expect that the return is true for the first 64 values.
///         #. Expect that the return is false for the rest of the values as the registry size does not permit more than *PIPC_MAX_PROC_CONNECTIONS*.
///
///     #. Check that only the maximum allowed number of connections were added by verifying that the registry size is equal to *PIPC_MAX_PROC_CONNECTIONS*.
///
/// **Expected Result**
///     #. Only the maximum allowed number of connections were added.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestRegisterFull)
{
    setExpectations(ReturnCode::kOk, PIPC_MAX_PROC_CONNECTIONS);

    // addConnection should return true until it reaches PIPC_MAX_PROC_CONNECTIONS, after that it should return false
    for (uint8_t i = 0; i < 100; i++)
    {
        bool expected = i < PIPC_MAX_PROC_CONNECTIONS;
        EXPECT_EQ(procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover}), expected);
    }

    EXPECT_EQ(procConnectionRegistry.size_, PIPC_MAX_PROC_CONNECTIONS);
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test for Registry::find()**
///
/// **Test Steps**
///     #. Call setExpectations(ReturnCode::kGeneralError, 3) helper function.
///     #. Call procConnectionRegistry.addConnection({0, i, 0, ConnectionMode::kCrossover})) three times (i values range from 1 to 3 including).
///     #. Expect that the adding of connections was successful.
///     #. Call procConnectionRegistry.find(0xFFFFU), expect that the result is equal to nullptr because 0XFFFFU socketId is not currently in the registry.
///     #. Call procConnectionRegistry.find(0), expect that the result is equal nullptr because 0 socketId is not currently in the registry.
///     #. Check that the added values in step 2 are in the registry by expecting that the result of find(socketId) is different than nullptr.
///     #. Call procConnectionRegistry.find(4), expect that the result is equal to nullptr.
///
/// **Expected Result**
///     #. Registry::find() behaves as expected and only the values that are already present in the registry are returned, missing
///        values from the registry will have the return nullptr.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestGetSocket)
{
    setExpectations(ReturnCode::kOk, 3);
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 1, 0, ConnectionMode::kCrossover}));
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 2, 0, ConnectionMode::kCrossover}));
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 3, 0, ConnectionMode::kCrossover}));

    EXPECT_EQ(procConnectionRegistry.find(0xFFFFU), nullptr);
    EXPECT_EQ(procConnectionRegistry.find(0), nullptr);

    EXPECT_NE(procConnectionRegistry.find(1), nullptr);
    EXPECT_NE(procConnectionRegistry.find(2), nullptr);
    EXPECT_NE(procConnectionRegistry.find(3), nullptr);

    EXPECT_EQ(procConnectionRegistry.find(4), nullptr);
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test addConnection with different connectionMode for the same socketId**
///
/// **Test Steps**
///     #. For the first entry in the registry mock the following
///         #. socket.connect() to repeatedly return kOk.
///         #. socket.getConnectionMode() to return kCrossover once.
///
///     #. For the first entry in the registry expect one call for following methods
///         #. socket.setPeerUid().
///         #. listener.start().
///         #. listener.stop().
/// 
///     #. Call procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}), expect that the return is true and the connection
///        was added successfully.
///     #. Call procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kStraight}), expect that the return is false because the
///        connectionMode is different than the one stored in the registry.
///
/// **Expected Result**
///     #. ProcConnectionRegistry::addConnection() behaves as expected and does not overwrite the already existing connection when
///        connectionMode differs, instead it returns false.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestAddSameConnectionWithDifferentCrossover)
{
    EXPECT_CALL(procConnectionRegistry.threadPool_, assignThreadToExecute).WillRepeatedly(Return(true));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, connect(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, getConnectionMode())
        .WillOnce(Return(ConnectionMode::kCrossover));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, setPeerUID(_)).Times(1);
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, init()).Times(1);
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, stop()).Times(1);
    EXPECT_TRUE(procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kCrossover}));
    EXPECT_FALSE(procConnectionRegistry.addConnection({0, 0, 0, ConnectionMode::kStraight}));
}

// clang-format off
/// @addtogroup SdRegistries_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test setThreadPoolSize**
///
/// **Test Steps**
///     #. Call setThreadPoolSize.
///
/// **Expected Result**
///     #. The size provided will be passed to the thread pool.
///     #. ThreadPool::startThreads will be called.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistries_UT, TestsetThreadPoolSize)
{
    EXPECT_CALL(procConnectionRegistry.threadPool_, setPoolSize(2U)).Times(1);
    EXPECT_CALL(procConnectionRegistry.threadPool_, startThreads).Times(1);

    procConnectionRegistry.setThreadPoolSize(2U);
}

} // namespace sd_ut
} // namespace test
