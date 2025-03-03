//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <unistd.h>

#include "ara/phm/SupervisedEntityImplWrapper.h"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// Mocks
#include "MockOsClock.hpp"
#include "MockProcessState.hpp"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte;
using namespace bosch::vrte::saf;
using namespace ara::phm;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace tests
{
namespace componenttests
{

/// @brief Phm Library (phmlib) Component Test
///
/// @page PhmLibCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmLib_SCT
///      :id: TS_COMPONENT_PHM-LIBRARY
///      :status: accepted
///      :tests:
///         SWS_PHM_01132,
///         SWS_PHM_01123,
///         SWS_PHM_01127,
///         SWS_PHM_01214,
///         SWS_PHM_01215,
///         SC_BOSCH_VRTE_SAF_IFAPPL,
///         SC_BOSCH_VRTE_SAF_IPC,
///         SC_ARA_PHM_LIB,
///         DD_CHECKPOINT_TIMESTAMPS,
///         CONSTR_1727
///
///      **Test Scope**
///
///          This component test is focusing on PHM library (phmlib) component.
///          Transporting and storing the reported checkpoint data into the IPC ring buffer is verified
///          as it is described in sequence diagram(s)
///
///          - :ref:`seq-report-checkpoints`.
///
///      **Test Step**
///          1. To execute the test, run the following command:
///             "./PhmLib_SCT"
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - PHM Library (phmlib)
///          - Interface Application (ifappl)
///          - Inter process communication (ipc)
///
///          For the other software components - Factory, timers, corresponding mocks are used to simulate
///          the configuration loading for the supervised entity, system monotonic timestamps. The Execution client
///          interface is also mocked for this component test to simulate retrieving of process name from Execution
///          Management. The configuration contains more than one supervised entity instance specifier and the lib is
///          verified to choose the right instance specifier from the configuration.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmLibCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class PhmLib_SCT : public ::testing::Test
{
public:
    PhmLib_SCT() :
        instanceSpecifierPath("phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct"),
        instanceSpecifierObj(ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()),
        dataExchangeHeader_p(nullptr),
        mockInvalidInstanceSpecifier("phm_sct_test_app/RootSwComponentPrototype_0/Prototype1000")
    {
    }

    void SetUp()
    {
        uint32_t sharedDataSize{ifappl::SupervisedEntityIf::calculateSizeOfDataExchange(k_numOfRingBufferElements)};
        ara::core::String sharedMemoryName{"/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"};
        sharedMemoryDaemon_p =
            std::unique_ptr<ipc::SharedMemory>(new ipc::SharedMemory(sharedMemoryName.c_str(), sharedDataSize));
        sharedMemoryDaemon_p->create();

        dataExchangeHeader_p = static_cast<ifappl::SupervisedEntityHeader*>(sharedMemoryDaemon_p->getPointer());
    }

    void TearDown()
    {
        sharedMemoryDaemon_p->destroy();
    }

    ~PhmLib_SCT()
    {
    }

    void createSharedMemory(uint32_t mockSupervisedEntityId, ara::core::String mockPrototypeName)
    {
        sharedMemoryDaemon_p->destroy();
        sharedMemoryDaemon_p = nullptr;
        uint32_t sharedDataSize{ifappl::SupervisedEntityIf::calculateSizeOfDataExchange(k_numOfRingBufferElements)};
        ara::core::String sharedMemoryName{"/phm_phm_sct_test_app_" + ara::core::to_string(mockSupervisedEntityId) +
                                           "_" + mockPrototypeName};
        sharedMemoryDaemon_p =
            std::unique_ptr<ipc::SharedMemory>(new ipc::SharedMemory(sharedMemoryName.c_str(), sharedDataSize));
        sharedMemoryDaemon_p->create();

        dataExchangeHeader_p = static_cast<ifappl::SupervisedEntityHeader*>(sharedMemoryDaemon_p->getPointer());
    }

    ifappl::CheckpointBufferElement* getCheckpointBufferElement(const uint16_t f_bufferIndex) const
    {
        ifappl::CheckpointBufferElement* checkpointRingBufferElement_p{nullptr};

        if (dataExchangeHeader_p != nullptr)
        {
            checkpointRingBufferElement_p =
                reinterpret_cast<ifappl::CheckpointBufferElement*>(dataExchangeHeader_p + 1);
            checkpointRingBufferElement_p += f_bufferIndex;
        }

        return checkpointRingBufferElement_p;
    }

    void mockDataExchangeVersionCompatibility(void)
    {
        if (dataExchangeHeader_p != nullptr)
        {
            dataExchangeHeader_p->dataExchangeVersionInfo.majorVersion = ifappl::k_supEntityDataExchangeMajorVersion;
            dataExchangeHeader_p->dataExchangeVersionInfo.minorVersion = ifappl::k_supEntityDataExchangeMinorVersion;
            dataExchangeHeader_p->dataExchangeVersionInfo.bugfixVersion = ifappl::k_supEntityDataExchangeBugfixVersion;
        }
    }

    void mockDataExchangeVersionIncompatibility(void)
    {
        if (dataExchangeHeader_p != nullptr)
        {
            dataExchangeHeader_p->dataExchangeVersionInfo.majorVersion = 999U;
            dataExchangeHeader_p->dataExchangeVersionInfo.minorVersion = 999U;
            dataExchangeHeader_p->dataExchangeVersionInfo.bugfixVersion = 999U;
        }
    }

    void mockRingBufferOverflowCondition(void)
    {
        if (dataExchangeHeader_p != nullptr)
        {
            dataExchangeHeader_p->checkpointRingBufferInfo.overflow = true;
        }
    }

    // PhmLib uses hard coded size k_maxCheckpointBufferElements, we must create shmem
    // that is at least as big as PhmLib is expecting
    const uint16_t k_numOfRingBufferElements{bosch::vrte::saf::ifappl::k_maxCheckpointBufferElements};
    std::unique_ptr<ipc::SharedMemory> sharedMemoryDaemon_p;
    ara::core::StringView instanceSpecifierPath;
    ara::core::InstanceSpecifier instanceSpecifierObj;
    ifappl::SupervisedEntityHeader* dataExchangeHeader_p;
    ara::core::String mockInvalidInstanceSpecifier;
};

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Successful Report of Checkpoints**
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | 1 Shared memory (for lib):
///           |   "/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Successful report of 1 checkpoints, report:                   | The checkpoint ID was received and
///           |   1. report checkpoint id 99                                  | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
///           |                                                               |
///     2     | Successful report of 3 new checkpoints                        | 3 additional checkpoints with
///           |   1. report checkpoint id 100                                 | respective IDs and mocked
///           |   2. report checkpoint id 599                                 | timestamps are received and stored
///           |   3. report checkpoint id UINT32_MAX                          | in the shared memory ring buffer.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(PhmLib_SCT, SupervisedEntitySuccessfulCheckpointReportTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // Report a checkpoint
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
    auto receivedData_p = getCheckpointBufferElement(0U);

    // Verify that the reported checkpoint ID with the corresponding timestamp is saved in the shared memory buffer
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_0));
    EXPECT_EQ(receivedData_p->timestamp, 0x12345678U);

    // Report several checkpoints at a time
    timers::mockReturnValueGetMonotonicSystemClock = 0xDEADBEEFU;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_1);

    timers::mockReturnValueGetMonotonicSystemClock = 0xCACACACAU;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_2);

    timers::mockReturnValueGetMonotonicSystemClock = 0xABABABABU;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_3);

    // Verify the reported checkpoint IDs and their corresponding timestamps
    receivedData_p = getCheckpointBufferElement(1U);
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_1));
    EXPECT_EQ(receivedData_p->timestamp, 0xDEADBEEFU);

    receivedData_p = getCheckpointBufferElement(2U);
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_2));
    EXPECT_EQ(receivedData_p->timestamp, 0xCACACACAU);

    receivedData_p = getCheckpointBufferElement(3U);
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_3));
    EXPECT_EQ(receivedData_p->timestamp, 0xABABABABU);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity move construction**
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | 1 Shared memory (for lib):
///           |   path: "/phm_phm_sct_test_app_99548_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 1 additional Supervised entity instance created from moving
///           |   the above object
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Successful report of 1 checkpoints
///           |  from the moved SE instance, report:                          | The checkpoint ID was received and
///           |   1. report checkpoint id 99                                  | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityMoveConstructionTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    SupervisedEntity<TestCheckpoints> supervisedEntityInstanceMoved(std::move(supervisedEntityInstance));

    // Report a checkpoint
    supervisedEntityInstanceMoved.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
    auto receivedData_p = getCheckpointBufferElement(0U);

    // Verify that the reported checkpoint ID with the corresponding timestamp is saved in the shared memory buffer
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_0));
    EXPECT_EQ(receivedData_p->timestamp, 0x12345678U);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity move assignment**
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | 1 Shared memory (for lib):
///           |   path: "/phm_phm_sct_test_app_99548_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 1 additional Supervised entity instance created from moving
///           |   the above object
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Successful report of 1 checkpoints
///           |  from the moved SE instance, report:                          | The checkpoint ID was received and
///           |   1. report checkpoint id 99                                  | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityMoveAssignmentTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    SupervisedEntity<TestCheckpoints> supervisedEntityInstanceMoveAssigned = std::move(supervisedEntityInstance);

    // Report a checkpoint
    supervisedEntityInstanceMoveAssigned.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    auto receivedData_p = getCheckpointBufferElement(0U);

    // Verify that the reported checkpoint ID with the corresponding timestamp is saved in the shared memory buffer
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_0));
    EXPECT_EQ(receivedData_p->timestamp, 0x12345678U);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity failure in reporting of checkpoints due to ring buffer overflow**
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | 1 Shared memory (for lib):
///           |   "/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Successful report of 1 checkpoints, report:                   | The checkpoint ID was received and
///           |   1. report checkpoint id 99                                  | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
///           |                                                               |
///     2     | Set(mock) the ring buffer overflow condition                  |
///     3     | Report an additional checkpoint with ID 599                   | The reporting of the checkpoint
///           |                                                               | fails and the API for AR-20-11 returns
///           |                                                               | an error code
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityCheckpointReportBufferOverflowTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // Report a checkpoint
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
    auto receivedData_p = getCheckpointBufferElement(0U);

    // Verify that the reported checkpoint ID with the corresponding timestamp is saved in the shared memory buffer
    EXPECT_EQ(receivedData_p->checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_0));
    EXPECT_EQ(receivedData_p->timestamp, 0x12345678U);

    // Now, simulate the scenario when the shared memory ring buffer has overflowed, therefore any further
    // reporting of checkpoints should fail
    mockRingBufferOverflowCondition();
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_2);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failure in reporting of checkpoints due to incompatible version of the ring buffer data structure
/// used in the library**
///
/// ========= =============================================================== ==================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ==================================
///   Setup   | 1 Shared memory (for lib):
///           |   "/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Set(mock) the incompatibility of the data structure version   |
///     2     | Report a checkpoint                                           | The reporting of checkpoint
///           |                                                               | failed and the API for AR-20-11 returns
///           |                                                               | an error code.
/// ========= =============================================================== ==================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityDataVersionIncompatibilityTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    mockDataExchangeVersionIncompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // Report a checkpoint
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity failure in reporting of checkpoints due to unsuccessful construction**
///
/// ========= =============================================================== ===================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ===================================
///   Setup   | 1 Shared memory (for lib):
///           |   "/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///           |                                                               |
///     1     | Mock the scenario to trigger std::bad_alloc exception from    |
///           | the construction of SupervisedEntityImplWrapper class         |
///     2     | Report a checkpoint                                           | The reporting of the checkpoint
///           |                                                               | fails and the API for AR-20-11 returns
///           |                                                               | an error code
///     3     | Call the other public interfaces from SupervisedEntity class  | The interfaces return error codes
/// ========= =============================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityFailedConstructionTest)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    // *********** Construction of SupervisedEntity is NOT successful due to std::bad_alloc exception ***********
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImplWrapper);
    s_mockNewfailNewNothrowOperation = true;
    /// @todo Expect a error log message
    //      In the current state we don't have a logging class that works withouth the new operator.
    SupervisedEntity<TestCheckpoints> faultySupervisedEntityInstance(instanceSpecifierObj);

    s_mockNewfailNewNothrowOperation = false;

    faultySupervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity failure in reporting of checkpoints due to invalid combination of InstanceSpecifier
/// and RPortPrototype**
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | 1 Shared memory (for lib):
///           |   "/phm_phm_sct_test_app_proc_3482601350_Prototype_sct"
///           |   size: Ringbuffer with size 5
///           | Mock configuration reading using classes of Factory software
///           | component
///           | Mock monotonic timestamps from Timers software component
///           | Mock reading of process name from Execution client interface
///           | 1 Supervised Entity Interace (for lib):
///           |   using above Shared memory
///           | 4 Checkpoints:
///           |   Name: "Checkpoint_0", Id: 99
///           |   Name: "Checkpoint_1", Id: 100
///           |   Name: "Checkpoint_2", Id: 599
///           |   Name: "Checkpoint_3", Id: UINT32_MAX
///     1     | Construct an object of ara::phm::SupervisedEntity class       | SupervisedEntity class is
///           |   InstanceSpecifier: Invalid PortPrototype                    | constructed with the invalid
///           |   InstanceSpecifier: Invalid SupervisedEntity Interface       | InstanceSpecifier.
///           |   InstanceSpecifier: Invalid SupervisedEntity Interface and   |
///           |                      PortPrototype                            |
///     2     | Report a checkpoint for each SupervisedEntity Instance        | The reporting of checkpoint
///           |                                                               | failed and the API for AR-20-11 returns
///           |                                                               | an error code.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityInvalidPortPrototypeAndInstanceSpecifier)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 99U,
        Checkpoint_1 = 100U,
        Checkpoint_2 = 599U,
        Checkpoint_3 = UINT32_MAX
    };

    uint32_t mockSupervisedEntityId = 3482601350U;
    // Load Invalid PortPrototype
    ara::core::String mockPrototypeName = "InvalidPrototype_sct";
    instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/InvalidPrototype_sct";
    instanceSpecifierObj = ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    createSharedMemory(mockSupervisedEntityId, mockPrototypeName);
    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;

    SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstance(instanceSpecifierObj);

    // Report a checkpoint
    faultysupervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // Load Invalid SupervisedEntityId
    mockSupervisedEntityId = 99999U;
    mockPrototypeName = "Prototype_sct";
    instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct";
    instanceSpecifierObj = ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    createSharedMemory(mockSupervisedEntityId, mockPrototypeName);
    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0xDEADBEEFU;

    SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstanceTwo(instanceSpecifierObj);

    // Report a checkpoint
    faultysupervisedEntityInstanceTwo.ReportCheckpoint(TestCheckpoints::Checkpoint_1);

    // Load Invalid SupervisedEntityId and PortPrototype
    mockSupervisedEntityId = 99999U;
    mockPrototypeName = "InvalidPrototype_sct";
    instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/InvalidPrototype_sct";
    instanceSpecifierObj = ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    createSharedMemory(mockSupervisedEntityId, mockPrototypeName);
    mockDataExchangeVersionCompatibility();

    timers::mockReturnValueGetMonotonicSystemClock = 0xCACACACAU;

    SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstanceThree(instanceSpecifierObj);

    // Report a checkpoint
    faultysupervisedEntityInstanceThree.ReportCheckpoint(TestCheckpoints::Checkpoint_1);
}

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
