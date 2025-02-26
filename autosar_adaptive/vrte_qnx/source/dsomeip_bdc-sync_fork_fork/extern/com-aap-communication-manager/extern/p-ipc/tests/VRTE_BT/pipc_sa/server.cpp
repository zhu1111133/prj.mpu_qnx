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
#include "pipc/psx/AccessControlList.hpp"
#include "pipc/utils/StringView.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <iostream>
#include <thread>

// clang-format off
/// @defgroup BT_Pipc_Sa_Server_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Pipc_Sa_Server_BT
///     :id: TS_BT_PIPC_SA_SERVER
///     :status: accepted
///     :tests: SWS_PIPC_SA_00002, SWS_PIPC_SA_00004, SWS_PIPC_SA_00017, SWS_PIPC_SA_00019, SWS_PIPC_SA_00021,
///             SWS_PIPC_SA_00025, SWS_PIPC_SA_00022, SWS_PIPC_SA_00031, SWS_PIPC_SA_00032, SWS_PIPC_SA_00033,
///             SWS_PIPC_SA_00034, SWS_PIPC_SA_00035, SWS_PIPC_SA_00038, SWS_PIPC_SA_00039, SWS_PIPC_SA_00040,
///             SWS_PIPC_SA_00043, SWS_PIPC_SA_00044, SWS_PIPC_SA_00046, SWS_PIPC_SA_00048, SWS_PIPC_SA_00050,
///             SWS_PIPC_SA_00052, SWS_PIPC_SA_00053, SWS_PIPC_SA_00062, SWS_PIPC_SA_00064, SB_LIB_PIPC_SA
///     :tags: test_interface, test_req_based, test_boundary, test_equi_class
///
///     - ReturnCode pipc::shmem::MappedPtr::create(mode_t mode, Args&&... args) noexcept(noexcept(T(std::forward<Args>(args)...)))
///         - equivalence class testing: applicable, combination of constness property of the data type and `mode` param results in the following classes: [client: r/w, server: r/w], [client: r/o, server: r/w], [client: r/o, server: r/o]
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is applicable, SWS_PIPC_SA_00044
///         - interface testing: applicable, *create* is a public function of the MappedPtr class and is tested here
///         - fault injection testing: not applicable, faults are tested on UT due to required mocking of syscalls
///
///     - ReturnCode pipc::shmem::Mapping::create(int oflag, mode_t mode, size_t size)
///         - equivalence class testing: applicable, partitions for size: [0] (invalid), [1..MAX] (valid) whereas MAX
///           depends on the available memory on the machine and cannot be covered in tests (max value tested is 1048^2)
///         - boundary testing: applicable, min boundary values for `size` partition are tested, exemplary larger values
///           tested
///         - requirement based testing: applicable, requirements SWS_PIPC_SA_00064, SWS_PIPC_SA_00046 verified for this API
///         - interface testing: applicable, *create* is a public function of the MappedPtr class and is tested here
///         - fault injection testing: not applicable, faults are tested on UT due to required mocking of syscalls
///
///      - template<size_t MaxPayload, size_t N, bool HasNotifier = false> class Socket
///         - equivalence class testing: applicable for the template parameters
///             - MaxPayload: [0..7] (invalid), [8..MAX] (valid) whereas MAX depends on the available memory on the machine
///               and cannot be covered in tests (max value tested is 8192)
///             - N: [0..3] (invalid), [2^(1..15) < UINT16_MAX] (valid)
///             - HasNotifier: [false] (valid), [true] (valid)
///             - Note: Invalid classes cannot be tested here, as the code cannot be compiled
///
///         - boundary testing: applicable, minimum values for MaxPayload and N tested, maximum value for N tested and reasonable maximum value for MaxPayload tested 
///           (the real maximum cannot be covered due to limited available memory).
///         - requirement based testing: applicable, see SWS_PIPC_SA_00031 and SWS_PIPC_SA_00032
///         - interface testing: applicable, because Socket class definition is part of the public API
///         - fault injection testing: applicable, not-enough-memory scenario tested. Invalid template values prevented by compile-time checks.
///
///     - ReturnCode pipc::pimp::Socket::ReturnCode create(const char* name, mode_t mode = 0600U) noexcept
///         - equivalence class testing: not applicable, multiple partitions can be identified here, such as invalid values, valid values, but only the valid values for socket name are in scope of this BT, more extensive testing in Pimp_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: is applicable, requirements are present, but they are tested more extensively in COM
///         - interface testing: applicable, because *create* is a public function of the class Socket, and it is tested here
///
///     - ReturnCode pipc::pimp::Socket::tryReceive(T& val) noexcept
///         - equivalence class testing: not applicable, no partitions identified here, only one value is received, 24, and the scope of the BT is to test PIPC-SA
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: is applicable, requirements are present, but they are tested more extensively in COM
///         - interface testing: applicable, because *tryReceive* is a public function of the class Socket, and it is tested here
///
///     - ReturnCode pipc::pimp::Socket::trySend(const T& val) noexcept
///        - equivalence class testing: applicable
///           - partitions for return value are [returnValue=kOk], [returnValue != kOk]
///           - no partitions for val identified, method is tested with different types with different properties (e.g. primitive types, pod types)
///
///         - boundary testing: not applicable, no boundaries identified
///         - requirement based testing: is applicable, see SWS_PIPC_SA_00021 and SWS_PIPC_SA_00040
///         - interface testing: applicable, because *trySend* is a public function of the class Socket, and it is tested here
///         - fault injection testing: not applicable, faults are tested on UT due to required mocking of syscalls. Only "fault" tested at BT is the queue full scenario.
///
///     - ReturnCode trySendEmplace(Args&&... args) noexcept
///        - equivalence class testing: applicable
///           - partitions for return value are [returnValue=kOk], [returnValue != kOk]
///           - no partitions for args identified, method is tested with different types with different properties (e.g. copyable, movable, non-copyable, non-movable)
///
///         - boundary testing: not applicable, no boundaries identified
///         - requirement based testing: is applicable, see SWS_PIPC_SA_00040 and SWS_PIPC_SA_00022
///         - interface testing: applicable, because *trySendEmplace* is a public function of the class Socket, and it is tested here
///         - fault injection testing: not applicable, faults are tested on UT due to required mocking of syscalls. Only "fault" tested at BT is the queue full scenario.
///
///     .. doxygengroup:: BT_Pipc_Sa_Server_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can exchange primitive data between processes**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance and call create() with mode 0644 (owner can read and write, other users can
///        only read) and initial value 0.
///     #. Verify that the creation was successful
///     #. Notify the client that the MappedPtr was created.
///     #. Wait for the client to open the MappedPtr.
///     #. Write 42 to the MappedPtr.
///     #. Notify the client that write is complete.
///     #. Wait for the client to read.
///
/// **Expected Result**
///     #. create() of the MappedPtr instance was successful.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, mappedPtr_withPrimitivetype)
{
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{MAPPED_PTR_NAME}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

    ASSERT_EQ(mappedPtr.create(0644U, 0), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created MappedPtr. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to open ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Writing ...";
    *mappedPtr = 42;
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to read ...";
    barrier.wait();
}

// Workaround - client uses a fixture to switch uid to non-root
// Need also a dummy fixture here so that the execution order of tests is same as
// in client code
class Pipc_Sa_Server_MappedPtr_Access_BT : public testing::Test
{
};

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can exchange data with a process which has readonly access**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance and call create() with mode 0644 (owner can read and write, other users can
///        only read) and initial value 0.
///     #. Verify that the creation was successful
///     #. Verify that server can write to the shared memory, by setting the value to 999
///     #. Notify the client that the MappedPtr was created.
///     #. Wait for the client to open the MappedPtr.
///
/// **Expected Result**
///     #. create() of the MappedPtr instance was successful.
///     #. server can still write to the shared memory.
/// @endverbatim
TEST_F(Pipc_Sa_Server_MappedPtr_Access_BT, MappedPtr_ClientWithReadonlyAccess)
{
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(mappedPtr.create(0644, 0), ReturnCode::kOk);
    *mappedPtr = 999;

    PIPC_LOG_INFO() << "Created MappedPtr. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to open ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr cannot be opened by client if client has neither read nor write access to
/// the shared memory file**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance and call create() with mode 0600 (owner can read and write, other users can
///        neither read nor write) and initial value 0.
///     #. Verify that the creation was successful
///     #. Verify that server can write to the shared memory, by setting the value to 999
///     #. Notify the client that the MappedPtr was created.
///     #. Wait for the client to open the MappedPtr.
///
/// **Expected Result**
///     #. create() of the MappedPtr instance was successful.
///     #. server can still write to the shared memory.
/// @endverbatim
TEST_F(Pipc_Sa_Server_MappedPtr_Access_BT, MappedPtr_ClientWithoutReadOrWriteAccess)
{
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(mappedPtr.create(0600U, 0), ReturnCode::kOk);

    *mappedPtr = 999;
    PIPC_LOG_INFO() << "Created MappedPtr. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to open and write value ...";
    barrier.wait();
}
/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can be used to exchange readonly data between two processes**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance with const datatype and call create() with mode 0640U
///        (owner can read and write, group can only read) and initial value 999.
///     #. Verify that the creation was successful
///     #. Notify the client that the MappedPtr was created.
///     #. Wait for the client to open the MappedPtr.
///     #. Verify that the MappedPtr still has its initial value of 999.
///
/// **Expected Result**
///     #. create() of the MappedPtr instance was successful.
///     #. MappedPtr continues to have its initial value, no modifications by client.
/// @endverbatim
TEST_F(Pipc_Sa_Server_MappedPtr_Access_BT, MappedPtr_ServerAndClientWithReadonlyAccess)
{
    shmem::MappedPtr<const int> readonlyMappedPtr{pipc::utils::StringView{testName()}};
    ASSERT_EQ(readonlyMappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(readonlyMappedPtr.create(0640U, 999), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created MappedPtr. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to open ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Checking if server can read the value ...";
    ASSERT_EQ(*readonlyMappedPtr, 999);
}

template<typename T>
class Pipc_Sa_Server_MappingTypes_BT : public testing::Test
{
};
TYPED_TEST_SUITE_P(Pipc_Sa_Server_MappingTypes_BT);

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check MappedPtr can exchange complex data between processes**
///
/// **Test Steps**
///     #. Construct a MappedPtr instance and call create() with mode 0644 (owner can read and write, other users can
///        only read) and default initialized pod type.
///     #. Verify that the creation was successful
///     #. Notify the client that the MappedPtr was created.
///     #. Assign values to the MappedPtr pod type.
///     #. Notify the client that write is complete.
///     #. Wait for the client to read.
///     #. Change the MappedPtr pod values and notify client.
///     #. Wait for client to write data to the MappedPtr.
///     #. Read and verify the data written by the client
///
/// **Expected Result**
///     #. create() of the MappedPtr instance was successful.
///     #. Values successfully written to MappedPtr by Server.
///     #. New Values successfully read from MappedPtr by Server and compared against expected values.
///
/// The test is executed multiple times with different POD types with different properties:
///   .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///      :language: cpp
///      :start-after: start_mappedptr_types
///      :end-before: end_mappedptr_types
///
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Server_MappingTypes_BT, mappedPtr_withPodtype)
{
    shmem::MappedPtr<TypeParam> mappedPtr{pipc::utils::StringView{typeid(TypeParam).name()}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(mappedPtr.create(0644U), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created MappedPtr. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Writing data to MappedPtr...";
    mappedPtr->assignValues();
    mappedPtr->checkValues();
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to read ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Resetting values ...";
    mappedPtr->clearValues();
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to write values ...";
    barrier.wait();
    ASSERT_TRUE(mappedPtr->checkValues());
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Server_MappingTypes_BT, mappedPtr_withPodtype);
INSTANTIATE_TYPED_TEST_SUITE_P(MappedPtrWithPodTypes, Pipc_Sa_Server_MappingTypes_BT, MappedPtrPODTypes);

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Check that messages sent to socket connected ConnectionMode::kLoopBack are received by the same process**
///
/// **Test Steps**
///     #. Construct a Socket instance without notifier and call create().
///     #. Verify that the creation of the socket was successful
///     #. Write value 42 into the Socket.
///     #. Wait for the client to connect and read the value.
///     #. Wait for the client to write data to the socket in loop-back mode.
///     #. Try reading data from the Socket
///     #. Verify that no data can be read (kQueueEmpty return code)
///     #. Wait for the client to finish reading its own data.
///
/// **Expected Result**
///     #. create() of the Socket instance was successful.
///     #. Sending value to the socket was successful.
///     #. Server does not receive values written by client in loop-back mode.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, socketLoopBackMode)
{
    pimp::Socket<sizeof(uint64_t), 4, false> socket;
    ASSERT_EQ(socket.create(SOCKET_NAME), ReturnCode::kOk);
    EXPECT_EQ(socket.trySend<uint64_t>(42), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created socket and written data. Notifying client ...";
    barrier.wait();
    PIPC_LOG_INFO() << "Wait for client to send data ...";
    barrier.wait();

    uint64_t value;
    ASSERT_EQ(socket.tryReceive(value), ReturnCode::kQueueEmpty);

    PIPC_LOG_INFO() << "Wait for client to finish ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Socket can exchange data between processes**
///
/// **Test Steps**
///     #. Construct a Socket instance and call create().
///     #. Verify that the creation of the socket was successful
///     #. Notify the client that the socket was created.
///     #. Wait for the client to connect.
///     #. Send 42.
///     #. Verify that the sending was successful
///     #. Wait for the client to read.
///
/// **Expected Result**
///     #. create() of the Socket instance was successful.
///     #. Sending was successful.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, socketBidirectionalCommunication)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    ASSERT_EQ(socket.create(SOCKET_NAME), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created socket. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to connect ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Sending ...";
    EXPECT_EQ(socket.trySend<uint64_t>(42), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for client to receive ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00031`, :need:`SWS_PIPC_SA_00032`
///
/// **Test Case: Check Socket instantiated with different payload size and different max element count
/// can successfully exchange data between processes**
///
/// **Test Steps**
///     #. Construct a Socket instance with notifier and call create().
///        The socket is constructed with different payload size and max element count for different test runs:
///     #. .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///           :language: cpp
///           :start-after: start_socket_size_types
///           :end-before: end_socket_size_types
///     #. Verify that the creation of the socket was successful
///     #. Send randomly generated payload, filling the socket to maximum capacity.
///     #. Verify that the sending was successful
///     #. Invoke Socket::trySend() method one more time
///     #. Verify that the sending fails with kQueueFull error code
///     #. Wait for the client to read all messages.
///
/// **Expected Result**
///     #. create() of the Socket instance was successful.
///     #. Sending was successful.
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Socket_Size_BT, SocketWithDifferentSizes)
{
    const std::string socketName{uniqueNameForTypedTest<TypeParam>()};
    const std::size_t payloadSize     = Pipc_Sa_Socket_Size_BT<TypeParam>::payloadSize;
    const std::size_t maxElementCount = Pipc_Sa_Socket_Size_BT<TypeParam>::elementCount;
    typename TypeParam::Socket socket;

    ASSERT_EQ(socket.create(socketName.c_str()), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created socket with name " << socketName << ", payload size " << payloadSize
                    << ", element count: " << maxElementCount;

    PIPC_LOG_INFO() << "Sending " << payloadSize << " bytes payload " << maxElementCount << " times...";
    for (std::size_t i = 0; i < maxElementCount; ++i)
    {
        typename TypeParam::PayloadType payload = Pipc_Sa_Socket_Size_BT<TypeParam>::generatePayload();
        EXPECT_EQ(socket.trySend(payload), ReturnCode::kOk);
    }

    typename TypeParam::PayloadType payload{};
    EXPECT_EQ(socket.trySend(payload), ReturnCode::kQueueFull);

    PIPC_LOG_INFO() << "Notifying client ...";
    barrier.wait();
    PIPC_LOG_INFO() << "Waiting for client to receive ...";
    barrier.wait();
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Socket_Size_BT, SocketWithDifferentSizes);
INSTANTIATE_TYPED_TEST_SUITE_P(SocketWithDifferentSizes, Pipc_Sa_Socket_Size_BT, TestedSocketSizeConfigs);

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00040`, :need:`SWS_PIPC_SA_00022`, :need:`SWS_PIPC_SA_00021`
///
/// **Test Case: Send a POD struct once with Socket::trySend, once with inplace construction using Socket::trySendEmplace**
///
/// **Test Steps**
///     #. Construct a Socket instance and call create().
///     #. Verify that the creation of the socket was successful
///     #. Invoke Socket::trySend<PodStruct>(payload) with a prepared PodStruct object
///     #. Verify that trySend was successful
///     #. Invoke Socket::trySendEmplace<PodStruct>(...) with individual PodStruct constructor arguments
///     #. Verify that trySendEmplace was successful
///     #. Notify the client that the socket was created.
///     #. Wait for the client to connect.
///     #. Wait for the client to read.
///
/// **Expected Result**
///     #. create() of the Socket instance was successful.
///     #. Payload was successfully sent via Socket::trySend (copying the payload) and Socket::trySendEmplace (in-place
///        construction)
///
/// @endverbatim
TEST(Pipc_Sa_Server_BT, SocketSendingComplexType)
{
    pimp::Socket<sizeof(PodStruct), 4, true> socketPodStruct;
    ASSERT_EQ(socketPodStruct.create(uniqueNameForTypedTest<PodStruct>().c_str()), ReturnCode::kOk);
    PodStruct payload1{};
    payload1.assignValues();
    ASSERT_EQ(socketPodStruct.trySend<PodStruct>(payload1), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.trySendEmplace<PodStruct>(payload1.a, payload1.arr, payload1.x, payload1.y, payload1.z),
              ReturnCode::kOk);

    PIPC_LOG_INFO() << "Notifying client ...";
    barrier.wait();
    PIPC_LOG_INFO() << "Waiting for client to receive ...";
    barrier.wait();
}
template<typename T>
class Pipc_Sa_Server_SocketTypes_BT : public testing::Test
{
};
TYPED_TEST_SUITE_P(Pipc_Sa_Server_SocketTypes_BT);

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00040`, :need:`SWS_PIPC_SA_00022`, :need:`SWS_PIPC_SA_00021`
///
/// **Test Case: Send different POD struct types with inplace construction using Socket::trySendEmplace**
///
/// **Test Steps**
///     #. Construct a Socket instance and call create().
///     #. Verify that the creation of the socket was successful
///     #. Invoke Socket::trySendEmplace<PodStruct>(..) with different datatypes that have different properties:
///         .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///            :language: cpp
///            :start-after: start_socket_emplace_types
///            :end-before: end_socket_emplace_types
///
///         #. Invoke Socket::trySendEmplace<PodStruct>(...) four times to completely fill the socket constructing the
///            PodStruct in place
///         #. Verify that trySendEmplace was successful
///         #. Invoke Socket::trySendEmplace<PodStruct>(...) another time
///         #. Verify that Socket::trySendEmplace fails with kQueueFull error code
///     #. Notify the client that the socket was created.
///     #. Wait for the client to read.
///
/// **Expected Result**
///     #. create() of the Socket instance was successful.
///     #. Payload was successfully sent via Socket::trySendEmplace for all types
///        (including non-copyable and non-movable type, so we can be sure that the object was in-place constructed and
///        not copied)
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Server_SocketTypes_BT, SocketSendEmplace_TryPeek_TryPop)
{
    pimp::Socket<sizeof(TypeParam), 4, true> socketPodStruct;
    ASSERT_EQ(socketPodStruct.create(uniqueNameForTypedTest<TypeParam>().c_str()), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.template trySendEmplace<TypeParam>(1336), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.template trySendEmplace<TypeParam>(1337), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.template trySendEmplace<TypeParam>(1338), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.template trySendEmplace<TypeParam>(1339), ReturnCode::kOk);
    ASSERT_EQ(socketPodStruct.template trySendEmplace<TypeParam>(1340), ReturnCode::kQueueFull);

    PIPC_LOG_INFO() << "Created Socket. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Notifying client ...";
    barrier.wait();
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Server_SocketTypes_BT, SocketSendEmplace_TryPeek_TryPop);
INSTANTIATE_TYPED_TEST_SUITE_P(SocketSendingPodTypes, Pipc_Sa_Server_SocketTypes_BT, SocketPODTypes);

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Socket can exchange data between processes "at the same time"**
///
/// **Test Steps**
///     #. Construct a Socket instance with a notifier.
///     #. Verify that the creation of the socket was successful
///     #. Wait for the server to call create() on its Socket instance.
///     #. Connect the Socket with the name that was also used by the server app.
///     #. Notify server that we are connected.
///     #. Call trySend() on both client and server.
///     #. Verify that the send was successful
///     #. Call tryReceive()
///     #. Verify that the read value is 42 (client) and 24 (server).
///     #. Notify sender that receive was complete.
///
/// **Expected Result**
///     #. The connect() call was successful.
///     #. Receiving data was successful.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, socketBidirectionalCommunication_2)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    ASSERT_EQ(socket.create(SOCKET_NAME), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Created socket. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to connect ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Sending ...";
    EXPECT_EQ(socket.trySend<uint64_t>(42), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for client to send ...";
    socket.wait();

    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 24);

    PIPC_LOG_INFO() << "Waiting for client to receive ...";
    barrier.wait();
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Check that server and client can connect to the socket created by daemon**
///
/// **Test Steps**
///     #. Construct a Socket instance.
///     #. Wait for the daemon to create the socket.
///     #. Connect to the Socket with ConnectionMode::kStraight.
///     #. Verify that the connection was successful.
///     #. Send a value to the socket using Socket::trySend().
///     #. Verify that the value was sent successfully.
///     #. Wait for the client to send a value.
///     #. Read the value sent by the client and compare it against the expected value.
///
/// **Expected Result**
///     #. The connect() call is successful.
///     #. Sending value value to the client is successful.
///     #. The value sent by the client is received by the server.
///
/// @endverbatim
TEST(Pipc_Sa_Server_BT, BidirectionalCommunication_WithCrossoverMode)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;

    PIPC_LOG_INFO() << "Waiting for crossover socket to be created by daemon ...";
    crossover_barrier.wait();

    PIPC_LOG_INFO() << "Connection to socket with ConnectionMode::kCrossover ...";
    ASSERT_EQ(socket.connect(SOCKET_NAME_CROSSOVER, pimp::ConnectionMode::kStraight), ReturnCode::kOk);
    EXPECT_EQ(socket.trySend<uint64_t>(42), ReturnCode::kOk);

    socket.wait();
    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 24);

    crossover_barrier.wait();
}

namespace helper
{
/// @brief Checks if a file exists
/// @param[in] filename Full path to the file
/// @return True if the file exists, else false
bool fileExists(const std::string& filename)
{
    struct stat buf
    {
    };
    return (stat(filename.c_str(), &buf) == 0);
}

/// @brief Get the size of a shared memory file
/// @param[in] fd File descriptor of the shared memory
/// @return Size of the shared memory file in bytes
std::size_t getShmemSize(int fd)
{
    struct stat buf
    {
    };
    const int rc = fstat(fd, &buf);
    if (rc == 0)
    {
        return buf.st_size;
    }
    else
    {
        return 0;
    }
}

/// @brief Construct the expected shared memory file path
/// @param[in] name The name of the shared memory
/// @return Shared memory path (considering the OS variation)
std::string getExpectedShmemFileName(const char* name)
{
#ifndef __QNXNTO__
    return "/dev/shm/" + std::string(name);
#else
    return "/dev/shmem/" + std::string(name);
#endif
}
} // namespace helper

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00031`, :need:`SWS_PIPC_SA_00032`
///
/// **Test Case: Socket::create() returns out of memory error when not enough memory is available
/// for the given MaxPayload and max number of elements**
///
/// **Test Steps**
///     #. Construct a Socket instance with very large payload size and max number of elements and call create().
/// **Expected Result**
///     #. create() returns kOutOfMemory error code.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, SocketConstructionFails_IfNotEnoughMemoryAvailable)
{
    {
        pimp::Socket<UINT16_MAX * 8, 32768, true> socket;
        ASSERT_EQ(socket.create("out_of_memory"), ReturnCode::kOutOfMemory);
    }

    // cleanup, otherwise the shared memory file will remain
    std::remove(helper::getExpectedShmemFileName("out_of_memory").c_str());
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if MappedPtr class creates the SharedMemory in the expected location**
///
/// :need:`SWS_PIPC_SA_00064`
///
/// **Test Steps**
///     #. Construct a MappedPtr instance, specifying the shmem name in the constructor and call create()
///     #. Verify that the creation was successful
///
/// **Expected Result**
///     #. Before creating the MappedPtr, the shared memory file /dev/shm/mapped_ptr (linux) or /dev/shmem/mapped_ptr
///        (QNX) does not exist.
///     #. After creating the MappedPtr, the shared memory file /dev/shm/mapped_ptr (linux) or /dev/shmem/mapped_ptr
///        (QNX) does exist.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, sharedMemoryLocation_MappedPtr)
{
    const std::string expectedName = helper::getExpectedShmemFileName(MAPPED_PTR_NAME);
    shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{MAPPED_PTR_NAME}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

    ASSERT_FALSE(helper::fileExists(expectedName));
    ASSERT_EQ(mappedPtr.create(0644U, 0), ReturnCode::kOk);
    ASSERT_TRUE(helper::fileExists(expectedName));
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if Mapping class creates the SharedMemory in the expected location**
///
/// :need:`SWS_PIPC_SA_00064`
///
/// **Test Steps**
///     #. Construct a Mapping instance using default constructor
///     #. Invoke create() method with setting the name to "mapping"
///     #. Verify that the creation was successful
///
/// **Expected Result**
///     #. Before invoking create() method, the shared memory file /dev/shm/mapping (linux) or /dev/shmem/mapping (QNX)
///        **does not** exist.
///     #. After invoking create() method, the shared memory file /dev/shm/mapping (linux) or /dev/shmem/mapping (QNX)
///        **does** exist.
/// @endverbatim
TEST(Pipc_Sa_Server_BT, sharedMemoryLocation_Mapping)
{
    const std::string expectedName = helper::getExpectedShmemFileName("mapping");
    shmem::Mapping mapping;
    ASSERT_FALSE(helper::fileExists(expectedName));
    const auto result = mapping.create("mapping", O_RDWR, 0644U, 1024U);
    ASSERT_EQ(result, ReturnCode::kOk);
    ASSERT_TRUE(helper::fileExists(expectedName));
}
template<typename T>
class Pipc_Sa_Server_MappingTypes_Size_BT : public testing::Test
{
};
TYPED_TEST_SUITE_P(Pipc_Sa_Server_MappingTypes_Size_BT);
// start_primitiveTypes
using PrimitiveTypes = testing::Types<int, long, bool, float>;
// end_primitiveTypes

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that MappedPtr class creates the shared memory with the requested size**
///
/// :need:`SWS_PIPC_SA_00046`
///
/// **Test Steps**
///     #. Construct a MappedPtr instance with different primitive and pod types:
///         .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/common.hpp
///            :language: cpp
///            :start-after: start_mappedptr_types
///            :end-before: end_mappedptr_types
///         .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/server.cpp
///            :language: cpp
///            :start-after: start_primitiveTypes
///            :end-before: end_primitiveTypes
///     #. Verify that the creation was successful
///
/// **Expected Result**
///     #. Shared memory is created with the size of the specified type (target size determined with `sizeof` function).
/// @endverbatim
TYPED_TEST_P(Pipc_Sa_Server_MappingTypes_Size_BT, MappedPtr_CreateWithDifferentlySizedTypes)
{
    shmem::MappedPtr<TypeParam> mappedPtr{pipc::utils::StringView{MAPPED_PTR_NAME}};
    ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    ASSERT_EQ(mappedPtr.create(0644U), ReturnCode::kOk);
    ASSERT_EQ(helper::getShmemSize(mappedPtr.getFd()), sizeof(TypeParam));
}
REGISTER_TYPED_TEST_SUITE_P(Pipc_Sa_Server_MappingTypes_Size_BT, MappedPtr_CreateWithDifferentlySizedTypes);
INSTANTIATE_TYPED_TEST_SUITE_P(MappingWithPrimitiveTypes, Pipc_Sa_Server_MappingTypes_Size_BT, PrimitiveTypes);
INSTANTIATE_TYPED_TEST_SUITE_P(MappingWithPodTypes, Pipc_Sa_Server_MappingTypes_Size_BT, MappedPtrPODTypes);

class Pipc_Sa_Server_Parameterized_Size_BT : public testing::TestWithParam<std::size_t>
{
};
// start_mappingSizeArray
const auto mappingSizeArray = testing::Values(1, 4, 8, 128, 1024, 2048, 1024 * 1024);
// end_mappingSizeArray

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Mapping class creates the shared memory with the requested size**
///
/// :need:`SWS_PIPC_SA_00046`
///
/// **Test Steps**
///     #. Construct a Mapping instance, invoking create() method with different size values
///         .. literalinclude:: ../../../tests/VRTE_BT/pipc_sa/server.cpp
///            :language: cpp
///            :start-after: start_mappingSizeArray
///            :end-before: end_mappingSizeArray
///     #. Verify that the creation was successful
///
/// **Expected Result**
///     #. Shared memory is created with the specified size
/// @endverbatim
TEST_P(Pipc_Sa_Server_Parameterized_Size_BT, sharedMemorySize_Mapping)
{
    const std::size_t sizeInBytes = GetParam();
    shmem::Mapping mapping;
    const auto result = mapping.create("mapping", O_RDWR, 0644U, sizeInBytes);
    ASSERT_EQ(result, ReturnCode::kOk);
    ASSERT_EQ(helper::getShmemSize(mapping.getFd()), sizeInBytes);
}
INSTANTIATE_TEST_SUITE_P(MappingWithDifferentSize,
                         Pipc_Sa_Server_Parameterized_Size_BT,
                         mappingSizeArray,
                         testing::PrintToStringParamName());

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Mapping class fails to create shared memory if size is 0**
///
/// :need:`SWS_PIPC_SA_00046`
///
/// **Test Steps**
///     #. Construct a Mapping instance, invoking create() method with size 0
///     #. Verify that the creation was unsuccessful
///
/// **Expected Result**
///     #. Shared memory is not created, error code is returned
/// @endverbatim
TEST(Pipc_Sa_Server_BT, MappingWithSize0Fails)
{
    shmem::Mapping mapping;
    ASSERT_NE(mapping.create("mapping", O_RDWR, 0644U, 0U), ReturnCode::kOk);
    ASSERT_EQ(helper::getShmemSize(mapping.getFd()), 0);

    // cleanup, otherwise the shared memory file will remain
    std::remove(helper::getExpectedShmemFileName("mapping").c_str());
}
/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that MappedPtr::create() is atomic such when calling it concurrently only one thread succeeds**
///
/// **Test Steps**
///     #. Start as many threads as there are CPU cores on the machine.
///     #. For each thread, do:
///         #. Set thread affinity to the CPU core (such that each thread runs on a different core)
///         #. Wait until all threads are ready using a barrier
///         #. Concurrently invoke MappedPtr::create()
///         #. Increment an atomic counter if the create() call was successful
///         #. Wait for all other threads to reach this point before destructing MappedPtr instance
///     #. Wait until all threads have finished
///
/// **Expected Result**
///     #. MappedPtr::create() succeeds only for one thread, the atomic counter is 1 after all threads have finished.
///
/// To have more credible evidence, the test is executed 10 times in a row.
///
/// @endverbatim
TEST_P(Pipc_Sa_Concurrency_BT, ConcurrentlyCreatingMappedPtr)
{
    std::atomic<int> successfulCreateCount{0};
    std::vector<std::thread> threads;
    for (auto i = 0U; i < cpuCount; ++i)
    {
        threads.emplace_back([i, this, &successfulCreateCount] {
            // Set thread affinity
            CurrentThreadSetRunmask(i);
            shmem::MappedPtr<int> mappedPtr{pipc::utils::StringView{"ConcurrentlyCreatingMappedPtr"}};
            ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);

            // Wait until all threads are ready
            pthread_barrier_wait(&barrier);

            // Concurrently invoke MappedPtr::create()
            if (mappedPtr.create(0644U, 0) == pipc::ReturnCode::kOk)
            {
                ++successfulCreateCount;
            }

            // Wait until all threads are finished
            pthread_barrier_wait(&barrier);
        });
    }
    // Wait for all threads to finish
    for (auto& thread : threads)
    {
        thread.join();
    }
    // Assert that only one thread succeeded in creating the MappedPtr
    ASSERT_EQ(successfulCreateCount, 1);
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that Socket::create() is atomic such when calling it concurrently only one thread succeeds**
///
/// **Test Steps**
///     #. Start as many threads as there are CPU cores on the machine.
///     #. For each thread, do:
///         #. Set thread affinity to the CPU core (such that each thread runs on a different core)
///         #. Wait until all threads are ready using a barrier
///         #. Concurrently invoke Socket::create()
///         #. Increment an atomic counter if the create() call was successful
///         #. Wait for all other threads to reach this point before destructing Socket instance
///     #. Wait until all threads have finished
///
/// **Expected Result**
///     #. Socket::create() succeeds only for one thread, the atomic counter is 1 after all threads have finished.
///
/// To have more credible evidence, the test is executed 10 times in a row.
///
/// @endverbatim
TEST_P(Pipc_Sa_Concurrency_BT, ConcurrentlyCreatingSocket)
{
    std::atomic<int> successfulCreateCount{0};
    std::vector<std::thread> threads;
    for (auto i = 0U; i < cpuCount; ++i)
    {
        threads.emplace_back([i, this, &successfulCreateCount] {
            // Set thread affinity
            CurrentThreadSetRunmask(i);
            pimp::Socket<sizeof(uint64_t), 4, true> socket;

            // Wait until all threads are ready
            pthread_barrier_wait(&barrier);

            // Concurrently invoke Socket::create()
            if (socket.create("ConcurrentlyCreatingSocket") == pipc::ReturnCode::kOk)
            {
                ++successfulCreateCount;
            }

            // Wait until all threads are finished
            pthread_barrier_wait(&barrier);
        });
    }
    // Wait for all threads to finish
    for (auto& thread : threads)
    {
        thread.join();
    }
    // Assert that only one thread succeeded in creating the MappedPtr
    ASSERT_EQ(successfulCreateCount, 1);
}

namespace helper
{
/// @brief Generate array of random integers between 0...RAND_MAX
/// @tparam SIZE The number of integers to generate
/// @return array of random integers
template<std::size_t SIZE>
std::array<std::uint64_t, SIZE> generateRandomData()
{
    std::array<std::uint64_t, SIZE> data{};
    for (std::size_t i = 0; i < SIZE; i++)
    {
        data[i] = std::rand();
    }
    return data;
}

/// @brief Send and receive data on the given socket
/// @tparam T The type of data to send and receive
/// @tparam SOCKET_SIZE The size of the socket
/// @param socket The socket to send and receive data on
/// @param[in] dataToSend The data to send
/// @param[out] receiveBuffer The buffer to store the received data
template<typename T, std::size_t SOCKET_SIZE>
void socketSendAndReceive(pimp::Socket<sizeof(uint64_t), SOCKET_SIZE, true>& socket,
                          const std::array<T, SOCKET_SIZE> dataToSend,
                          std::array<T, SOCKET_SIZE>& receiveBuffer)
{
    const std::size_t dataSize = dataToSend.size();
    std::size_t receiveIndex   = 0;
    for (std::size_t i = 0; i < dataSize; i++)
    {
        ASSERT_EQ(socket.trySend(dataToSend[i]), pipc::ReturnCode::kOk);
        T val;
        if (socket.tryReceive(val) == pipc::ReturnCode::kOk)
        {
            receiveBuffer[receiveIndex++] = val;
        }
    }
    // Not all data was received yet, some tryReceive calls have failed before
    while (receiveIndex < dataSize)
    {
        socket.wait();
        T val;
        if (socket.tryReceive(val) == pipc::ReturnCode::kOk)
        {
            receiveBuffer[receiveIndex++] = val;
        }
    }
}
} // namespace helper

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that two threads can concurrently send and receive data over a Socket**
///
/// **Test Steps**
///     #. Prepare an array of random data to be send, one for the server and one for the client
///     #. Start a thread for the server
///         #. Set thread affinity to the CPU core 0
///         #. Create a socket
///         #. Wait for the client to connect
///         #. Send the prepared data and continuously receive data, storing it for later comparison
///         #. If not all data was received yet, wait for the client to send the remaining data
///     #. Start a thread for the client
///         #. Set thread affinity to the CPU core 1
///         #. Wait for the server to create the socket
///         #. Connect to the server's socket
///         #. Send the prepared data and continuously receive data, storing it for later comparison
///         #. If not all data was received yet, wait for the server to send the remaining data
///     #. Wait until all threads have finished
///     #. Verify that the received data is the same as the sent data for both client and server
///
/// **Expected Result**
///     #. Both threads can send and receive data concurrently
///     #. The received data is the same as the sent data for both client and server.
///
/// To have more credible evidence, the test is executed 10 times in a row.
///
/// @endverbatim
TEST_P(Pipc_Sa_Concurrency_BT, ConcurrentlySendAndReceiveViaSocket)
{
    constexpr std::size_t dataSize                              = 1024;
    const std::array<std::uint64_t, dataSize> serverSendingData = helper::generateRandomData<dataSize>();
    const std::array<std::uint64_t, dataSize> clientSendingData = helper::generateRandomData<dataSize>();
    std::array<std::uint64_t, dataSize> clientReceivedData{};
    std::array<std::uint64_t, dataSize> serverReceivedData{};

    std::thread serverThread([&] {
        // Set thread affinity
        CurrentThreadSetRunmask(0);
        pimp::Socket<sizeof(uint64_t), dataSize, true> socket;
        ASSERT_EQ(socket.create("ConcurrentlySendAndReceiveViaSocket"), pipc::ReturnCode::kOk);
        // wait for client to be ready
        pthread_barrier_wait(&barrier);
        // Send and receive data
        helper::socketSendAndReceive(socket, serverSendingData, serverReceivedData);
        // Wait for both threads to finish
        pthread_barrier_wait(&barrier);
    });

    std::thread clientThread([&] {
        // Set thread affinity
        CurrentThreadSetRunmask(1);
        pimp::Socket<sizeof(uint64_t), dataSize, true> socket;
        // Wait for server to create the socket
        pthread_barrier_wait(&barrier);
        ASSERT_EQ(socket.connect("ConcurrentlySendAndReceiveViaSocket"), pipc::ReturnCode::kOk);
        // Send and receive data
        helper::socketSendAndReceive(socket, clientSendingData, clientReceivedData);
        // Wait for both threads to finish
        pthread_barrier_wait(&barrier);
    });

    // Wait for all threads to finish
    serverThread.join();
    clientThread.join();

    // Verify received data is the same as sent data for both client and server
    ASSERT_THAT(serverReceivedData, ::testing::ContainerEq(clientSendingData));
    ASSERT_THAT(clientReceivedData, ::testing::ContainerEq(serverSendingData));
}

INSTANTIATE_TEST_CASE_P(PipcSaServerConcurrencyTests, Pipc_Sa_Concurrency_BT, ::testing::Range(0, 10));

void setAccessPermission(const int32_t fd, pipc::utils::Permission permission, uid_t uid, gid_t gid)
{
    pipc::psx::AccessControlList acl{fd};
    ASSERT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, permission), pipc::ReturnCode::kOk);
    // No permissions for others
    ASSERT_EQ(acl.addPermissionEntry(ACL_OTHER, pipc::utils::Permission::kNone), pipc::ReturnCode::kOk);
    ASSERT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, permission), pipc::ReturnCode::kOk);

    ASSERT_EQ(acl.addPermissionEntry(ACL_USER, permission, uid), pipc::ReturnCode::kOk);
    ASSERT_EQ(acl.addPermissionEntry(ACL_GROUP, permission, gid), pipc::ReturnCode::kOk);
    ASSERT_EQ(acl.writePermissionsToFile(), pipc::ReturnCode::kOk);
}

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that access permissions are set correctly on the server side**
///
/// :need:`SWS_PIPC_SA_00043`
///
/// **Test Steps**
///     #. Construct a Socket instance
///     #. Set the access permissions accordingly
///     #. Wait for client to connect
///     #. Depending on used parameters: Receive and send data to/from client
///     #. NOTE: Test is executed with different permission settings to cover most important combinations
///
/// **Expected Result**
///     #. Connect fails if the client does not have the required permissions and vice versa
///
/// @endverbatim
TEST_P(Pipc_Sa_Acl_Params, testAccessPermissionsServerSide)
{
    pipc::utils::Permission permission = std::get<0>(GetParam());
    uid_t permitted_uid                = std::get<1>(GetParam());
    uid_t accessed_uid                 = std::get<2>(GetParam());
    gid_t permitted_gid                = std::get<3>(GetParam());
    gid_t accessed_gid                 = std::get<4>(GetParam());

    pimp::Socket<sizeof(uint64_t), 4, true> socket;
    ASSERT_EQ(socket.create(SOCKET_NAME, 600), ReturnCode::kOk);

    setAccessPermission(socket.getFd(), permission, permitted_uid, permitted_gid);

    PIPC_LOG_INFO() << "Created socket. Notifying client ...";
    barrier.wait();

    PIPC_LOG_INFO() << "Waiting for client to connect ...";
    barrier.wait();

    if (!isSocketConnectAllowed(permission, permitted_uid, accessed_uid, permitted_gid, accessed_gid))
    {
        PIPC_LOG_INFO() << "Server: Connect by client should fail";
        return;
    }

    PIPC_LOG_INFO() << "Sending ...";
    EXPECT_EQ(socket.trySend<uint64_t>(42), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Waiting for client to send ...";
    socket.wait();

    uint64_t value;
    EXPECT_EQ(socket.tryReceive(value), ReturnCode::kOk);
    EXPECT_EQ(value, 24);

    PIPC_LOG_INFO() << "Waiting for client to receive ...";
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

class Pipc_Sa_Owner_Params : public ::testing::WithParamInterface<std::tuple<uid_t, gid_t>>,
                             public TestFixture_RestoreUserAndGroupsInTearDown
{
};

/// @addtogroup BT_Pipc_Sa_Server_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check file owner and access rights**
///
/// :need:`SWS_PIPC_SA_00019`
/// :need:`SWS_PIPC_SA_00048`
///
/// **Test Steps**
///     #. Set effective user and group (RUN1: 0:0; RUN2: 9998:9999)
///     #. Construct a new Mapping file with access permissions to 0640
///     #. Read file permissions, user and group and check if settings are as expected
///
/// **Expected Result**
///     #. The read file permissions are equal to used ones
///
/// @endverbatim

INSTANTIATE_TEST_SUITE_P(VerifyWithVariousUsersAndGroups,
                         Pipc_Sa_Owner_Params,
                         testing::Values(std::make_tuple(0, 0), std::make_tuple(9998, 9999)),
                         [](const testing::TestParamInfo<Pipc_Sa_Owner_Params::ParamType>& info) {
                             std::string name{"uid_"};
                             name += std::to_string(std::get<0>(info.param));
                             name += "_gid_";
                             name += std::to_string(std::get<1>(info.param));
                             return name;
                         });

TEST_P(Pipc_Sa_Owner_Params, testFileOwnerAndAccessRights)
{
    const uid_t kUid = std::get<0>(GetParam());
    const gid_t kGid = std::get<1>(GetParam());
    setEffectiveUidAndGid(kUid, kGid);

    const std::string expectedName = helper::getExpectedShmemFileName("mapping");
    shmem::Mapping mapping;
    ASSERT_FALSE(helper::fileExists(expectedName));
    constexpr mode_t kExpectedMask = 0640U;
    const auto result              = mapping.create("mapping", O_RDWR, kExpectedMask, 1024U);
    ASSERT_EQ(result, ReturnCode::kOk);
    ASSERT_TRUE(helper::fileExists(expectedName));

    // read file permissions, user and group and check if they are as expected
    struct stat fileStat;
    ASSERT_EQ(stat(expectedName.c_str(), &fileStat), 0);
    ASSERT_EQ(fileStat.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO), kExpectedMask);
    ASSERT_EQ(fileStat.st_uid, kUid);
    ASSERT_EQ(fileStat.st_gid, kGid);
}
