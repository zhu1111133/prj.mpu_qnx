//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/core_error_domain.h>

#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockProcessStateClient.hpp"
#include "MockTimeConversion.hpp"
#include "ara/core/error_domain.h"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "exm/psc/PosixProcess.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "exm/psc/common.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::Sequence;

namespace tests
{

namespace unittests
{

// clang-format off
/// @brief Unit Test of class ProcessStateReader
///
/// @page ProcessStateReaderUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProcessStateReader_UT
///     :id: TS_UT_IFEXM-READER-PROCESS-STATE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_IFEXM
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj        
///
///     **Test Scope**
///
///         Verify the functional behavior of ProcessStateReader on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class ProcessStateReader.
///
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | Method                        | Test Method     | Details                                    | Test case reference                                                     |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | Constructor                   | Equivalence,    | | Constructor is called with no arguments. |                                                                         |
///        |                               | Fault Injection | | Constructor only initializes members.    |                                                                         |
///        |                               |                 | | - success                                | | All test cases                                                        |
///        |                               |                 | | - failure (pass through of exception)    | | Absence of catch block is not tested. Only noexcept(false) specifier  |
///        |                               |                 | |                                          | | is checked `VerifyExceptionSpecifier`_                                |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | init()                        | Equivalence,    | | - success                                | `VerifyInitialization`_                                                 |
///        |                               | Fault Injection | | - failure (EXM lib ProcessStateClient)   |                                                                         |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | registerProcessState()        | Equivalence,    | | - success                                | |                                                                       |
///        |                               | Boundary,       | |   - ID Boundary testing (0-INT16_MAX)    | | `VerifyRegisterDeregister_BoundaryValues`_                            |
///        |                               | Fault Injection | | - failure (duplicate IDs)                | | `VerifyRegisterDeregister_DuplicateId`_                               |
///        |                               |                 | | - failure (pass through of exception)    | | Absence of catch block is not tested. Only noexcept(false) specifier  |
///        |                               |                 | |                                          | | is checked `VerifyExceptionSpecifier`_                                |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | deregisterProcessState()      | Equivalence,    | | - ID in map (remove possible)            | |                                                                       |
///        |                               | Boundary        | |   - ID Boundary testing (0-INT16_MAX)    | | `VerifyRegisterDeregister_BoundaryValues`_                            |
///        |                               |                 | | - ID NOT in map (nothing to remove)      | | `VerifyRegisterDeregister_DoubleDeregister`_                          |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | registerExmProcessState()     | Equivalence,    | | - success (1 or multiple)                | | `VerifyRegisterAndDistributeEXM`_                                     |
///        |                               | Fault Injection | | - failure (pass through of exception)    | | Absence of catch block is not tested. Only noexcept(false) specifier  |
///        |                               |                 | |                                          | | is checked `VerifyExceptionSpecifier`_                                |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | distributeChanges()           | Equivalence,    | | - Pending process data to be pushed      | |                                                                       |
///        |                               | Boundary,       | |   - No                                   | | `VerifyDistributeChanges_OneUpdate`_                                  |
///        |                               | Fault Injection | |   - Yes (push data from last cycle)      | | `VerifyDistributeChanges_OneUpdateDeferred`_                          |
///        |                               |                 | | - Errors from EXM interface              | |                                                                       |
///        |                               |                 | |   - Yes (General error)                  | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - Yes (Communication error)            | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - Yes (Posix process overflow)         | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - Yes (OS integration error)           | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - Yes (STM communication error)        | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - Yes (EXM config. loading error)      | | `handlesErrors_WhenReadingProcessStates`_                             |
///        |                               |                 | |   - No : Valid EXM information           | |                                                                       |
///        |                               |                 | |     - 0 (No process updates)             | | `VerifyDistributeChanges_NoRelevantUpdates`_                          |
///        |                               |                 | |     - 0 (No relevant process updates)    | | `VerifyDistributeChanges_NoRelevantUpdates`_                          |
///        |                               |                 | |     - 1 (relevant process update)        | |                                                                       |
///        |                               |                 | |       - before/on sync timestamp         | | `VerifyDistributeChanges_OneUpdate`_                                  |
///        |                               |                 | |         - timestamp max boundary         | | `VerifyDistributeChanges_OneUpdate`_                                  |
///        |                               |                 | |       - beyond sync timestamp            | | `VerifyDistributeChanges_OneUpdateDeferred`_                          |
///        |                               |                 | |     - multiple (relevant process updates)| |                                                                       | 
///        |                               |                 | |       - none beyond sync timestamp       | | `VerifyDistributeChanges_MultipleUpdates`_                            |
///        |                               |                 | |       - >0 beyond sync timestamp         | | `VerifyDistributeChanges_MultipleUpdatesDeferred`_                    |
///        |                               |                 | |         (stop reading)                   | |                                                                       |
///        |                               |                 | |         - timestamp min boundary         | | `VerifyDistributeChanges_MultipleUpdatesDeferred`_                    |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | distributeExmActivation()     | Equivalence,    | | - 0 EXM processes                        | `VerifyRegisterAndDistributeEXM`_                                       |
///        |                               | Boundary        | | - 1 EXM process                          |                                                                         |
///        |                               |                 | |   - timestamp boundaries                 |                                                                         |
///        |                               |                 | | - multiple EXM processes                 |                                                                         |
///        |                               |                 | |   - timestamp boundaries                 |                                                                         |
///        +-------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///
///        .. note::
///           - Interface specification: Only included headers are relevant (no additional IO or protocol specification)
///           - Provided interfaces: Refer to table above
///           - Required interfaces: All are mocked and tested with Google Mock (EXPECT_CALL)
///
///        .. note::
///           As there are no dedicated requirements for this class, requirements based testing method is not applicable.
///
///     **Test cases**
///
///     .. doxygenpage:: ProcessStateReaderUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class ProcessStateReader_UT : public ::testing::Test
{
public:
    ProcessStateReader_UT()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(exm::psc::s_mockProcessStateClient_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockTimeConversion_p));
    }
    ~ProcessStateReader_UT()
    {
    }

    void expectChangedPosixProcessCalls(ara::core::Vector<exm::psc::PosixProcess> f_posixProcesses,
                                        uint16_t f_numberProcesses)
    {
        // 1. f_numberProcesses == size of all PosixProcess:
        // Expect full reading of all changed processes (till ara::core::nullopt)
        // 2. f_numberProcesses < size of all PosixProcess:
        // Read only specified changed process from given PosixProcess vector. This case is applicable for
        // partial reading of changed processes due to daemon cycle synchronization.
        if (f_numberProcesses > 0)
        {
            ara::core::Vector<ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>> resultsChangedProcess;
            uint16_t counter{0};

            for (auto& posixProcess : f_posixProcesses)
            {
                resultsChangedProcess.emplace_back(posixProcess);
                counter++;
                if (counter == f_numberProcesses)
                {
                    // partial reading
                    break;
                }
            }
            // full reading
            if (f_numberProcesses == f_posixProcesses.size())
            {
                resultsChangedProcess.emplace_back(ara::core::nullopt);
            }

            Sequence seq;
            for (auto& resultChangedProcess : resultsChangedProcess)
            {
                EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, GetNextChangedPosixProcess())
                    .Times(1)
                    .InSequence(seq)
                    .WillOnce(Return(resultChangedProcess));
            }
        }
        else
        {
            EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, GetNextChangedPosixProcess())
                .Times(1)
                .WillOnce(Return(ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(ara::core::nullopt)));
        }
    }

    constexpr ifexm::ProcessState::EProcState translateProcessState(const exm::apl::State f_processStateExm)
    {
        return static_cast<ifexm::ProcessState::EProcState>(f_processStateExm);
    }

    timers::NanoSecondType syncTimestamp{0U};
    test::LogCheck logCheck;
};

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify throw specification for methods**
///
/// _`VerifyExceptionSpecifier`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Check noexcept specification for ProcessStateReader()         false
///    2      Check noexcept specification for registerProcessState()       false
///    3      Check noexcept specification for registerExmProcessState()    false
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyExceptionSpecifier)
{
    static_assert(std::is_nothrow_constructible<ifexm::ProcessStateReader>::value == false,
                  "ProcessStateReader constructor is not noexcept(false)");
    ifexm::ProcessStateReader processStateReader;
    EXPECT_EQ(noexcept(processStateReader.registerProcessState(*ifexm::s_mockProcessState_p, 1)), false);
    EXPECT_EQ(noexcept(processStateReader.registerExmProcessState(*ifexm::s_mockProcessState_p)), false);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify initialization for ProcessStateReader**
///
/// _`VerifyInitialization`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      | Initialize reader process state with error-free result       init() = true
///           | Trigger successful initialization for State Client
///    2      | Initialize reader process state with error result            init() = false
///           | Trigger failed initialization for State Client
///           | (kCommunicationError)
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(ProcessStateReader_UT, VerifyInitialization)
{
    ifexm::ProcessStateReader processStateReader;
    ara::core::Result<void> resultSuccess;
    ara::core::Result<void> resultError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    bool flagInit{false};

    // 1
    EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, Init()).Times(1).WillOnce(Return(resultSuccess));
    ASSERT_EQ(processStateReader.init(), true);

    // 2
    EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, Init()).Times(1).WillOnce(Return(resultError));
    logCheck.capture();
    flagInit = processStateReader.init();
    logCheck.expectLogs(__LINE__, {{"ERROR", "Reader", "failed", "initialization", "State Client"}});
    ASSERT_EQ(flagInit, false);
}

/// @brief Returns a ProcessStateReader which has been successfully initialized
/// @return Initialized ProcessStateReader
std::unique_ptr<ifexm::ProcessStateReader> getInitializedPSReader()
{
    std::unique_ptr<ifexm::ProcessStateReader> reader = std::make_unique<ifexm::ProcessStateReader>();
    ara::core::Result<void> successfulResult;
    EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, Init()).Times(1).WillOnce(Return(successfulResult));
    EXPECT_EQ(reader->init(), true);
    return reader;
}

enum class EDeRegisterAction
{
    registerSuccess,
    registerFail,
    deregister
};

struct RegisterRequests
{
    int16_t processId;
    EDeRegisterAction action;
};

// VerifyRegisterDeregister_<test cases>
class ProcessStateReader_UT_paramDeRegister : public ::testing::WithParamInterface<std::vector<RegisterRequests>>,
                                              public ProcessStateReader_UT
{
};

void testRegisterDeregister(std::unique_ptr<bosch::vrte::saf::ifexm::ProcessStateReader>& processStateReader_r,
                            std::vector<tests::unittests::RegisterRequests>& registerRequests_r,
                            bosch::vrte::saf::test::LogCheck& logCheck_r)
{
    for (uint8_t index{0}; index < registerRequests_r.size(); index++)
    {
        int16_t procId = registerRequests_r.at(index).processId;
        if (registerRequests_r.at(index).action == EDeRegisterAction::deregister)
        {
            processStateReader_r->deregisterProcessState(procId);
        }
        else
        {
            ifexm::ProcessCfg processCfg;
            processCfg.processShortName = "TestProcessWithId" + procId;
            processCfg.processId = procId;
            ifexm::ProcessState processState(processCfg);

            bool expectSuccess{registerRequests_r.at(index).action == EDeRegisterAction::registerSuccess};
            if (!expectSuccess)
            {
                EXPECT_CALL(*ifexm::s_mockProcessState_p, getConfigName())
                    .Times(1)
                    .WillOnce(Return(processCfg.processShortName));
                logCheck_r.capture();
            }
            EXPECT_EQ(processStateReader_r->registerProcessState(processState, processCfg.processId), expectSuccess);
            expectSuccess ? void() : logCheck_r.expectLogs(__LINE__, {{"ERROR", "Reader", "not register"}});
        }
    }
}

TEST_P(ProcessStateReader_UT_paramDeRegister, VerifyRegisterDeregister)
{
    auto processStateReader = getInitializedPSReader();

    std::vector<RegisterRequests> registerRequests{GetParam()};
    testRegisterDeregister(processStateReader, registerRequests, logCheck);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify de/registerProcessState behavior for boundary values**
///
/// _`VerifyRegisterDeregister_BoundaryValues`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Register process states with IDs                            | all registerProcessState are successful
///           |  - {0, 1, 42, INT16_MAX-1, INT16_MAX}                       |
///           | Note: Negative values are not used as they are treated as   |
///           | invalid IDs. (INT16_MIN..-1)                                |
/// Step 2    | Deregister of process states with IDs                       |
///           |  - {0, 1, 42, INT16_MAX-1, INT16_MAX}                       |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyRegisterDeregister_BoundaryValues, ProcessStateReader_UT_paramDeRegister,
                         testing::Values(std::vector<RegisterRequests>{
                             {0, EDeRegisterAction::registerSuccess},
                             {1, EDeRegisterAction::registerSuccess},
                             {42, EDeRegisterAction::registerSuccess},
                             {INT16_MAX - 1, EDeRegisterAction::registerSuccess},
                             {INT16_MAX, EDeRegisterAction::registerSuccess},
                             {0, EDeRegisterAction::deregister},
                             {1, EDeRegisterAction::deregister},
                             {42, EDeRegisterAction::deregister},
                             {INT16_MAX - 1, EDeRegisterAction::deregister},
                             {INT16_MAX, EDeRegisterAction::deregister}}));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify registerProcessState behavior for duplicate IDs**
///
/// _`VerifyRegisterDeregister_DuplicateId`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// RUN 0     | Register process states with IDs                            | 2nd register for ID 12 fails
///           |  - {10, 11, 12, 12}                                         | Error message is logged
///           | NO deregister of process states                             |
/// RUN 1     | Register process states with IDs                            | all registerProcessState are successful
///           |  - {10, 11, 12}                                             |
///           | Deregister of process states with IDs                       |
///           |  - {12}                                                     |
///           | Register process states with IDs                            | all registerProcessState are successful
///           |  - {12}                                                     |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}

INSTANTIATE_TEST_SUITE_P(VerifyRegisterDeregister_DuplicateId, ProcessStateReader_UT_paramDeRegister,
                         testing::Values(std::vector<RegisterRequests>{{10, EDeRegisterAction::registerSuccess},
                                                                       {11, EDeRegisterAction::registerSuccess},
                                                                       {12, EDeRegisterAction::registerSuccess},
                                                                       {12, EDeRegisterAction::registerFail}},
                                         std::vector<RegisterRequests>{{10, EDeRegisterAction::registerSuccess},
                                                                       {11, EDeRegisterAction::registerSuccess},
                                                                       {12, EDeRegisterAction::registerSuccess},
                                                                       {12, EDeRegisterAction::deregister},
                                                                       {12, EDeRegisterAction::registerSuccess}}));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify deregisterProcessState behavior for double deregister**
///
/// _`VerifyRegisterDeregister_DoubleDeregister`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Register process states with IDs                            | all registerProcessState are successful
///           |  - {30, 31, 32}                                             |
/// Step 2    | Deregister of process states with IDs                       |
///           |  - {30, 31, 32, 30, 31, 32}                                 | (additional deregister has no effect)
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyRegisterDeregister_DoubleDeregister, ProcessStateReader_UT_paramDeRegister,
                         testing::Values(std::vector<RegisterRequests>{{30, EDeRegisterAction::registerSuccess},
                                                                       {31, EDeRegisterAction::registerSuccess},
                                                                       {32, EDeRegisterAction::registerSuccess},
                                                                       {30, EDeRegisterAction::deregister},
                                                                       {31, EDeRegisterAction::deregister},
                                                                       {32, EDeRegisterAction::deregister},
                                                                       {30, EDeRegisterAction::deregister},
                                                                       {31, EDeRegisterAction::deregister},
                                                                       {32, EDeRegisterAction::deregister}}));

class ProcessStateReader_UT_paramNrExmProcess
    : public ::testing::WithParamInterface<std::tuple<uint8_t, timers::NanoSecondType>>,
      public ProcessStateReader_UT
{
};

// VerifyRegisterAndDistributeEXM
TEST_P(ProcessStateReader_UT_paramNrExmProcess, VerifyRegisterAndDistributeEXM)
{
    uint8_t nrExmProcesses = std::get<0>(GetParam());
    timers::NanoSecondType timestamp = std::get<1>(GetParam());

    // 1
    auto processStateReader = getInitializedPSReader();

    // 2
    ara::core::Vector<std::unique_ptr<ifexm::MockProcessState>> exmProcesses;
    for (uint8_t index = 0; index < nrExmProcesses; index++)
    {
        ifexm::ProcessCfg exmProcessCfg;
        exmProcessCfg.processShortName = "ExmProcess" + std::to_string(index);
        exmProcessCfg.processId = -2;
        exmProcesses.emplace_back(std::make_unique<ifexm::MockProcessState>(exmProcessCfg));
    }
    for (auto& exmProcess : exmProcesses)
    {
        processStateReader->registerExmProcessState(*exmProcess);
    }

    // 3
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(ifexm::ProcessState::EProcState::running)).Times(nrExmProcesses);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(timestamp)).Times(nrExmProcesses);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(nrExmProcesses);
    processStateReader->distributeExmActivation(timestamp);
}

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify distributeExmActivation behavior and registerExmProcessState effect on it**
///
/// _`VerifyRegisterAndDistributeEXM`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
///    1      | Initialize reader process state with error-free result
///    2      | Construct parameterized number of EXM ProcessStates with
///           |  Name: "ExmProcess<number>", Id: -2
///           |  - 0
///           |  - 1
///           |  - 10
///           |  - 100
///           | Register all EXM Processes via registerExmProcessState()    | No exception is thrown.
///    3      | For each case of step 2 trigger distributeExmActivation()   | For every registered EXM ProcessState:
///           | with parameterized timestamp argument:                      |   - setState(running) is called
///           |  - 0ns (prove tolerated boundary)                           |   - setTimestamp(timestamp) is called
///           |  - 1ns                                                      |   - pushData() is called
///           |  - 42 milliseconds (boundary testing mid value)
///           |  - UINT64_MAX-1ns
///           |  - UINT64_MAXns (prove tolerated boundary)
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}

INSTANTIATE_TEST_SUITE_P(VerifyRegisterAndDistributeEXM, ProcessStateReader_UT_paramNrExmProcess,
                         testing::Combine(testing::Values(0U, 1U, 10U, 100U),  // nrExmProcesses
                                          testing::Values(0U, 1U, 42 * 1000 * 1000U, UINT64_MAX - 1U,
                                                          UINT64_MAX)),  // timestamp
                         [](const testing::TestParamInfo<ProcessStateReader_UT_paramNrExmProcess::ParamType>& info) {
                             std::string name{"numExm"};
                             name += std::to_string(std::get<0>(info.param));
                             name += "_timestamp";
                             name += std::to_string(std::get<1>(info.param));
                             return name;
                         });

// DistributeChanges_<test cases>
struct expectPush
{
    ifexm::ProcessState::EProcState processState;
    int16_t functionGroupStateId;
    timers::NanoSecondType timestamp;
    bool push;
};

struct ExpectDistribute
{
    std::vector<expectPush> expectPushes;
    timers::NanoSecondType timestamp;
};

class ProcessStateReader_UT_paramDistribute
    : public ::testing::WithParamInterface<std::tuple<
          std::vector<RegisterRequests>, std::vector<exm::psc::PosixProcess>, std::vector<ExpectDistribute>>>,
      public ProcessStateReader_UT
{
};

TEST_P(ProcessStateReader_UT_paramDistribute, VerifyDistributeChanges)
{
    auto processStateReader{getInitializedPSReader()};

    // Setup
    std::vector<RegisterRequests> registerRequests{std::get<0>(GetParam())};
    testRegisterDeregister(processStateReader, registerRequests, logCheck);

    std::vector<exm::psc::PosixProcess> processUpdates{std::get<1>(GetParam())};
    std::vector<ExpectDistribute> expectDistributes{std::get<2>(GetParam())};

    // Step 1 Expect process updates
    uint16_t numProcessUpdates{static_cast<uint16_t>(processUpdates.size())};
    expectChangedPosixProcessCalls(processUpdates, numProcessUpdates);

    // Step 2 Distribute changes
    bool deferPush{false};
    for (auto& expectDistribute : expectDistributes)
    {
        std::vector<expectPush> expectPushes{expectDistribute.expectPushes};
        Sequence seq;
        if (deferPush)
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1).InSequence(seq);
        }
        for (auto& expectPush : expectPushes)
        {
            EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(expectPush.processState)).Times(1).InSequence(seq);
            EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(expectPush.functionGroupStateId))
                .Times(1)
                .InSequence(seq);
            EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(expectPush.timestamp)).Times(1).InSequence(seq);
            if (expectPush.push)
            {
                EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(1).InSequence(seq);
                deferPush = false;
            }
            else
            {
                deferPush = true;
            }
        }

        timers::NanoSecondType syncTimestamp{expectDistribute.timestamp};
        ASSERT_EQ(processStateReader->distributeChanges(syncTimestamp), true);
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
    }
}

// clang-format off
/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Common steps for verify distribution test cases**
///
/// _`DistributeChanges_Common`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///   Setup   | Initialize reader process state with error-free result                   | All registerProcessState are successful
///           | Register the following processes                                         |
///           |     - Name: "TestProcessWithId0", Id: 0                                  |
///           |     - Name: "TestProcessWithId1", Id: 1                                  |
///           |     - Name: "TestProcessWithId2", Id: 2                                  |
///           |     - Name: "TestProcessWithId3", Id: 3                                  |
///           |     - Name: "TestProcessWithId<INT16_MAX>", Id: <INT16_MAX>              |
///           | Deregister the following processes                                       |
///           |     - Name: "TestProcessWithId3", Id: 3                                  |
/// ========= ========================================================================== =============================================
///
/// _`DistributeChanges_CommonExpect`
///
/// | Common expected results for all RUNs:
/// | - distributeChanges() is successful.
/// | - Process changes are forwarded via ProcessState class set methods and followed by pushData() method
/// |   (setState(), setFunctionGroupState(), setTimestamp()).
///
/// @endverbatim
/// @}
std::vector<RegisterRequests> defaultRegisterReq{{0, EDeRegisterAction::registerSuccess},
                                                 {1, EDeRegisterAction::registerSuccess},
                                                 {2, EDeRegisterAction::registerSuccess},
                                                 {3, EDeRegisterAction::registerSuccess},
                                                 {INT16_MAX, EDeRegisterAction::registerSuccess},
                                                 {3, EDeRegisterAction::deregister}};


/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes: No relevant process updates**
///
/// _`VerifyDistributeChanges_NoRelevantUpdates`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///  Setup    | For each run do common setup steps `DistributeChanges_Common`_           |
///  RUN 0    | **No process updates**                                                   | `DistributeChanges_CommonExpect`_
///           | Step 1: Simulate following process changes in EXM-client:                |
///           |     - None                                                               |
///           | Step 2: Distribute changes with syncTimestamp:                           | - NO process changes are forwarded.
///           |     - 1'000'050 ns                                                       |
///  RUN 1    | **No relevant process updates**                                          | `DistributeChanges_CommonExpect`_
///           | Step 2: Simulate following process changes in EXM-client:                |
///           |     - Id: 10,   State: RUNNING,  FunGrp: 10, timestamp: 1'000'010 ns     |
///           |     - Id: 42,   State: RUNNING,  FunGrp: 20, timestamp: 1'000'020 ns     |
///           |     - Id: 1000, State: RUNNING,  FunGrp: 30, timestamp: 1'000'030 ns     |
///           | Step 3: Distribute changes with syncTimestamp:                           | - NO process changes are forwarded.
///           |     - 1'000'050 ns                                                       |
/// ========= ========================================================================== =============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyDistributeChanges_NoRelevantUpdates, ProcessStateReader_UT_paramDistribute,
                         testing::Values(std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess>{},
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{},
                                                                 1'000'050U
                                                             }
                                                         }),
                                         std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){10, exm::apl::State::RUNNING, 10, (timespec){0, 1'000'010U}},
                                                             (exm::psc::PosixProcess){42, exm::apl::State::RUNNING, 20, (timespec){0, 1'000'020U}},
                                                             (exm::psc::PosixProcess){1000, exm::apl::State::RUNNING, 30, (timespec){0, 1'000'030U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{},
                                                                 1'000'050U
                                                             }
                                                         })));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes: 1 relevant process update**
///
/// _`VerifyDistributeChanges_OneUpdate`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///  Setup    | For each run do common setup steps `DistributeChanges_Common`_           |
///  RUN 0    | **1 relevant process update (MinVal)**                                   | `DistributeChanges_CommonExpect`_
///           | Step 1: Simulate following process changes in EXM-client:                |
///           |     - Id: 0,    State: IDLE,      FunGrp:  0, timestamp: 0 ns            |
///           | Step 2: Distribute changes with syncTimestamp:                           | - Values for Id: 0 are forwarded
///           |     - 1 ns                                                               |
///  RUN 1    | **1 relevant process update (MidVal)**                                   | `DistributeChanges_CommonExpect`_
///           | Step 1: Simulate following process changes in EXM-client:                |
///           |     - Id: 2,    State: RUNNING,   FunGrp: 10, timestamp: 1'000'010 ns    |
///           | Step 2: Distribute changes with syncTimestamp:                           | - Values for Id: 2 are forwarded
///           |     - 1'000'050 ns                                                       |
///  RUN 2    | **1 relevant process update (MaxVal)**                                   | `DistributeChanges_CommonExpect`_
///           | Step 1: Simulate following process changes in EXM-client:                |
///           |     - Id: INT16_MAX, State: TERMINATED,                                  |
///                   FunGrp: INT16_MAX, timestamp: UINT64_MAX-1 ns                      |
///           | Step 2: Distribute changes with syncTimestamp:                           | - Values for Id: INT16_MAX are forwarded
///           |     - UINT64_MAX ns                                                      |
/// ========= ========================================================================== =============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyDistributeChanges_OneUpdate, ProcessStateReader_UT_paramDistribute,
                         testing::Values(std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){0, exm::apl::State::IDLE, 0, (timespec){0, 0U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{{ifexm::ProcessState::EProcState::idle, 0, 0U, true}},
                                                                 1U
                                                             }
                                                         }),
                                         std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){2, exm::apl::State::RUNNING, 10, (timespec){0, 1'000'010U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush> {{ifexm::ProcessState::EProcState::running, 10, 1'000'010U, true}},
                                                                 1'000'050U
                                                             }
                                                         }),
                                         std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){INT16_MAX, exm::apl::State::TERMINATED, INT16_MAX, (timespec){18'446'744'073, 709'551'615U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{{ifexm::ProcessState::EProcState::off, INT16_MAX, UINT64_MAX, true}},
                                                                 UINT64_MAX
                                                             }
                                                         })));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes: 1 relevant process update deferred**
///
/// _`VerifyDistributeChanges_OneUpdateDeferred`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///  Setup    | For each run do common setup steps `DistributeChanges_Common`_           |
///  RUN 0    | **1 relevant process update deferred to next call**                      | `DistributeChanges_CommonExpect`_
///           | Step 1: Simulate following process changes in EXM-client:                |
///           |     - Id: 2,    State: RUNNING,   FunGrp: 10, timestamp: 1'000'010 ns    |
///           | Step 2: Distribute changes with syncTimestamp:                           | - Values for Id: 2 are forwarded
///           |     - 1'000'009 ns                                                       |   with 2nd distributeChanges() call
///           |     - 1'000'010 ns                                                       |
/// ========= ========================================================================== =============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyDistributeChanges_OneUpdateDeferred, ProcessStateReader_UT_paramDistribute,
                         testing::Values(std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){2, exm::apl::State::RUNNING, 10, (timespec){0, 1'000'010U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{{ifexm::ProcessState::EProcState::running, 10, 1'000'010U, false}},
                                                                 1'000'009U
                                                             },
                                                             {
                                                                 std::vector<expectPush>{},
                                                                 1'000'010U
                                                             }
                                                         })));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes: multiple process updates**
///
/// _`VerifyDistributeChanges_MultipleUpdates`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///  Setup    | For each run do common setup steps `DistributeChanges_Common`_           |
///  RUN 0    | **3 relevant process updates**                                           | `DistributeChanges_CommonExpect`_
///           | Step 2: Simulate following process changes in EXM-client:                |
///           |     - Id: 0, State: IDLE,         FunGrp: 10,  timestamp: 1'000'010 ns   |
///           |     - Id: 1, State: INITIALIZING, FunGrp: 20,  timestamp: 1'000'020 ns   |
///           |     - Id: 2, State: RUNNING,      FunGrp: 30,  timestamp: 1'000'030 ns   |
///           |     - Id: 10, State: TERMINATED,  FunGrp: 100, timestamp: 1'000'040 ns   |
///           | Step 3: Distribute changes with syncTimestamp:                           | - Values for Id: 0,1,2 are forwarded
///           |     - 1'000'050 ns                                                       |
/// ========= ========================================================================== =============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyDistributeChanges_MultipleUpdates, ProcessStateReader_UT_paramDistribute,
                         testing::Values(std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){0, exm::apl::State::IDLE, 10, (timespec){0, 1'000'010U}},
                                                             (exm::psc::PosixProcess){1, exm::apl::State::INITIALIZING, 20, (timespec){0, 1'000'020U}},
                                                             (exm::psc::PosixProcess){2, exm::apl::State::RUNNING, 30, (timespec){0, 1'000'030U}},
                                                             (exm::psc::PosixProcess){10, exm::apl::State::TERMINATED, 100, (timespec){0, 1'000'040U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{
                                                                     {ifexm::ProcessState::EProcState::idle, 10, 1'000'010U, true},
                                                                     {ifexm::ProcessState::EProcState::init, 20, 1'000'020U, true},
                                                                     {ifexm::ProcessState::EProcState::running, 30, 1'000'030U, true}
                                                                 },
                                                                 1'000'050U}
                                                         })));

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Distribution of Process State changes: multiple process updates deferred**
///
/// _`VerifyDistributeChanges_MultipleUpdatesDeferred`
///
/// ========= ========================================================================== =============================================
/// Test Step         Description                                                             Expected Result
/// ========= ========================================================================== =============================================
///  Setup    | For each run do common setup steps `DistributeChanges_Common`_           |
///  RUN 0    | **3 relevant process updates**                                           | `DistributeChanges_CommonExpect`_
///           | Step 2: Simulate following process changes in EXM-client:                |
///           |     - Id: 0, State: IDLE,         FunGrp: 1,  timestamp: 10 ns           |
///           |     - Id: 1, State: INITIALIZING, FunGrp: 2,  timestamp: 20 ns           |
///           |     - Id: 2, State: RUNNING,      FunGrp: 3,  timestamp: 30 ns           |
///           |     - Id: 3, State: TERMINATED,  FunGrp: 4, timestamp: 40 ns             |
///           | Step 3: Distribute changes with syncTimestamp:                           | - Values for Id: 0,1,2 are forwarded
///           |     - 0 ns                                                               | with 2nd distributeChanges() call
///           |     - 50 ns                                                              |
/// ========= ========================================================================== =============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyDistributeChanges_MultipleUpdatesDeferred, ProcessStateReader_UT_paramDistribute,
                         testing::Values(std::make_tuple(defaultRegisterReq,
                                                         std::vector<exm::psc::PosixProcess> {
                                                             (exm::psc::PosixProcess){0, exm::apl::State::IDLE, 1, (timespec){0, 10U}},
                                                             (exm::psc::PosixProcess){1, exm::apl::State::INITIALIZING, 2, (timespec){0, 20U}},
                                                             (exm::psc::PosixProcess){2, exm::apl::State::RUNNING, 3, (timespec){0, 30U}},
                                                             (exm::psc::PosixProcess){10, exm::apl::State::TERMINATED, 4, (timespec){0, 40U}}
                                                         },
                                                         std::vector<ExpectDistribute> {
                                                             {
                                                                 std::vector<expectPush>{
                                                                     {ifexm::ProcessState::EProcState::idle, 1, 10U, false}
                                                                 },
                                                                 0U
                                                             },
                                                             {
                                                                 std::vector<expectPush>{
                                                                     {ifexm::ProcessState::EProcState::init, 2, 20U, true},
                                                                     {ifexm::ProcessState::EProcState::running, 3, 30U, true}
                                                                 },
                                                                 50U
                                                             },
                                                         })));
// clang-format on

/// @page ProcessStateReaderUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify handling of errors returned from GetNextChangedPosixProcess**
///
/// _`handlesErrors_WhenReadingProcessStates`
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                                         Expected Result
/// ========= ================================================================ ========================================
///   Setup   | Initialize ProcessStateReader with error-free result
///    1      | Make GetNextChangedPosixProcess return different errors
///           | injected via test parameter
///   Run 1   | kGeneralError                                                   distributeChanges fails
///   Run 2   | kCommunicationError                                             distributeChanges fails
///   Run 3   | kPosixProcessOverflow                                           distributeChanges fails
///   Run 4   | kNoOsInteraction                                                distributeChanges fails
///   Run 5   | kNoStateManagement                                              distributeChanges fails
///   Run 6   | kNoExmConfiguration                                             distributeChanges fails
/// ========= ================================================================ ========================================
///
/// @endverbatim
/// @}

class ProcessStateReader_UT_Parameterized : public ::testing::WithParamInterface<exm::psc::ProcessStateClientErrc>,
                                            public ProcessStateReader_UT
{
};

TEST_P(ProcessStateReader_UT_Parameterized, handlesErrors_WhenReadingProcessStates)
{
    // Initialize
    auto processStateReader = getInitializedPSReader();

    // Step 1
    auto result = ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(GetParam());
    EXPECT_CALL(*exm::psc::s_mockProcessStateClient_p, GetNextChangedPosixProcess()).WillOnce(Return(result));

    syncTimestamp = 1000000U;
    ASSERT_EQ(processStateReader->distributeChanges(syncTimestamp), false);
}

INSTANTIATE_TEST_SUITE_P(ProcessStateReaderErrors, ProcessStateReader_UT_Parameterized,
                         ::testing::Values(exm::psc::ProcessStateClientErrc::kGeneralError,
                                           exm::psc::ProcessStateClientErrc::kCommunicationError,
                                           exm::psc::ProcessStateClientErrc::kPosixProcessOverflow,
                                           exm::psc::ProcessStateClientErrc::kNoOsInteraction,
                                           exm::psc::ProcessStateClientErrc::kNoStateManagement,
                                           exm::psc::ProcessStateClientErrc::kNoExmConfiguration),
                         [](const ::testing::TestParamInfo<ProcessStateReader_UT_Parameterized::ParamType>& info) {
                             const std::string name = "ErrorCode" + std::to_string(static_cast<int>(info.param));
                             return name;
                         });

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete exm::psc::s_mockProcessStateClient_p;
    delete ifexm::s_mockProcessState_p;
    delete timers::s_mockTimeConversion_p;

    return testResult;
}
