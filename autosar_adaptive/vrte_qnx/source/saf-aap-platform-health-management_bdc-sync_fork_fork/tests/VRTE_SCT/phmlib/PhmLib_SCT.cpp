//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// \copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

// Stub needs to be included before other ara::log mocks
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <unistd.h>

#include "LogStreamToCout.h"
#include "LoggingMock.h"
#include "ara/phm/SupervisedEntityImplWrapper.h"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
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
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace tests
{
namespace componenttests
{

// clang-format off
/// @brief Phm Library (phmlib) Component Test
///
/// @page PhmLibCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmLib_SCT
///      :id: TS_CT_PHM-LIBRARY
///      :status: accepted
///      :tests:
///         SWS_PHM_01132,
///         SWS_PHM_01123,
///         SWS_PHM_01127,
///         SWS_PHM_01211,
///         SWS_PHM_01214,
///         SWS_PHM_01215,
///         SC_ARA_PHM_LIB,
///         PUB_ARA_PHM_SUPERVISEDENTITY,
///         DD_CHECKPOINT_TIMESTAMPS,
///         CONSTR_1727,
///         SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         no_test_SWS_PHM_00202,
///         no_test_SWS_PHM_00210,
///         no_test_SWS_PHM_00216,
///         no_test_SWS_PHM_01136,
///         no_test_SWS_PHM_01137,
///         no_test_SWS_PHM_01212,
///         no_test_SWS_PHM_01213,
///         no_test_SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047
///
///      **Test Scope**
///
///          This component test is focusing on PHM library (phmlib) component.
///          Transporting and storing the reported checkpoint data into the IPC ring buffer is verified
///          as it is described in sequence diagram(s)
///
///          - :ref:`seq-report-checkpoints`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - PHM Library (phmlib)
///          - Interface Application (ifappl)
///          - Inter process communication (ipc)
///          - Package: flatcfg-lib (FlatCfg)
///
///      The following software components are mocked:
///
///          - Logging
///          - Timers (for controlability)
///
///      **Test Method Rationales**
///
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///        | Functionality                    | Test Method     | Details                                     | Test reference                                                        |
///        +==================================+=================+=============================================+=======================================================================+
///        | Connect to shared memory         | Equivalence,    | | - Error: Get list of config files         | | `SupervisedEntityInstantiationFails_TooManyConfigurations`_         |
///        | (SupervisedEntity construct)     | Fault Injection,| | - Error: Load config file                 | | `SupervisedEntityInstantiationFails_ForInvalidMajorFlatcfgVersion`_ |
///        |                                  | Interface       | |                                           | | `SupervisedEntityInstantiationFails_ForInvalidMinorFlatcfgVersion`_ |
///        |                                  |                 | | - Error: Invalid instance specifier       | | `SupervisedEntityInvalidInstanceSpecifier`_                         |
///        |                                  |                 | | - Error: Shared memory not available      | | `SupervisedEntity_ConstructionSucceeds_IfNoConnectionToPhmDaemon`_  |
///        |                                  |                 | | - Error: Out of memory                    | | `SupervisedEntityFailedConstructionTest`_                           |
///        |                                  |                 | | - Success (valid connection)              | | `SupervisedEntitySuccessfulCheckpointReportTest`_                   |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///        | Report checkpoint                | Equivalence,    | | - Report checkpoint                       | |                                                                     |
///        |                                  | Fault injection,| |   - Min value (0)                         | | `SupervisedEntitySuccessfulCheckpointReportTest`_                   |
///        |                                  | Interface,      | |   - Mid value                             | | `SupervisedEntitySuccessfulCheckpointReportTest`_                   |
///        |                                  | Boundary        | |   - Max value (UINT32_MAX)                | | `SupervisedEntitySuccessfulCheckpointReportTest`_                   |
///        |                                  |                 | | - Error: buffer full (overflow)           | | `SupervisedEntityCheckpointReportBufferOverflowTest`_               |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///
///      .. note::
///         The following requirements tagged with ``no_test_``, specify enumeration values and their usage, these values however are not used for an accepted public API,
///         therefore availability of the values is only tested on unit test level:
///
///            - SWS_PHM_00202
///            - SWS_PHM_00216
///            - SWS_PHM_01136
///            - SWS_PHM_01137
///
///         The other requirements which are tagges with ``no_test_`` are API that shall be explicitily deleted (C++ convention), or behavioral requirements,
///         for which the component only implements a part of the requirement (reporting of checkpoints).
///
///      Testing of public interfaces:
///
///        +--------------------------+-----------------------------------------------------+
///        | SupervisedEntity class   | Test reference                                      |
///        +==========================+=====================================================+
///        | Constructor              | | Used in all tests                                 |
///        |                          | | Throw of exceptions:                              |
///        |                          | | - `SupervisedEntityInvalidInstanceSpecifier`_     |
///        |                          | | - `SupervisedEntityFailedConstructionTest`_       |
///        +--------------------------+-----------------------------------------------------+
///        | Move constructor         | | `SupervisedEntityMoveConstructionTest`_           |
///        +--------------------------+-----------------------------------------------------+
///        | Move assignment          | | `SupervisedEntityMoveAssignmentTest`_             |
///        +--------------------------+-----------------------------------------------------+
///        | ReportCheckpoint()       | | `SupervisedEntitySuccessfulCheckpointReportTest`_ |
///        +--------------------------+-----------------------------------------------------+
///        | Destructor               | | Used in all tests                                 |
///        |                          | | :need:`SWS_PHM_01211`                             |
///        +--------------------------+-----------------------------------------------------+
///
///      Interface based testing:
///
///        +--------------------------------------+-------------------------------------------------+
///        | Interface                            | Test details                                    |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Interface Application     | Indirectly used in all test cases               |
///        |                                      | (Data structure definition)                     |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Inter Process Comm.       | Used in all test cases which report checkpoints |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Logging                   | Mocked for output check                         |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Timers                    | Mocked for input control                        |
///        +--------------------------------------+-------------------------------------------------+
///        | Package: flatcfg-lib                 | Unsed in all test cases (config file loading)   |
///        +--------------------------------------+-------------------------------------------------+
///
///      **Test Configurations**
///
///      .. doxygenpage:: PhmLibCompTestConfig
///         :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: PhmLibCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class EnvVarControlledTest : public ::testing::Test
{
public:
    /// @brief Constructor saves the original env variable content so it can be restored after the test
    EnvVarControlledTest() : originalRootPath(std::getenv(kEcuCfgEnv))
    {
    }

    /// @brief Restores the environemnt variable to original content after the test run
    void TearDown() override
    {
        if (!originalRootPath.empty())
        {
            static const int DoOverride = 1;
            setenv(kEcuCfgEnv, originalRootPath.c_str(), DoOverride);
        }
    }

    /// @brief Set env variable to a specific subfolder
    /// This assumes that the test is started with `kEcuCfgEnv` pointing to the base folder
    /// E.g. base folder = /opt/../etc/phmlib/
    /// with different subfolders /opt/../etc/phmlib/swcl_valid_version, /opt/../etc/phmlib/swcl_invalid_major_version,
    /// etc.
    /// @param [in] subfolder Name of the subfolder
    void setEcuCfgRootFolder(const std::string& subfolder)
    {
        const auto path = std::getenv(kEcuCfgEnv);
        if (path != NULL)
        {
            std::string newPath = std::string(path) + "/" + subfolder;
            static const int DoOverride = 1;
            setenv(kEcuCfgEnv, newPath.c_str(), DoOverride);
        }
    }

    static constexpr char const* const kEcuCfgEnv = "ECUCFG_ENV_VAR_ROOTFOLDER";
    const std::string originalRootPath;
};

class PhmLib_SCT : public EnvVarControlledTest
{
public:
    // start_config
    PhmLib_SCT() :
        EnvVarControlledTest(),
        instanceSpecifierPath("phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct"),
        instanceSpecifierObj(ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()),
        mockInvalidInstanceSpecifier("phm_sct_test_app/RootSwComponentPrototype_0/Prototype1000")
    {
    }

    void SetUp() override
    {
        EnvVarControlledTest::SetUp();
        setEcuCfgRootFolder("swcl_valid_version");
        ipcServerDaemon_p = std::make_unique<ifappl::CheckpointIpcServer>();
        // Hash of the instance specifier 'phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct'
        // is 'ac68fbecf944786'
        ASSERT_TRUE(ipcServerDaemon_p->init("phm_phm_sct_test_app_proc_ac68fbecf944786"));
    }
    // end_config

    /// @page PhmLibCompTestConfig
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///
    /// _`DefaultPhmLibConfiguration`
    ///
    /// .. literalinclude:: ../phmlib/PhmLib_SCT.cpp
    ///    :language: cpp
    ///    :start-after: start_config
    ///    :end-before: end_config
    ///
    /// @endverbatim
    /// @}

    void TearDown() override
    {
        EnvVarControlledTest::TearDown();
    }

    void createIpcServer(ara::core::String instanceSpecifierHash)
    {
        ipcServerDaemon_p.reset();
        ipcServerDaemon_p = std::make_unique<ifappl::CheckpointIpcServer>();
        ara::core::String interfaceName{"phm_phm_sct_test_app_" + instanceSpecifierHash};
        ASSERT_TRUE(ipcServerDaemon_p->init(interfaceName));
    }

    ifappl::CheckpointBufferElement readNextCheckpointBufferElement() const
    {
        ifappl::CheckpointBufferElement* elem{nullptr};
        EXPECT_THAT(ipcServerDaemon_p->peek(elem), Eq(ifappl::CheckpointIpcServer::EIpcPeekResult::kOk));

        if (elem == nullptr)
        {
            throw std::runtime_error("No checkpoint can be read from IPC buffer");
        }

        ifappl::CheckpointBufferElement result;
        result.checkpointId = elem->checkpointId;
        result.timestamp = elem->timestamp;

        EXPECT_TRUE(ipcServerDaemon_p->pop());
        return result;
    }

    std::unique_ptr<ifappl::CheckpointIpcServer> ipcServerDaemon_p;
    ara::core::StringView instanceSpecifierPath;
    ara::core::InstanceSpecifier instanceSpecifierObj;
    ara::core::String mockInvalidInstanceSpecifier;
};
enum class TestCheckpoints : uint32_t
{
    Checkpoint_MIN = 0U,
    Checkpoint_100 = 100U,
    Checkpoint_599 = 599U,
    Checkpoint_MAX = UINT32_MAX
};

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntitySuccessfulCheckpointReportTest`
///
/// | :need:`SWS_PHM_01132`
/// | :need:`SWS_PHM_01123`
/// | :need:`SWS_PHM_01127`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | Create shared memory for default instance specifier.
///           | Construct SupervisedEntity with default instance specifier.
///           | `DefaultPhmLibConfiguration`_
///     1     | Successful report of 1 checkpoints, report:                   | The checkpoint ID was received and
///           |   1. report checkpoint: id 0, timestamp 0                     | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
///           |                                                               |
///     2     | Successful report of 3 new checkpoints                        | 3 additional checkpoints with
///           |   1. report checkpoint: id 100, timestamp 0xDEADBEEF          | respective IDs and mocked
///           |   2. report checkpoint: id 599, timestamp 0xCACACACA          | timestamps are received and stored
///           |   3. report checkpoint: id UINT32_MAX, timestamp UINT64_MAX   | in the shared memory ring buffer.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(PhmLib_SCT, SupervisedEntitySuccessfulCheckpointReportTest)
{
    // Setup
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // Step 1
    timers::mockReturnValueGetMonotonicSystemClock = 0;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_MIN);
    auto receivedData = readNextCheckpointBufferElement();

    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_MIN));
    EXPECT_EQ(receivedData.timestamp, 0);

    // Step 2
    timers::mockReturnValueGetMonotonicSystemClock = 0xDEADBEEFU;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_100);
    timers::mockReturnValueGetMonotonicSystemClock = 0xCACACACAU;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_599);
    timers::mockReturnValueGetMonotonicSystemClock = UINT64_MAX;
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_MAX);

    receivedData = readNextCheckpointBufferElement();
    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_100));
    EXPECT_EQ(receivedData.timestamp, 0xDEADBEEFU);

    receivedData = readNextCheckpointBufferElement();
    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_599));
    EXPECT_EQ(receivedData.timestamp, 0xCACACACAU);

    receivedData = readNextCheckpointBufferElement();
    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_MAX));
    EXPECT_EQ(receivedData.timestamp, UINT64_MAX);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityMoveConstructionTest`
///
/// :need:`SWS_PHM_01214`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | Create shared memory for default instance specifier.
///           | Construct SupervisedEntity with default instance specifier.
///           | `DefaultPhmLibConfiguration`_
///     1     | Move construct SupervisedEntity
///     2     | Successful report of 1 checkpoints with move constructed
///           | SupervisedEntity instance:                                    | The checkpoint ID was received and
///           |   1. report checkpoint id 0                                   | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityMoveConstructionTest)
{
    // Setup
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // Step 1
    SupervisedEntity<TestCheckpoints> supervisedEntityInstanceMoved(std::move(supervisedEntityInstance));

    // Step 2
    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    supervisedEntityInstanceMoved.ReportCheckpoint(TestCheckpoints::Checkpoint_MIN);

    auto receivedData = readNextCheckpointBufferElement();
    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_MIN));
    EXPECT_EQ(receivedData.timestamp, 0x12345678U);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityMoveAssignmentTest`
///
/// :need:`SWS_PHM_01215`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | Create shared memory for default instance specifier.
///           | Construct SupervisedEntity with default instance specifier.
///           | `DefaultPhmLibConfiguration`_
///     1     | Move assign SupervisedEntity
///     2     | Successful report of 1 checkpoints with move assigned
///           | SupervisedEntity instance:                                    | The checkpoint ID was received and
///           |   1. report checkpoint id 0                                   | stored in the shared memory ring
///           |                                                               | buffer with the mocked timestamp.
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityMoveAssignmentTest)
{
    // Setup
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // 1
    SupervisedEntity<TestCheckpoints> supervisedEntityInstanceMoveAssigned = std::move(supervisedEntityInstance);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    supervisedEntityInstanceMoveAssigned.ReportCheckpoint(TestCheckpoints::Checkpoint_MIN);

    auto receivedData = readNextCheckpointBufferElement();
    EXPECT_EQ(receivedData.checkpointId, static_cast<uint32_t>(TestCheckpoints::Checkpoint_MIN));
    EXPECT_EQ(receivedData.timestamp, 0x12345678U);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityCheckpointReportBufferOverflowTest`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///   Setup   | Create shared memory for default instance specifier.
///           | Construct SupervisedEntity with default instance specifier.
///           | `DefaultPhmLibConfiguration`_
///     1     | Report checkpoints to completely fill the shared memory:      | No overflow of shared memory
///           |   1. report checkpoint id 0                                   | occurs
///           |                                                               |
///           |                                                               |
///     2     | Report an additional checkpoint                               | Shared memory overflow occurs
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityCheckpointReportBufferOverflowTest)
{
    // Setup
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    for (int i = 0; i < ifappl::k_maxCheckpointBufferElements; i++)
    {
        supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_MIN);
    }
    ASSERT_FALSE(ipcServerDaemon_p->hasOverflow());

    // 2
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_MIN);
    ASSERT_TRUE(ipcServerDaemon_p->hasOverflow());
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityFailedConstructionTest`
///
/// ========= =============================================================== ===================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ===================================
///   1       | Create shared memory for default instance specifier.
///           | Try to construct SupervisedEntity with default instance
///           | specifier.
///           | `DefaultPhmLibConfiguration`_
///           | - Fault injection: casue std::bad_alloc exception             | Construction fails with
///           |                                                               | std::bad_alloc exception
/// ========= =============================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityFailedConstructionTest)
{
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImplWrapper);

    ASSERT_THROW(SupervisedEntity<TestCheckpoints>{instanceSpecifierObj}, std::bad_alloc);

    s_mockNewfailNewOperation = false;
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityInvalidInstanceSpecifier`
///
/// ========= =============================================================== =====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== =====================================
///   Setup   | Create shared memory for default instance specifier.
///           | `DefaultPhmLibConfiguration`_
///     1     | Construct SupervisedEntity with:                              | Construct throws std::runtime_error
///           | - Invalid Instance specifier                                  |
/// ========= =============================================================== =====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntityInvalidInstanceSpecifier)
{
    ara::core::String mockInstanceSpecifierHash{"3482601350"};
    // 1
    instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/InvalidPrototype_sct";
    instanceSpecifierObj = ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();
    EXPECT_THROW(SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstance(instanceSpecifierObj),
                 std::runtime_error);
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntity_ConstructionSucceeds_IfNoConnectionToPhmDaemon`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///     1     Construct an object of ara::phm::SupervisedEntity class         Construction succeeds, error logged
///           with valid instanceSpecifier.                                   since no connection to daemon is
///           (Do not create the associated shared memory)                    possible
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT, SupervisedEntity_ConstructionSucceeds_IfNoConnectionToPhmDaemon)
{
    ipcServerDaemon_p.reset();

    test::LogCheck logCheck;
    logCheck.capture();
    SupervisedEntity<TestCheckpoints> supervised_entity{instanceSpecifierObj};
    logCheck.expectLogs(__LINE__, {{"ERROR", "Connection to PHM daemon failed"}}, true);
}

class PhmLib_SCT_ConfigError : public EnvVarControlledTest
{
public:
    void SetUp() override
    {
        EnvVarControlledTest::SetUp();
    }
    void TearDown() override
    {
        EnvVarControlledTest::TearDown();
    }
};

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityInstantiationFails_ForInvalidMajorFlatcfgVersion`
///
/// :need:`SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///     1     | Prepare environment to load flatcfg file with invalid         |
///           | major version                                                 |
///     2     | Instantiate SupervisedEntity with correct instance specifier  | Instantiation fails with
///           |                                                               | std::runtime_error
///           |                                                               | and exception message mentions
///           |                                                               | the invalid major version
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT_ConfigError, SupervisedEntityInstantiationFails_ForInvalidMajorFlatcfgVersion)
{
    setEcuCfgRootFolder("swcl_invalid_major_version");
    const ara::core::String instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct";
    const ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    try
    {
        SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstance(instanceSpecifierObj);
        FAIL() << "Expected std::runtime_error exception";
    }
    catch (const std::runtime_error& e)
    {
        ASSERT_THAT(e.what(), ::testing::HasSubstr("Unexpected major version"));
    }
    catch (...)
    {
        FAIL() << "Expected std::runtime_error exception";
    }
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityInstantiationFails_ForInvalidMinorFlatcfgVersion`
///
/// :need:`SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///     1     | Prepare environment to load flatcfg file with invalid         |
///           | minor version                                                 |
///     2     | Instantiate SupervisedEntity with correct instance specifier  | Instantiation fails with
///           |                                                               | std::runtime_error
///           |                                                               | and exception message mentions
///           |                                                               | the invalid minor version
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT_ConfigError, SupervisedEntityInstantiationFails_ForInvalidMinorFlatcfgVersion)
{
    setEcuCfgRootFolder("swcl_invalid_minor_version");
    const ara::core::String instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct";
    const ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    try
    {
        SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstance(instanceSpecifierObj);
        FAIL() << "Expected std::runtime_error exception";
    }
    catch (const std::runtime_error& e)
    {
        ASSERT_THAT(e.what(), ::testing::HasSubstr("Unexpected minor version"));
    }
    catch (...)
    {
        FAIL() << "Expected std::runtime_error exception";
    }
}

/// @page PhmLibCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`SupervisedEntityInstantiationFails_TooManyConfigurations`
///
/// ========= =============================================================== ====================================
/// Test Step Description                                                     Expected Result
/// ========= =============================================================== ====================================
///     1     | Prepare environment to find multiple configurations           |
///     2     | Instantiate SupervisedEntity with correct instance specifier  | Instantiation fails with
///           |                                                               | std::runtime_error
///           |                                                               | and exception message mentions
///           |                                                               | the invalid minor version
/// ========= =============================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmLib_SCT_ConfigError, SupervisedEntityInstantiationFails_TooManyConfigurations)
{
    setEcuCfgRootFolder("too_may_configs");
    const ara::core::String instanceSpecifierPath = "phm_sct_test_app/RootSwComponentPrototype_0/Prototype_sct";
    const ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    try
    {
        SupervisedEntity<TestCheckpoints> faultysupervisedEntityInstance(instanceSpecifierObj);
        FAIL() << "Expected std::runtime_error exception";
    }
    catch (const std::runtime_error& e)
    {
        ASSERT_THAT(e.what(), ::testing::HasSubstr("more software cluster configurations than expected"));
    }
    catch (...)
    {
        FAIL() << "Expected std::runtime_error exception";
    }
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
