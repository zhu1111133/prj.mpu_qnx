//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ipc/IpcClient.hpp"
#include "bosch/vrte/saf/ipc/IpcServer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::Eq;

namespace
{
static constexpr std::uint16_t maxNumberElements = 16;
const ara::core::String ipcName = "my_ipc_name";
using namespace bosch::vrte::saf;
using IpcClient = ipc::IpcClient<ifappl::CheckpointBufferElement, maxNumberElements>;
using IpcServer = ipc::IpcServer<ifappl::CheckpointBufferElement, maxNumberElements>;
}  // namespace

namespace tests
{
namespace componenttests
{

// clang-format off
/// @brief Ipc Component Test
///
/// @page IpcCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Ipc_SCT
///      :id: TS_CT_IPC
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_IPC
///      :tags:
///         test_boundary,
///         test_equi_class,
///         test_interface,
///         test_fault_inj,
///         no_test_req_based,
///         no_test_SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047
///
///      **Test Scope**
///
///          This component test is focusing on Ipc component.
///          The creation of an IPC channel and subsequent reading of data via IpcServer is tested as well as subsequent
///          connection to an IPC channel and writing of data. The interaction is verified as shown in the following
///          sequence diagram
///
///             - :ref:`seq-ipc-construct-connect`.
///             - :ref:`seq-ipc-send-receive`.
///
///          Since the IPC component is only being used with a single data structure `CheckpointBufferElement` (template
///          parameter for IpcServer and IpcSender classes), this data structure is also used here for sending/receiving
///          data.
///
///          The Ipc component is configurable with an Ipc buffer size. Different buffer sizes are tested based on
///          boundary values.
///
///      **Test Design**
///
///          The ipc component is used without modifications. No mocks are used.
///
///      **Test Method Rationales**
///
///        Boundary testing is performed wrt. to the configured IPC buffer size (i.e. `MaxNumberElements` template parameter) and the number of elements sent into the buffer.
///        No requirements-based testing is performed, as there are no specific requirements for IPC communication in isolation. Requirements which refer this component, only fulfill its communication layer via IPC.
///
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///        | Feature                       | Test Method     | Details                                                  | Test case reference                                                              |
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///        | Creating new IPC channel      | Fault Inject.,  | | Successful creation                                    | | `VerifyIpcInitialization`_                                                     |
///        |                               | Equivalence     | | Error:                                                 | |                                                                                |
///        |                               |                 | |   - IPC channel with same name exists                  | | `IpcCreationFails_IfChannelAlreadyExists`_                                     |
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///        | Connecting to IPC channel     | Fault Inject.,  | | Successful connection                                  | | `VerifyIpcInitialization`_                                                     |
///        |                               | Equivalence     | | Error:                                                 | |                                                                                |
///        |                               |                 | |   - IPC channel does not exist                         | | `IpcConnectionFails_IfChannelDoesNotExist`_                                    |
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///        | Sending Data over IPC channel | Fault Inject.,  | | Successful sending (boundary)                          | |                                                                                |
///        |                               | Equivalence,    | |   - Send max number of elements (Configured to 16)     | | Read/Write max elements `VerifyIpcReadWriteOperation`_                         |
///        |                               | Boundary        | |   - Send min number of elements (1)                    | | `VerifyIpcReadWritePayloadBoundary`_                                           |
///        |                               |                 | |   - Send min/max payload structure                     | | `VerifyIpcReadWritePayloadBoundary`_                                           |
///        |                               |                 | | Error:                                                 | |                                                                                |
///        |                               |                 | |   - Socket not initialized                             | | `WriteOperationFails_IfChannelNotInitialized`_                                 |
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///        | Receiving Data over IPC       | Fault Inject.,  | | Successful receiving of data (boundary)                | |                                                                                |
///        |                               | Equivalence,    | |   - Receive max number of elements (Configured to 16)  | | Read/Write max elements `VerifyIpcReadWriteOperation`_                         |
///        |                               | Boundary        | |   - Receive min number of elements (0, 1)              | | 0: `ReadFails_IfNoDataAvailable`_ , 1: `VerifyIpcReadWritePayloadBoundary`_    |
///        |                               |                 | |   - Receive min/max payload structure                  | | `VerifyIpcReadWritePayloadBoundary`_                                           |
///        | channel                       |                 | | Error:                                                 | |                                                                                |
///        |                               |                 | |   - Socket not initialized                             | | `ReadFails_IfClientNotInitialized`_                                            |
///        |                               |                 | |   - Socket Overflow (boundary testing)                 | | `VerifyOverflow_WithMinAndMaxCapacitySize`_                                    |
///        |                               |                 | |   - No data available                                  | | `ReadFails_IfNoDataAvailable`_                                                 |
///        +-------------------------------+-----------------+----------------------------------------------------------+----------------------------------------------------------------------------------+
///
///      **Interface Testing**
///
///        +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///        | Interface                                                       | TestCase                                                                  |
///        +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///        | | Provided interfaces by IPC for sending data:                  | |                                                                         |
///        | | IpcServer::IpcServer()                                        | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcServer::~IpcServer()                                       | | `Destructor_DeletesIpcChannel`_                                         |
///        | | IpcServer::init()                                             | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcServer::sendEmplace()                                      | | `VerifyIpcReadWriteOperation`_                                          |
///        | | Provided interfaces by IPC for receiving data:                | |                                                                         |
///        | | IpcClient::IpcClient()                                        | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcClient::~IpcClient()                                       | | `VerifyIpcReadWriteOperation`_ (no observable behavior)                 |
///        | | IpcClient::init()                                             | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcClient::peek()                                             | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcClient::pop()                                              | | `VerifyIpcReadWriteOperation`_                                          |
///        | | IpcClient::hasOverflow()                                      | | `VerifyOverflow_WithMinAndMaxCapacitySize`_                             |
///        | | Provided interfaces by IPC (supplementary):                   | |                                                                         |
///        | | IpcClient/IpcServer::getPath()                                | | `VerifyIpcInitialization`_                                              |
///        +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///        | | Required interfaces by IPC:                                   | |                                                                         |
///        | | pipc::pimp::Socket                                            | | As IpcClient/IpcServer API is only a wrapper around pipc::pimp::Socket, |
///        | |                                                               | | all test cases make use of this dependency                              |
///        +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///
///      .. doxygenpage:: IpcCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class Ipc_SCT : public ::testing::Test
{
public:
    Ipc_SCT()
    {
    }
};

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of ipc channel and client connection to that channel**
///
/// _`VerifyIpcInitialization`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///     2     | Create and connect ipc client                       | Initialization successful
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, VerifyIpcInitialization)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));
    ASSERT_THAT(server.getPath(), Eq("/" + ipcName));

    // #2
    IpcClient client;
    ASSERT_TRUE(client.init(ipcName));
    ASSERT_THAT(client.getPath(), Eq("/" + ipcName));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of ipc channel fails, if ipc channel with same name already exists**
///
/// _`IpcCreationFails_IfChannelAlreadyExists`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///     2     | Create second ipc server with same name             | Initialization fails
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, IpcCreationFails_IfChannelAlreadyExists)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));

    // #2
    IpcServer server2;
    ASSERT_FALSE(server2.init(ipcName));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify destruction of IpcServer deletes the IPC channel**
///
/// _`Destructor_DeletesIpcChannel`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///     2     | Delete ipc server
///     3     | Create and initialize ipc server with same name     | Initialization successful (no error due to
///           | is in step 1                                        | existing channel with same name)
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, Destructor_DeletesIpcChannel)
{
    // #1+#2
    {
        IpcServer server;
        ASSERT_TRUE(server.init(ipcName));
    }
    // #3
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify connection to ipc channel fails, if ipc channel does not exist**
///
/// _`IpcConnectionFails_IfChannelDoesNotExist`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc client                    | Initialization fails as channel was not
///                                                                   created before
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, IpcConnectionFails_IfChannelDoesNotExist)
{
    IpcClient client;
    ASSERT_FALSE(client.init(ipcName));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sending data fails, if ipc channel was not initialized**
///
/// _`WriteOperationFails_IfChannelNotInitialized`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create ipc server and client                        |
///     2     | Send data over ipc channel                          | Sending fails, channel not initialized
///           | via ipc server and via ipc client API               |
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, WriteOperationFails_IfChannelNotInitialized)
{
    // #1
    IpcServer server;
    IpcClient client;
    ASSERT_FALSE(server.sendEmplace(0, 0));
    ASSERT_FALSE(client.sendEmplace(0, 0));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read operation fails, if no data is available to be read**
///
/// _`ReadFails_IfNoDataAvailable`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server and client         | Initialization successful
///     2     | Attempt to read data from the socket via IPC client | Reading fails for both, no data available
///           | and IPC server                                      |
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, ReadFails_IfNoDataAvailable)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));
    IpcClient client;
    ASSERT_TRUE(client.init(ipcName));
    // #2
    ifappl::CheckpointBufferElement* payload{nullptr};
    ASSERT_THAT(server.peek(payload), Eq(IpcServer::EIpcPeekResult::kNoDataToRead));
    ASSERT_THAT(client.peek(payload), Eq(IpcServer::EIpcPeekResult::kNoDataToRead));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read operation fails, if client was not initialized**
///
/// _`ReadFails_IfClientNotInitialized`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///           | Create ipc client without initialization            |
///     2     | Attempt to read data from the socket via IPC client | Reading fails, client is not initialized
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, ReadFails_IfClientNotInitialized)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));
    IpcClient client;
    // #2
    ifappl::CheckpointBufferElement* payload{nullptr};
    ASSERT_THAT(client.peek(payload), Eq(IpcServer::EIpcPeekResult::kNoDataToRead));
}

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify read and write to the ipc channel**
///
/// _`VerifyIpcReadWriteOperation`
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///     2     | Create and connect ipc client                       | Initialization successful
///     3     | Write payload to the ipc channel, completely
///           | filling the ipc buffer                              | Write operation successful
///     4     | Read all payload from the ipc channel               | All previously written payload received
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(Ipc_SCT, VerifyIpcReadWriteOperation)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));

    // #2
    IpcClient client;
    ASSERT_TRUE(client.init(ipcName));

    // #3
    const std::uint64_t timestampStart = 999;
    for (std::uint32_t i = 0; i < maxNumberElements; i++)
    {
        ASSERT_TRUE(client.sendEmplace(timestampStart + i, i));
    }

    // #4
    for (std::size_t i = 0; i < maxNumberElements; i++)
    {
        ASSERT_FALSE(server.hasOverflow());

        ifappl::CheckpointBufferElement* payload{nullptr};
        ASSERT_THAT(server.peek(payload), Eq(IpcServer::EIpcPeekResult::kOk));
        ASSERT_TRUE(payload != nullptr);
        ASSERT_THAT(payload->checkpointId, Eq(i));
        ASSERT_THAT(payload->timestamp, Eq(timestampStart + i));
        ASSERT_TRUE(server.pop());
    }
    ifappl::CheckpointBufferElement* payload{nullptr};
    ASSERT_THAT(server.peek(payload), Eq(IpcServer::EIpcPeekResult::kNoDataToRead));
}

// clang-format off
/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify read and write of a single payload element with minimum payload values and maximum payload values**
///
/// _`VerifyIpcReadWritePayloadBoundary`
///
/// ========= ============================================================ ================================================
/// Test Step Description                                                  Expected Result
/// ========= ============================================================ ================================================
///     1     | Create and initialize ipc server                           | Initialization successful
///     2     | Create and connect ipc client                              | Initialization successful
///     3     | Write & read payload with minimum data to the ipc channel  | Client Write & server read successful
///           | Timestamp: 0  CheckpointId: 0                              | Same values received
///     4     | Write & read payload with maximum data to the ipc channel  | Client Write & server read successful
///           | Timestamp: UINT64_MAX  CheckpointId: UINT32_MAX            | Same values received
/// ========= ============================================================ ================================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(Ipc_SCT, VerifyIpcReadWritePayloadBoundary)
{
    // #1
    IpcServer server;
    ASSERT_TRUE(server.init(ipcName));

    // #2
    IpcClient client;
    ASSERT_TRUE(client.init(ipcName));

    // #3
    ASSERT_TRUE(client.sendEmplace(std::numeric_limits<bosch::vrte::saf::timers::NanoSecondType>::min(),
                                   std::numeric_limits<uint32_t>::min()));
    ifappl::CheckpointBufferElement* payload_min{nullptr};
    ASSERT_THAT(server.peek(payload_min), Eq(IpcServer::EIpcPeekResult::kOk));
    ASSERT_TRUE(payload_min != nullptr);
    ASSERT_THAT(payload_min->checkpointId, Eq(std::numeric_limits<uint32_t>::min()));
    ASSERT_THAT(payload_min->timestamp, Eq(std::numeric_limits<bosch::vrte::saf::timers::NanoSecondType>::min()));
    ASSERT_TRUE(server.pop());

    // #4
    ASSERT_TRUE(client.sendEmplace(std::numeric_limits<bosch::vrte::saf::timers::NanoSecondType>::max(),
                                   std::numeric_limits<uint32_t>::max()));
    ifappl::CheckpointBufferElement* payload_max{nullptr};
    ASSERT_THAT(server.peek(payload_max), Eq(IpcServer::EIpcPeekResult::kOk));
    ASSERT_TRUE(payload_max != nullptr);
    ASSERT_THAT(payload_max->checkpointId, Eq(std::numeric_limits<uint32_t>::max()));
    ASSERT_THAT(payload_max->timestamp, Eq(std::numeric_limits<bosch::vrte::saf::timers::NanoSecondType>::max()));
    ASSERT_TRUE(server.pop());
}

/// Templated test fixture for typed test
template <typename T>
struct IpcWithVaryingCapacity : public ::testing::Test
{
};
TYPED_TEST_SUITE_P(IpcWithVaryingCapacity);
// Maximum possible capacity value
constexpr std::uint16_t maxCapacity = 32768;
// Minimum possible capacity value
constexpr std::uint16_t minCapacity = 4;
// Capacity that lies somewhere in the middle of possible range
constexpr std::uint16_t middleCapacity = 512;
// Aggregation of types with a specific capacity
template <std::uint16_t capacity>
struct IpcTypes
{
    static constexpr std::uint16_t Capacity = capacity;
    bosch::vrte::saf::ipc::IpcServer<ifappl::CheckpointBufferElement, capacity> server{};
    bosch::vrte::saf::ipc::IpcClient<ifappl::CheckpointBufferElement, capacity> client{};
};

template <std::uint16_t capacity>
constexpr std::uint16_t IpcTypes<capacity>::Capacity;

/// @page IpcCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify overload detection when ipc channel size is exceeded**
/// The test is executed with different values of the interval of valid IPC capacity values:
///
/// _`VerifyOverflow_WithMinAndMaxCapacitySize`
///
/// ========= =====================================================
/// Test Runs  IPC Capacity
/// ========= =====================================================
///     1     | 4 (minimum capacity)
///     2     | 32768 (maximum capacity)
///     3     | 512 (sample from the middle of valid range)
/// ========= =====================================================
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///     1     | Create and initialize ipc server                    | Initialization successful
///     2     | Create and connect ipc client                       | Initialization successful
///     3     | Write payload to the ipc channel, completely
///           | filling the ipc buffer                              | Write operation successful
///     4     | Write one more payload, exceeding the buffer size   | Write operation unsuccessful
///     5     | Check overflow flag                                 | Overflow was detected
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}
TYPED_TEST_P(IpcWithVaryingCapacity, VerifyOverflow_WithMinAndMaxCapacitySize)
{
    // #1 + #2
    TypeParam ipcTypes;
    ASSERT_TRUE(ipcTypes.server.init(ipcName));
    ASSERT_TRUE(ipcTypes.client.init(ipcName));

    // #3
    const std::uint64_t timestampStart = 999;
    for (std::uint32_t i = 0; i < TypeParam::Capacity; i++)
    {
        ASSERT_TRUE(ipcTypes.client.sendEmplace(timestampStart + i, i));
        ASSERT_FALSE(ipcTypes.server.hasOverflow());
    }
    // # 4
    ASSERT_FALSE(ipcTypes.client.sendEmplace(0, TypeParam::Capacity));
    // #5
    ASSERT_TRUE(ipcTypes.server.hasOverflow());
}

/// Instantiate the types test above with different capacity values
REGISTER_TYPED_TEST_SUITE_P(IpcWithVaryingCapacity, VerifyOverflow_WithMinAndMaxCapacitySize);
using Types = testing::Types<IpcTypes<maxCapacity>, IpcTypes<minCapacity>, IpcTypes<middleCapacity>>;
INSTANTIATE_TYPED_TEST_SUITE_P(IpcWithVaryingCapacityTestSuite, IpcWithVaryingCapacity, Types);

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    return result;
}
