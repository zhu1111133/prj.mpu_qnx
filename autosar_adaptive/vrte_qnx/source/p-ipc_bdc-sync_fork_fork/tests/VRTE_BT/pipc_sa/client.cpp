//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ThreadUtils.hpp"
#include "common.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/pimp/Socket.hpp"
#include "pipc/shmem/MappedPtr.hpp"

#include "gtest/gtest.h"

// clang-format off
/// @defgroup BT_Pipc_Sa_Client_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Pipc_Sa_Client_BT
///     :id: TS_BT_PIPC_SA_CLIENT
///     :status: accepted
///     :tests: SWS_PIPC_SA_00003, SWS_PIPC_SA_00004, SWS_PIPC_SA_00017, SWS_PIPC_SA_00018, SWS_PIPC_SA_00021,
///             SWS_PIPC_SA_00028, SWS_PIPC_SA_00031, SWS_PIPC_SA_00032, SWS_PIPC_SA_00033, SWS_PIPC_SA_00034,
///             SWS_PIPC_SA_00035, SWS_PIPC_SA_00038, SWS_PIPC_SA_00039, SWS_PIPC_SA_00043, SWS_PIPC_SA_00050,
///             SWS_PIPC_SA_00054, SWS_PIPC_SA_00062, SB_LIB_PIPC_SA
///     :tags: test_interface, test_req_based, test_fault_inj
///
///     - ReturnCode pipc::shmem::MappedPtr::open() noexcept
///         - equivalence class testing: not applicable, the function does not take any parameters
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is applicable, requirements are present, but they are tested more extensively in COM
///         - interface testing: applicable, *open* is a public function of the MappedPtr class and is tested here
///         - failure injection testing: applicable, the failure kPermissionDenied is tested for clients without sufficient access rights
///
///      - template<size_t MaxPayload, size_t N, bool HasNotifier = false> class pipc::pimp::Socket
///         - Same test method documentation as in server.cpp applies
///
///     - ReturnCode pipc::pimp::Socket::connect(const char* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
///         - equivalence class testing: applicable
///             - ReturnCode: [returnCode kOk] (valid), [returnCode != kOk] (invalid)
///             - name: [valid char*] (valid)
///             - ConnectionMode: [ConnectionMode::kStraight] (valid), [ConnectionMode::kCrossover] (valid), [ConnectionMode::kLoopBack] (valid)
///
///         - boundary testing: not applicable, no boundaries identified
///         - requirement based testing: is applicable, see SWS_PIPC_SA_00038
///         - interface testing: applicable, because *connect* is a public function of the class Socket, and it is tested here
///         - failure injection testing: not applicable, can only test the "failure" that no connection can be established at BT level
///
///     - ReturnCode pipc::pimp::Socket::tryReceive(T& val) noexcept
///         - equivalence class testing: applicable, [val set & ReturnCode::kOk] (valid), [val not set && ReturnCode!=kOk]
///         - boundary testing: not applicable, no boundaries identified
///         - requirement based testing: is applicable, see SWS_PIPC_SA_00017
///         - interface testing: applicable, because *tryReceive* is a public function of the class Socket, and it is tested here
///         - failure injection testing: not applicable, can only test the "failure" that no data is available to be read at BT level
///
///     - ReturnCode pipc::pimp::Socket::tryPeek(T*& val) noexcept
///         - equivalence class testing: applicable, [val set & ReturnCode::kOk] (valid), [val not set && ReturnCode!=kOk]
///         - boundary testing: not applicable, no boundaries identified
///         - requirements based testing: applicable, see SWS_PIPC_SA_00018
///         - interface testing: applicable, because *tryPeek* is a public function of the class Socket and is tested here
///         - failure injection testing: Not applicable, can only test the "failure" that no data is available to be read at BT level
///
///     - ReturnCode pipc::pimp::Socket::tryPop() noexcept
///         - equivalence class testing: applicable, [val removed & ReturnCode::kOk] (valid), [val not removed && ReturnCode!=kOk]
///         - boundary testing: not applicable, no boundaries identified
///         - requirements based testing: applicable, see SWS_PIPC_SA_00018
///         - interface testing: applicable, because *tryPop* is a public function of the class Socket and is tested here
///         - failure injection testing: Not applicable, can only test the "failure" that no data is available to be read at BT level
///
///     - ReturnCode pipc::pimp::Socket::trySend(const T& val) noexcept
///         - equivalence class testing: not applicable, no partitions identified here, only one value is sent, 24, and the scope of the BT is to test PIPC-SA
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: is applicable, requirements are present, but they are tested more extensively in COM
///         - interface testing: applicable, because *trySend* is a public function of the class Socket, and it is tested here
///
///     .. doxygengroup:: BT_Pipc_Sa_Client_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can exchange primitive data between processes**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance with the name that is also used by the
///        server app.
///     #. Wait for the server to call create() on its MappedPtr instance.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call was successful
///     #. Notify server that the MappedPtr is open.
///     #. Wait for the server to write.
///     #. Verify that the MappedPtr value was set to 42.
///     #. Notify server that read was complete.
///
/// **Expected Result**
///     #. The open() call of MappedPtr succeeded.
///     #. The MappedPtr value was set to 42.
/// @endverbatim
TEST(Pipc_Sa_Client_BT, mappedPtr_withPrimitivetype)
{
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{MAPPED_PTR_NAME}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for server to create MappedPtr ...";
    barrier.wait();

    ASSERT_EQ(mappedPtr.open(), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened MappedPtr. Notifying server ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for server to write ...";
    barrier.wait();

    EXPECT_EQ(*mappedPtr, 42);

    PIPC_LOG_INFO() << "Read data. Notifying server ...";
    barrier.wait();
}

class Pipc_Sa_NonRoot_Client_BT : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        SwitchToNonRoot(9998);
    }

    static void TearDownTestSuite()
    {
        SwitchToRootUser();
    }
};

// clang-format off
/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check client can use MappedPtr to access readonly data**
///
/// **Test Steps**
///     #. Setup: Switch uid to a non-root user, while staying in the root group.
///     #. Construct a MappedPtr instance with read/write access (non-const data type) with the name that is also used by the
///        server app.
///     #. Wait for the server to call create() on its MappedPtr instance.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call returned kPermissionDenied (client has readonly access to shmem file).
///     #. Construct a MappedPtr instance with readonly access (const data type) with the shared memory.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call succeeds.
///     #. Verify client can read the MappedPtr data.
///
/// **Expected Result**
///     #. The first open() call of MappedPtr with non-const type failed.
///     #. The second open() call of MappedPtr with const type succeeds.
/// @endverbatim
// clang-format on
TEST_F(Pipc_Sa_NonRoot_Client_BT, MappedPtr_ClientWithReadonlyAccess)
{
    // Try to opened MappedPtr with write permission
    shmem::MappedPtr<int> writableMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(writableMappedPtr.getStatus(), pipc::ReturnCode::kOk);
    PIPC_LOG_INFO() << "Waiting for server to create MappedPtr ...";
    barrier.wait();
    ASSERT_EQ(writableMappedPtr.open(), ReturnCode::kPermissionDenied);

    // Try to open MappedPtr with readonly permission
    shmem::MappedPtr<const int> readonlyMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(readonlyMappedPtr.open(), ReturnCode::kOk);
    ASSERT_EQ(*readonlyMappedPtr, 999);
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check client cannot use MappedPtr if client process has neither read
/// nor write access to the shared memory file**
///
/// **Test Steps**
///     #. Setup: Switch uid to a non-root user, while staying in the root group.
///     #. Construct a MappedPtr instance with read/write access with the name that is also used by the
///        server app.
///     #. Wait for the server to call create() on its MappedPtr instance.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call returned kPermissionDenied (client has no r/w access to the shared memory file).
///     #. Construct a MappedPtr instance with readonly access (const data type) with the shared memory.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call returned kPermissionDenied (client has no read access to the shared memory file).
///     #. Verify client can read the MappedPtr data.
///
/// **Expected Result**
///     #. The first open() call of MappedPtr with non-const type failed.
///     #. The second open() call of MappedPtr with const type succeeds.
/// @endverbatim
TEST_F(Pipc_Sa_NonRoot_Client_BT, MappedPtr_ClientWithoutReadOrWriteAccess)
{
    // Try to opened MappedPtr with write permission
    shmem::MappedPtr<int> writableMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(writableMappedPtr.getStatus(), pipc::ReturnCode::kOk);
    PIPC_LOG_INFO() << "Waiting for server to create MappedPtr ...";
    barrier.wait();
    ASSERT_EQ(writableMappedPtr.open(), ReturnCode::kPermissionDenied);

    // Try to open MappedPtr with readonly permission
    shmem::MappedPtr<const int> readonlyMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(readonlyMappedPtr.open(), ReturnCode::kPermissionDenied);
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check client can access const data when both client and server have readonly-access**
///
/// **Test Steps**
///     #. Setup: Switch uid to a non-root user, while staying in the root group.
///     #. Construct a MappedPtr instance with read/write access with the name that is also used by the
///        server app.
///     #. Wait for the server to call create() on its MappedPtr instance.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call returned kPermissionDenied (client has no r/w access to the shared memory file).
///     #. Construct a MappedPtr instance with readonly access (const data type) with the shared memory.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call succeeds.
///     #. Verify client can read the MappedPtr data.
///
/// **Expected Result**
///     #. The first open() call of MappedPtr with non-const type failed.
///     #. The second open() call of MappedPtr with const type succeeds.
/// @endverbatim
TEST_F(Pipc_Sa_NonRoot_Client_BT, MappedPtr_ServerAndClientWithReadonlyAccess)
{
    // Try to opened MappedPtr with write permission
    shmem::MappedPtr<int> writableMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(writableMappedPtr.getStatus(), pipc::ReturnCode::kOk);
    PIPC_LOG_INFO() << "Waiting for server to create MappedPtr ...";
    barrier.wait();
    ASSERT_EQ(writableMappedPtr.open(), ReturnCode::kPermissionDenied);

    // Try to open MappedPtr with readonly permission
    shmem::MappedPtr<const int> readonlyMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(readonlyMappedPtr.open(), ReturnCode::kOk);
    ASSERT_EQ(*readonlyMappedPtr, 999);
    barrier.wait();
}

template<typename T>
class Pipc_Sa_Client_MappingTypes_BT : public testing::Test
{
};
TYPED_TEST_SUITE_P(Pipc_Sa_Client_MappingTypes_BT);

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can exchange data between processes using POD types**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance with the name that is also used by the
///        server app.
///     #. Wait for the server to call create() on its MappedPtr instance.
///     #. Call open() on the MappedPtr.
///     #. Verify that the open() call was successful
///     #. Notify server that the MappedPtr is open.
///     #. Read and verify the data that has been written by the server
///     #. Wait for the server to write new data.
///     #. Verify that the data has been changed by the server.
///     #. Write new data to the MappedPtr and notify the server.
///
/// **Expected Result**
///     #. The open() call of MappedPtr succeeded.
///     #. The MappedPtr POD value was read and successfully compared against its expected value.
///     #. The MappedPtr POD value was reread and server modification was verified.
///     #. The MappedPtr POD value was successfully changed by the client.
///
/// The test is executed multiple times with different POD types with different properties:
///   .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///      :language: cpp
///      :start-after: start_mappedptr_types
///      :end-before: end_mappedptr_types
///
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Client_MappingTypes_BT, mappedPtr_ReadWrite_WithPodtype)
{
    shmem::MappedPtr<TypeParam> mappedPtr{pipc::utils::StringView{typeid(TypeParam).name()}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for server to create MappedPtr ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Opened MappedPtr. Verifying data ...";
    ASSERT_EQ(mappedPtr.open(), ReturnCode::kOk);
    barrier.wait();
    ASSERT_TRUE(mappedPtr->checkValues());

    PIPC_LOG_INFO() << "Notifying server, successfully checked data...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for server to write new data...";
    barrier.wait();

    PIPC_LOG_INFO() << "Writing data to memory ...";
    ASSERT_FALSE(mappedPtr->checkValues());
    mappedPtr->assignValues();

    PIPC_LOG_INFO() << "Waiting for server verify written data ...";
    barrier.wait();
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Client_MappingTypes_BT, mappedPtr_ReadWrite_WithPodtype);
INSTANTIATE_TYPED_TEST_SUITE_P(MappedPtrWithPodTypes, Pipc_Sa_Client_MappingTypes_BT, MappedPtrPODTypes);

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00003`
///
/// **Test Case: Check Socket::connect() returns kNoSuchFileOrDirectory if the server has not created the socket**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///     #. Call connect() with a name that is not used by the server app.
///
/// **Expected Result**
///     #. The connect() call returns kNoSuchFileOrDirectory.
///
/// @endverbatim
TEST(Pipc_Sa_Client_BT, socketConnectFails_IfSocketDoesNotExist)
{
    pimp::Socket<sizeof(uint64_t), 4, false> socket;
    ASSERT_EQ(socket.connect("non_existing_socket"), ReturnCode::kNoSuchFileOrDirectory);
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Check that messages sent to socket connected with ConnectionMode::kLoopBack are received by the same
/// process**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///     #. Wait for the server to call create() on its Socket instance.
///     #. Connect the Socket with ConnectionMode::kLoopBack.
///     #. Verify that the connection was successful
///     #. Read the value sent by the server.
///     #. Verify that the read value is 42.
///     #. Verify that no other values can be read from the Socket
///     #. Send a value to the socket using Socket::trySend()
///     #. Verify that the value was sent successfully
///     #. Notify the server. Server will verify that value cannot be read from the server process
///     #. Read the value from the Socket, verify it is the same value that was sent in the previous steps
///
/// **Expected Result**
///     #. The connect() call is successful.
///     #. The value sent by the server is received by the client.
///     #. The value sent by the client is received by the client.
///
/// @endverbatim
TEST(Pipc_Sa_Client_BT, socketLoopBackMode)
{
    pimp::Socket<sizeof(uint64_t), 4, false> socket;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socket.connect(SOCKET_NAME, pimp::ConnectionMode::kLoopBack), ReturnCode::kOk);

    uint64_t value;
    ASSERT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    ASSERT_EQ(value, 42);
    ASSERT_EQ(socket.tryReceive(value), ReturnCode::kQueueEmpty);

    ASSERT_EQ(socket.trySend<uint64_t>(43), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Sent data to the socket, notifying server ...";
    barrier.wait();

    ASSERT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    ASSERT_EQ(value, 43);

    PIPC_LOG_INFO() << "Finished reading, notifying server ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00003`
///
/// **Test Case: Check Socket with notifier can exchange data between processes**
///
/// **Test Steps**
///     #. Construct a Socket instance with notifier.
///     #. Wait for the server to call create() on its Socket instance.
///     #. Connect the Socket with the name that is also used by the server app.
///     #. Verify that the connection was successful
///     #. Notify server that we are connected.
///     #. Call wait() on the Socket to wait until data is available.
///     #. Call tryReceive()
///     #. Verify that the read value is 42.
///     #. Notify server that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data was successful and the received value equals 42 on client side.
/// @endverbatim
TEST(Pipc_Sa_Client_BT, socketBidirectionalCommunication)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socket.connect(SOCKET_NAME), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened socket. Notifying server ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for server to send ...";
    socket.wait();

    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 42);

    PIPC_LOG_INFO() << "Received data. Notifying server ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// Test requirements: :need:`SWS_PIPC_SA_00031`, :need:`SWS_PIPC_SA_00032`
///
/// **Test Case: Check Socket instantiated with different payload size and different max element count
/// can successfully exchange data between processes**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///        The socket is constructed with different payload size and max element count for different test runs:
///     #. .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///           :language: cpp
///           :start-after: start_socket_size_types
///           :end-before: end_socket_size_types
///     #. Wait for the server to call create() on its Socket instance.
///     #. Connect the Socket with the name that is also used by the server app.
///     #. Verify that the connection was successful
///     #. Repeat until all expected data is received:
///         #. Call wait() on the Socket to wait until data is available.
///         #. Call tryReceive()
///         #. Verify that the read value is the expected payload
///     #. Verify that no more data is available to read (Socket::tryReceive() returns kQueueEmpty)
///     #. Notify server that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data was successful and the received data is equal the expected data
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Socket_Size_BT, SocketWithDifferentSizes)
{
    const std::string socketName{uniqueNameForTypedTest<TypeParam>()};
    const std::size_t payloadSize     = Pipc_Sa_Socket_Size_BT<TypeParam>::payloadSize;
    const std::size_t maxElementCount = Pipc_Sa_Socket_Size_BT<TypeParam>::elementCount;
    typename TypeParam::Socket socket;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socket.connect(socketName.c_str()), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened socket with name " << socketName;
    PIPC_LOG_INFO() << "Waiting for server to send " << payloadSize << " bytes payload " << maxElementCount
                    << " times...";

    for (std::size_t i = 0; i < maxElementCount; i++)
    {
        const auto expectedPayload = Pipc_Sa_Socket_Size_BT<TypeParam>::generatePayload();
        socket.wait();
        typename TypeParam::PayloadType receivedPayload;
        EXPECT_EQ(socket.tryReceive(receivedPayload), ReturnCode::kOk);
        EXPECT_EQ(receivedPayload.data, expectedPayload.data);
    }
    // Verify socket has no more data to read
    typename TypeParam::PayloadType receivedPayload;
    EXPECT_EQ(socket.tryReceive(receivedPayload), ReturnCode::kQueueEmpty);

    PIPC_LOG_INFO() << "Received data. Notifying server ...";
    barrier.wait();
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Socket_Size_BT, SocketWithDifferentSizes);
INSTANTIATE_TYPED_TEST_SUITE_P(SocketWithDifferentSizes, Pipc_Sa_Socket_Size_BT, TestedSocketSizeConfigs);

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// Test requirements: :need:`SWS_PIPC_SA_00017`
///
/// **Test Case: Check Socket instantiated with different payload size and different max element count
/// can successfully exchange data between processes**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///     #. Wait for the server to create the Socket and write data to it.
///     #. Connect the Socket with the name that is also used by the server app.
///     #. Verify that the connection was successful
///     #. Read first payload that was sent with Socket::trySend by invoking Socket::tryReceive()
///     #. Verify that reading was successful and the payload has the expected content
///     #. Read second payload that was sent with Socket::trySendEmplace by invoking Socket::tryReceive()
///     #. Verify that reading was successful and the payload has the expected content
///     #. Invoke Socket::tryReceive once more on an empty Socket
///     #. Verify that return code kQueueEmpty is returned
///     #. Notify server that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data with Socket::tryReceive() was successful and the received data is equals the expected data
///     #. Error code is returned for Socket::tryReceive() when no data is available for reading
/// @endverbatim
TEST(Pipc_Sa_Client_BT, SocketSendingComplexType)
{
    pimp::Socket<sizeof(PodStruct), 4, true> socketPodStruct;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socketPodStruct.connect(uniqueNameForTypedTest<PodStruct>().c_str()), ReturnCode::kOk);
    PodStruct payload1{};
    ASSERT_EQ(socketPodStruct.tryReceive(payload1), ReturnCode::kOk);
    ASSERT_TRUE(payload1.checkValues());
    PodStruct payload2{};
    ASSERT_EQ(socketPodStruct.tryReceive(payload2), ReturnCode::kOk);
    ASSERT_TRUE(payload2.checkValues());
    PodStruct payload3{};
    ASSERT_EQ(socketPodStruct.tryReceive(payload3), ReturnCode::kQueueEmpty);

    barrier.wait();
}

template<typename T>
class Pipc_Sa_Client_SocketTypes_BT : public testing::Test
{
};
TYPED_TEST_SUITE_P(Pipc_Sa_Client_SocketTypes_BT);

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// Test requirements: :need:`SWS_PIPC_SA_00018`
///
/// **Test Case: Check different datatypes can be received by invoking Socket::tryPeek() and Socket::tryPop()**
///
/// **Test Steps**
///     #. Construct a Socket instance using different datatypes:
///         .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///            :language: cpp
///            :start-after: start_socket_emplace_types
///            :end-before: end_socket_emplace_types
///
///     #. Wait for the server to create the Socket and write data to it.
///     #. Connect the Socket with the name that is also used by the server app.
///     #. Verify that the connection was successful
///     #. Four times, read data from the Socket using Socket::tryPeek() and subsequently Socket::tryPop()
///     #. Verify that reading was successful and the payload has the expected content
///     #. Invoke Socket::tryPeek() once more on an empty Socket
///     #. Verify that return code kQueueEmpty is returned
///     #. Invoke Socket::tryPop() once more on an empty Socket
///     #. Verify that return code kOk is returned
///     #. Notify server that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data with Socket::tryPeek() and Socket::tryPop() was successful and the received data is equals the
///        expected data
///     #. Error code is returned for Socket::tryPeek() when no data is available for reading,
///        while Socket::tryPop() continues to return kOk
///
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Client_SocketTypes_BT, SocketSendEmplace_TryPeek_TryPop)
{
    pimp::Socket<sizeof(TypeParam), 4, true> socketPodStruct;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socketPodStruct.connect(uniqueNameForTypedTest<TypeParam>().c_str()), ReturnCode::kOk);

    const std::vector<std::uint32_t> expectedValues = {1336, 1337, 1338, 1339};
    for (const auto i : expectedValues)
    {
        TypeParam* payload{nullptr};
        ASSERT_EQ(socketPodStruct.tryPeek(payload), ReturnCode::kOk);
        ASSERT_TRUE(payload != nullptr);
        ASSERT_EQ(payload->a, i);
        ASSERT_EQ(socketPodStruct.tryPop(), ReturnCode::kOk);
    }

    TypeParam* payload{nullptr};
    ASSERT_EQ(socketPodStruct.tryPeek(payload), ReturnCode::kQueueEmpty);
    ASSERT_TRUE(payload == nullptr);
    ASSERT_EQ(socketPodStruct.tryPop(), ReturnCode::kOk);

    barrier.wait();
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Client_SocketTypes_BT, SocketSendEmplace_TryPeek_TryPop);
INSTANTIATE_TYPED_TEST_SUITE_P(SocketSendingPodTypes, Pipc_Sa_Client_SocketTypes_BT, SocketPODTypes);

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Check Socket can exchange data between processes "at the same time"**
///
/// **Test Steps**
///     #. Construct a Socket instance with a notifier.
///     #. Wait for the server to call create() on its Socket instance.
///     #. Connect the Socket with the name that is also used by the server app in kStraight mode (this is the default)
///     #. Verify that the connection was successful
///     #. Notify server that we are connected.
///     #. Call trySend() on both client and server.
///     #. Verify that the trySend() call was successful
///     #. Call tryReceive()
///     #. Verify that the read value is 42 (client) and 24 (server).
///     #. Notify sender that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data was successful and the received value equals 42 on client side.
/// @endverbatim
TEST(Pipc_Sa_Client_BT, socketBidirectionalCommunication_2)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    ASSERT_EQ(socket.connect(SOCKET_NAME, pimp::ConnectionMode::kStraight), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened socket. Notifying server ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Sending ...";
    EXPECT_EQ(socket.trySend<uint64_t>(24), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for server to send ...";
    socket.wait();

    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 42);

    PIPC_LOG_INFO() << "Received data. Notifying server ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Check that server and client can connect to the socket created by daemon**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///     #. Wait for the daemon to create the socket.
///     #. Connect the Socket with ConnectionMode::kCrossover.
///     #. Verify that the connection was successful.
///     #. Read the value sent by the server.
///     #. Verify that the read value is 42.
///     #. Send a value to the socket using Socket::trySend().
///     #. Verify that the value was sent successfully.
///     #. Wait for the server to receive the value.
///
/// **Expected Result**
///     #. The connect() call is successful.
///     #. The value sent by the server is received by the client.
///     #. Sending value value to the server is successful.
///
/// @endverbatim
TEST(Pipc_Sa_Client_BT, BidirectionalCommunication_WithCrossoverMode)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    PIPC_LOG_INFO() << "Waiting for crossover socket to be created by daemon ...";
    crossover_barrier.wait();

    ASSERT_EQ(socket.connect(SOCKET_NAME_CROSSOVER, pimp::ConnectionMode::kCrossover), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened socket. Waiting for server to send data ...";
    socket.wait();
    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 42);

    PIPC_LOG_INFO() << "Sending data to server ...";
    EXPECT_EQ(socket.trySend<uint64_t>(24), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for the server to receive data ...";
    crossover_barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that MappedPtr::open() can be called concurrently for multiple MappedPtr instances
/// referring to the same shared memory**
///
/// **Test Steps**
///     #. Create a MappedPtr instance and invoke create() method with initial value 1337.
///     #. Verify that the creation of the MappedPtr was successful
///     #. Start as many threads as there are CPU cores on the machine.
///     #. For each thread, do:
///         #. Set thread affinity to the CPU core (such that each thread runs on a different core)
///         #. Wait until all threads are ready using a barrier
///         #. Concurrently invoke MappedPtr::open()
///         #. Read the value from the MappedPtr and verify that it is 1337
///         #. Wait for all other threads to reach this point before destructing MappedPtr instance
///     #. Wait until all threads have finished
///
/// **Expected Result**
///     #. MappedPtr::open() succeeds for all threads.
///     #. All threads successfully read the value 1337.
///
/// To have more credible evidence, the test is executed 10 times in a row.
///
/// @endverbatim
TEST_P(Pipc_Sa_Concurrency_BT, ConcurrentlyOpenMappedPtr)
{
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{"ConcurrentlyOpenMappedPtr"}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(mappedPtr.create(0644U, 1337), ReturnCode::kOk);

    std::vector<std::thread> threads;
    for (auto i = 0U; i < cpuCount; ++i)
    {
        threads.emplace_back([i, this] {
            // Set thread affinity
            CurrentThreadSetRunmask(i);

            shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{"ConcurrentlyOpenMappedPtr"}};
            ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

            // Wait until all threads are ready
            pthread_barrier_wait(&barrier);

            // Concurrently invoke MappedPtr::open()
            ASSERT_EQ(mappedPtr.open(), ReturnCode::kOk);
            ASSERT_EQ(*mappedPtr, 1337);

            // Wait until all threads are finished
            pthread_barrier_wait(&barrier);
        });
    }
    // Wait for all threads to finish
    for (auto& thread : threads)
    {
        thread.join();
    }
}

/**
 * @brief Helper function to print current active groups
 *
 * This function is used to print the current active groups of the process and exists for debugging only
 *
 * @return true if the groups could be printed, false otherwise
 */
bool printGroups()
{
#if PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_INFO
    // First, find out how many groups there are
    int ngroups = getgroups(0, nullptr);
    if (ngroups == -1)
    {
        PIPC_LOG_ERROR() << "Error getting the number of groups";
        return false;
    }

    // Allocate a vector to hold all the group IDs
    std::vector<gid_t> groups(ngroups);

    // Now call getgroups again to fill the vector with group IDs
    if (getgroups(ngroups, groups.data()) == -1)
    {
        PIPC_LOG_ERROR() << "Error getting the group IDs";
        return false;
    }

    // Print the group IDs
    std::string output("Current supplement group IDs: ");
    for (gid_t group : groups)
    {
        output += std::to_string(group) + " ";
    }

    PIPC_LOG_INFO() << output;
#endif
    return true;
}

INSTANTIATE_TEST_CASE_P(ShmemClientConcurrencyTests, Pipc_Sa_Concurrency_BT, ::testing::Range(0, 10));

/// @addtogroup BT_Pipc_Sa_Client_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that access permissions are set correctly on the client side**
///
/// :need:`SWS_PIPC_SA_00043`
///
/// **Test Steps**
///     #. Set effective user id and group id according to parameter
///     #. Connect to the socket
///     #. Depending on used parameters: Receive and send data to/from server
///     #. NOTE: Test is executed with different permission settings to cover most important combinations
///
/// **Expected Result**
///     #. Connect fails if the client does not have the required permissions and vice versa
///
/// @endverbatim
TEST_P(Pipc_Sa_Acl_Params, testAccessPermissionsClientSide)
{
    pipc::utils::Permission permission = std::get<0>(GetParam());
    uid_t permitted_uid                = std::get<1>(GetParam());
    uid_t accessed_uid                 = std::get<2>(GetParam());
    gid_t permitted_gid                = std::get<3>(GetParam());
    gid_t accessed_gid                 = std::get<4>(GetParam());

    setEffectiveUidAndGid(accessed_uid, accessed_gid);
    ASSERT_TRUE(printGroups());

    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    PIPC_LOG_INFO() << "Waiting for server to create socket ...";
    barrier.wait();

    if (!isSocketConnectAllowed(permission, permitted_uid, accessed_uid, permitted_gid, accessed_gid))
    {
        PIPC_LOG_INFO() << "Connect to socket should fail";
        ASSERT_EQ(socket.connect(SOCKET_NAME), ReturnCode::kPermissionDenied);
        barrier.wait();
        return;
    }

    PIPC_LOG_INFO() << "Connect to socket ...";
    ASSERT_EQ(socket.connect(SOCKET_NAME), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Opened socket. Notifying server ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Sending ...";
    EXPECT_EQ(socket.trySend<uint64_t>(24), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for server to send ...";
    socket.wait();

    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);

    EXPECT_EQ(value, 42);

    PIPC_LOG_INFO() << "Received data. Notifying server ...";
    barrier.wait();
}

INSTANTIATE_TEST_SUITE_P(WithNonRootUserVerifyingAclUserAccess,
                         Pipc_Sa_Acl_Params,
                         withNonRootUserVerifyingAclUserAccessValues,
                         aclParamsTestNameGenerator);
INSTANTIATE_TEST_SUITE_P(WithRootUserVerifyingAclUserAccess,
                         Pipc_Sa_Acl_Params,
                         withRootUserVerifyingAclUserAccessValues,
                         aclParamsTestNameGenerator);
INSTANTIATE_TEST_SUITE_P(WithGroupVerifyingAclGroupAccess,
                         Pipc_Sa_Acl_Params,
                         withGroupVerifyingAclGroupAccessValues,
                         aclParamsTestNameGenerator);
INSTANTIATE_TEST_SUITE_P(withGroupVerifyingAclGroupAccess,
                         Pipc_Sa_Acl_Params,
                         withRootGroupVerifyingAclGroupObjAccessValues,
                         aclParamsTestNameGenerator);
INSTANTIATE_TEST_SUITE_P(WithOthersVerifyingNoAccess,
                         Pipc_Sa_Acl_Params,
                         withOthersVerifyingNoAccessValues,
                         aclParamsTestNameGenerator);
