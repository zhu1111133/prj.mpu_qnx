//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "bosch/vrte/saf/recovery/Notification.hpp"
#undef private

// Stub needs to be included before other ara::log mocks
#include <ara/core/future.h>
#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include "LogStreamToCout.h"
#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

// Mocks
#include "MockFunctionGroup.hpp"
#include "MockOsClock.hpp"
#include "MockTimeConversion.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "helper/string_conversion.hpp"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte;
using namespace bosch::vrte::saf;
using namespace xaap::vrte::saf::recovery::supervision;
using namespace ara::phm;

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

using test::LogCheck;

namespace tests
{
namespace componenttests
{

// clang-format off
/// @brief Recovery Component Test
///
/// @page RecoveryCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Recovery_SCT
///      :id: TS_CT_RECOVERY
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_RECOVERY,
///          PUB_ARA_PHM_RECOVERYACTION
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_state_transition, 
///         test_SWS_PHM_00104,
///         no_test_SWS_PHM_00101,
///         no_test_SWS_PHM_01141,
///         no_test_SWS_PHM_01149,
///         no_test_SWS_PHM_01151,
///         no_test_TPS_MANI_01280,
///         no_test_TPS_MANI_03516
///
///      **Test Scope**
///
///          This component test is focusing on :need:`SC_BOSCH_VRTE_SAF_RECOVERY` component.
///          Interaction between the Notification class and RecoveryActionProxy 
///          is verified as it is shown in sequence diagram(s).
///
///          - :ref:`recovery-seq-asyn`
///          - :ref:`recovery-notification-send`
///          - :ref:`recovery-notification-cyclic`
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///             - Recovery
///             - com-communication-manager: RecoveryActionProxy
///             - Common
///
///          The following software components are mocked in order to gain test control possibilities:
///   
///             - Timers (test control)
///             - Logging (assessment)
///             - FunctionGroup (test control)
///             - RecoveryNotification: RecoveryHandlerAsync(...) is mocked to return response by tracking monotonic timestamp.
///                 - RecoveryHandlerAsync(...) waits until main function reaches specific response timestamp.
///                 - mockReturnValueGetMonotonicSystemClock is written by main test fixture and read by 
///                   RecoveryHandlerAsync(...).
///                 - This approach improves synchronization of two threads (test fixture and RecoveryHandlerAsync) and 
///                   avoids complicated sleep delays to realize expected response.
///
///         **State Transitions**
///             
///             The following state machine is considered for deriving recovery testcases.
///
///             - :ref:`recovery-states`
///
///         +--------------------+------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         | State              | Input                                          | Action                     | Target State       |  TestCase                                                                |
///         +====================+================================================+============================+====================+==========================================================================+
///         | Idle               | | initProxy()                                  | | Request find service     | Idle               | `Verify_Idle_to_Idle`_                                                   |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | None                     | Idle               | `Verify_Idle_to_Idle`_                                                   |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | send(error)                                  | | Store error information  | Sending            | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
///         |                    | |   NotificationConfig is available.           | |                          |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | send(error)                                  | | Ignore error information | Timeout            | `Verify_Idle_to_Timeout_NoNotificationConfig`_                           |
///         |                    | |   NotificationConfig is not available.       | | Set timeout              |                    |                                                                          |
///         +--------------------+------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |  Sending           | | cyclicTrigger()                              | | Invoke recoveryHandler   | WaitingForResponse | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
///         |                    | |   Service instance is available.             | | via ara::com             |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | Set timeout              | Timeout            | `Verify_Sending_to_Timeout_RecoveryHandlerServiceUnavailable`_           |
///         |                    | |   Service instance is not available.         | |                          |                    |                                                                          |
///         +--------------------+------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         | WaitingForResponse | | cyclicTrigger()                              | | None                     | WaitingForResponse | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
///         |                    | |   Future object valid but not ready.         | |                          |                    |                                                                          |
///         |                    | |   Elapsed time <= configured timeout         | |                          |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | None                     | Idle               | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
///         |                    | |   Future object is valid and ready.          | |                          |                    |                                                                          |
///         |                    | |   Received recovery response is correct.     | |                          |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | Set timeout              | Timeout            | Notification_UT::VerifyCyclicTriggerFuture                               |
///         |                    | |   Future object is invalid.                  | |                          |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | Set timeout              | Timeout            | `Verify_Waiting_to_Timeout_to_Timeout_Elapsed`_                          |
///         |                    | |   Future object is valid but not ready.      | |                          |                    |                                                                          |
///         |                    | |   Elapsed time > configured timeout          | |                          |                    |                                                                          |
///         |                    +------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         |                    | | cyclicTrigger()                              | | Set timeout              | Timeout            | `Verify_Sending_to_Waiting_to_Timeout_RecoveryHandlerIncorrectResponse`_ |
///         |                    | |   Future object is valid and ready.          | |                          |                    |                                                                          |
///         |                    | |   Received recovery response is not correct. | |                          |                    |                                                                          |
///         +--------------------+------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///         | Timeout            | | cyclicTrigger()                              | | None                     | Timeout            | `Verify_Waiting_to_Timeout_to_Timeout_Elapsed`_                          |
///         +--------------------+------------------------------------------------+----------------------------+--------------------+--------------------------------------------------------------------------+
///
///         .. note::
///
///             - Each transition is covered by at least one test.
///             - "Sending" is an intermediate state. "Sending" -> "Sending" is not a valid testcase for testing. 
///
///         **Equivalence Class / Boundary Testing / Interface Testing**
///
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | Element                                                     | Test Method         | Partition [Value]                                                          | Configuration                                 |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | NotificationConfig.configName                               | interface (config), | | valid ["SampleRecoveryNotificationMid"]                                  | | `NotificationConfig_mid_values`_            |
///         |                                                             | equivalence class   | | invalid : covered by tooling, mandatory DSL value                        | |                                             |
///         |                                                             |                     | |           [RecoveryNotification.shortName]                               | |                                             |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | NotificationConfig.serviceInstanceSpecifierPath             | interface (config), | | valid ["SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM"]       | | `NotificationConfig_mid_values`_            |
///         |                                                             | equivalence class   | |                                                                          | |                                             |
///         |                                                             |                     | | invalid : ["/my/invalid/instanceSpecifier"]                              | | `Init_fails_for_invalid_Instance_Specifier` |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | NotificationConfig.functionGroupMetaModelIdentifier         | interface (config), | | valid ["/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"]      | | `NotificationConfig_mid_values`_            |
///         |                                                             | equivalence class   | | invalid : covered by tooling, mandatory DSL value                        | |                                             |
///         |                                                             |                     | |           [RecoveryNotification.functionGroupMetaModelIdentifier]        | |                                             |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | NotificationConfig.timeout                                  | interface (config), | | valid [2 s]                                                              | | `NotificationConfig_mid_values`_            |
///         |                                                             | equivalence class,  | | invalid : covered by tooling, mandatory DSL value                        | |                                             |
///         |                                                             | boundary testing    | |           [RecoveryNotification.recoveryNotificationTimeout]             | |                                             |
///         |                                                             |                     | | min1 [0 s] : [limited to 1 ns by                                         | |                                             |
///         |                                                             |                     | |     RecoveryNotification.recoveryNotificationTimeout]                    | |                                             |
///         |                                                             |                     | | max1 [u64_max s] : [limited to 60 s by                                   | |                                             |
///         |                                                             |                     | |     RecoveryNotification.recoveryNotificationTimeout]                    | |                                             |
///         |                                                             |                     | | min2 [1 ns]                                                              | | `NotificationConfig_min_values`_            |
///         |                                                             |                     | | max2 [60 s]                                                              | | `NotificationConfig_max_values`_            |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | NotificationConfig availability                             | interface (config), | | configured [NotificationConfig_mid_values]                               | | `NotificationConfig_mid_values`_            |
///         |                                                             | equivalence class   | | empty [] (refer `Verify_Idle_to_Timeout_NoNotificationConfig`_)          | |                                             |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | SupervisionErrorInfo.failedProcessExecutionError            | interface (config), | | valid [100] (This parameter is not supported currently.)                 | | `SupervisionErrorInfoConfig_mid_values`_    |
///         |                                                             | equivalence class,  | | min [0]                                                                  | | `SupervisionErrorInfoConfig_min_values`_    |
///         |                                                             | boundary testing    | | max [u32_max]                                                            | | `SupervisionErrorInfoConfig_max_values`_    |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | SupervisionErrorInfo.failedSupervisionType                  | interface (config), | | valid [DeadlineSupervision]                                              | | `SupervisionErrorInfoConfig_mid_values`_    |
///         |                                                             | equivalence class   | |                                                                          | |                                             |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///         | SupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier | interface (config), | | valid ["/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"]      | | `SupervisionErrorInfoConfig_mid_values`_    |
///         |                                                             | equivalence class   | | invalid : covered by NotificationConfig.functionGroupMetaModelIdentifier | |                                             |
///         +-------------------------------------------------------------+---------------------+----------------------------------------------------------------------------+-----------------------------------------------+
///
///         .. note::
///
///             - Interfaces which are relevant for interaction of software units are considered here. Class internal parameters are
///               not considered here.
///             - Boundary testing is applied with 2-value.
///
///         **Interface Testing**
///
///         +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///         | Interface                                                       | TestCase                                                                  |
///         +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///         | | Provided interfaces from Recovery:                            | |                                                                         |
///         | | Notification()                                                | | `Verify_Idle_to_Timeout_NoNotificationConfig`_                          |
///         | | Notification(const NotificationConfig&)                       | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | bool initProxy()                                              | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | void send(const recovery::supervision::SupervisionErrorInfo&) | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | void cyclicTrigger(void)                                      | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | bool isFinalTimeoutStateReached(void)                         | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | const ara::core::String& getConfigName(void)                  | | `Verify_Idle_to_Idle`_                                                  |
///         | | bool hasProxy()                                               | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///         | | Required interfaces for Recovery:                             | |                                                                         |
///         | | com-communication-manager::RecoveryActionProxy                | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | Logging::PhmLogger                                            | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | Timers::OsClock                                               | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         | | Timers::TimeConversion                                        | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_ |
///         +-----------------------------------------------------------------+---------------------------------------------------------------------------+
///
///         .. note::
///
///             - The specified interface may be tested in more than one tests. For coverage purpose, only one reference 
///               is listed here. 
///             - For mocked required interface, the focus in this component testing is to check if interface type and 
///               integration are correct. Verification of dynamic behavior of mocked required interface is in the scope of binary test.
///
///         **Fault Injection Tests**
///
///         +----------------------------------------+--------------------------------+
///         | Interface                              | Reference to state transitions |
///         +----------------------------------------+--------------------------------+
///         | | Recovery Proxy is not available.     | Sending -> Timeout             |
///         +----------------------------------------+--------------------------------+
///         | | Recovery response is not correct.    | WaitingForResponse -> Timeout  |
///         +----------------------------------------+--------------------------------+
///         | | Recovery Future object is invalid.   | WaitingForResponse -> Timeout  |
///         +----------------------------------------+--------------------------------+
///         | | Recovery Future object is not ready. | WaitingForResponse -> Timeout  |
///         | | Elapsed time > configured timeout    |                                |
///         +----------------------------------------+--------------------------------+
///
///         **Requirement-based tests**
///
///         +-------------------------------------+----------------------------------------------------+
///         | Requirement                         | Reference                                          |
///         +-------------------------------------+----------------------------------------------------+
///         | All 'no_test' tagged requirements   | | Intentionally covered by qualification test only |
///         |                                     | | (unit or binary test)                            |
///         +-------------------------------------+----------------------------------------------------+
///         | :need:`SWS_PHM_00104`               | | WaitingForResponse -> Timeout                    |
///         |                                     | |   Elapsed time > configured timeout              |
///         +-------------------------------------+----------------------------------------------------+
///
///      **Configurations**
///
///      .. doxygenpage:: RecoveryCompTestConfig
///         :project: Platform_Health_Management
///
///
///      **Test cases**
///
///      .. doxygenpage:: RecoveryCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @brief RecoveryAction class used for testing with implementation of RecoveryHandler
class RecoveryActionTest : public ara::phm::RecoveryAction
{
public:
    // Use parent class constructor
    using ara::phm::RecoveryAction::RecoveryAction;

    RecoveryActionTest(const RecoveryActionTest&) = delete;
    RecoveryActionTest& operator=(const RecoveryActionTest&) & = delete;

    // Forward to parent class move constructor
    RecoveryActionTest(RecoveryActionTest&& rhs) noexcept : RecoveryAction(std::move(rhs))
    {
    }

    // Forward to parent class move assignment
    RecoveryActionTest& operator=(RecoveryActionTest&& rhs)
    {
        ara::phm::RecoveryAction::operator=(std::move(rhs));
        return *this;
    }

    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision),
                (override));
};

class RecoveryActionAsyncTest : public RecoveryActionTest
{
public:
    // Use parent class constructor
    using RecoveryActionTest::RecoveryActionTest;

    RecoveryActionAsyncTest(const RecoveryActionAsyncTest&) = delete;
    RecoveryActionAsyncTest& operator=(const RecoveryActionAsyncTest&) & = delete;

    MOCK_METHOD(ara::phm::PmrFuture<bool>, RecoveryHandlerAsync,
                (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision), (override));
};

using RecoveryProxy = xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;

template <std::size_t S>
ara::core::String toString(const ara::core::Array<std::uint8_t, S>& array)
{
    const char* data = reinterpret_cast<const char*>(array.data());
    auto arrSize = array.size();
    const auto it = std::find(array.begin(), array.end(), 0U);
    if (it != array.end())
    {
        arrSize = it - array.begin();
    }
    ara::core::String str(data, arrSize);
    return str;
}

/// @brief Manual comparison of ExecutionErrorEvent, as the class is lacking any equality operator
/// @param[in] actualErrorEvent The received ExecutionErrorEvent
/// @param[in] expectedExecutionError The expected value of ExecutionError
/// @param[in] expectedMetaModelIdentifier The expected metaModelIdentifier used when creating the FunctionGroup
/// @return True if both are equal, else false
bool Equal(const ara::exec::ExecutionErrorEvent& actualErrorEvent,
           const ara::exec::ExecutionError expectedExecutionError, const ara::core::String expectedMetaModelIdentifier)
{
    return (actualErrorEvent.executionError == expectedExecutionError) &&
           (actualErrorEvent.functionGroup.GetFunctionGroupNamePath() == expectedMetaModelIdentifier);
}

/// @brief Returns true if ara::core::Result has a value (i.e. does not contain an error)
/// Usage: ASSERT_THAT(recoveryAction1.GetGlobalSupervisionStatus(), HasValue());
/// @returns True if the Result type has a value, else false
MATCHER(HasValue, "")
{
    return arg.HasValue();
}

/// @brief Check if a service instance can be found
/// @param[in] specifier The instanceSpecifier for which to find service instances
/// @returns true if instance was found, else false
std::function<bool()> findServiceInstance(const ara::core::InstanceSpecifier& specifier)
{
    return [specifier]() -> bool
    {
        const auto result = RecoveryProxy::FindService(specifier);
        if (result)
        {
            return (result->size() == 1);
        }
        return false;
    };
}

/// @brief Check if the given notification has a proxy object
/// @param[in] f_notification_r
/// @return True if it has a proxy, else false
std::function<bool()> notificationHasProxy(const recovery::Notification& f_notification_r)
{
    return [&f_notification_r]() -> bool { return f_notification_r.hasProxy(); };
}

/// @brief Helper method for increasing robustness.
/// Checks periodically if the given predicate is true and returns if either the predicate is true or timeout occurs.
/// @param[in] predicate The predicate to continuously check
/// @param[in] timeoutMillis The maximum timeout in ms until which to abort
/// @param[in] stepMillis The sleep time between checks in ms
/// @return
bool wait_for(std::function<bool()> predicate, std::int32_t timeoutMillis = 1000, std::int32_t stepMillis = 100)
{
    const auto start = std::chrono::steady_clock::now();
    while (!predicate())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(stepMillis));
        const auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);
        if (elapsed.count() > timeoutMillis)
        {
            return false;
        }
    }
    return true;
}

class Recovery_SCT : public ::testing::Test
{
public:
    Recovery_SCT()
    {
    }

    void SetUp() override
    {
        // reset global flags
        ara::exec::s_mockFGCreationSuccessCondition = true;

        setupConfigs();

        EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_))
            .Times(AnyNumber())
            .WillRepeatedly(Return(1));
    }

    // clang-format off
    /// @page RecoveryCompTestConfig
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | Configuration element                    | Parameters                                                       | TestCase                                                                   |
    ///         +==========================================+==================================================================+============================================================================+
    ///         | _`NotificationConfig_mid_values`         | | configName: "SampleRecoveryNotificationMid"                    | | `Verify_Idle_to_Idle`_                                                   |
    ///         |                                          | | serviceInstanceSpecifierPath: "SamplePublisherExe/RootSwc/"    | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
    ///         |                                          | |   "Required_SamplePPortProto_COM"                              | | `Verify_Waiting_to_Timeout_to_Timeout_Elapsed`_                          |
    ///         |                                          | | functionGroupMetaModelIdentifier:                              | | `Verify_Sending_to_Timeout_RecoveryHandlerServiceUnavailable`_           |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | | `Verify_Sending_to_Waiting_to_Timeout_RecoveryHandlerIncorrectResponse`_ |
    ///         |                                          | | timeout: 2'000'000'000 nanoseconds                             |                                                                            |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | _`NotificationConfig_min_values`         | | configName: "SampleRecoveryNotificationMin"                    | | `VerifyRecovery_WithBoundaryTimeout`_                                    |
    ///         |                                          | | serviceInstanceSpecifierPath: "SamplePublisherExe/RootSwc/"    | |                                                                          |
    ///         |                                          | |   "Required_SamplePPortProto_COM"                              | |                                                                          |
    ///         |                                          | | functionGroupMetaModelIdentifier:                              | |                                                                          |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | |                                                                          |
    ///         |                                          | | timeout: 1 nanoseconds                                         |                                                                            |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | _`NotificationConfig_max_values`         | | configName: "SampleRecoveryNotificationMax"                    | | `VerifyRecovery_WithBoundaryTimeout`_                                    |
    ///         |                                          | | serviceInstanceSpecifierPath: "SamplePublisherExe/RootSwc/"    | |                                                                          |
    ///         |                                          | |   "Required_SamplePPortProto_COM"                              | |                                                                          |
    ///         |                                          | | functionGroupMetaModelIdentifier:                              | |                                                                          |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | |                                                                          |
    ///         |                                          | | timeout: 60'000'000'000 nanoseconds                            |                                                                            |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | _`SupervisionErrorInfoConfig_mid_values` | | failedProcessExecutionError: 100                               | | `Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`_  |
    ///         |                                          | | failedfunctionGroupMetaModelIdentifier:                        | | `Verify_Waiting_to_Timeout_to_Timeout_Elapsed`_                          |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | | `Verify_Sending_to_Timeout_RecoveryHandlerServiceUnavailable`_           |
    ///         |                                          | | failedSupervisionType: DeadlineSupervision                     | | `Verify_Sending_to_Waiting_to_Timeout_RecoveryHandlerIncorrectResponse`_ |
    ///         |                                          | |                                                                | | [...]                                                                    |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | _`SupervisionErrorInfoConfig_min_values` | | failedProcessExecutionError: 0                                 | | `VerifyRecovery_WithBoundaryTimeout`_                                    |
    ///         |                                          | | failedfunctionGroupMetaModelIdentifier:                        | |                                                                          |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | |                                                                          |
    ///         |                                          | | failedSupervisionType: AliveSupervision                        | |                                                                          |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///         | _`SupervisionErrorInfoConfig_max_values` | | failedProcessExecutionError: u32_max                           | | `VerifyRecovery_WithBoundaryTimeout`_                                    |
    ///         |                                          | | failedfunctionGroupMetaModelIdentifier:                        | |                                                                          |
    ///         |                                          | |   "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG"  | |                                                                          |
    ///         |                                          | | failedSupervisionType: LogicalSupervision                      | |                                                                          |
    ///         +------------------------------------------+------------------------------------------------------------------+----------------------------------------------------------------------------+
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    void setupConfigs()
    {
        // NotificationConfig: configName, serviceInstanceSpecifierPath, functionGroupMetaModelIdentifier, timeout
        notificationConfigs.insert(
            {"NotificationConfig_mid_values",
             {"SampleRecoveryNotificationMid", "SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM",
              "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG", 2000'000'000U}});
        notificationConfigs.insert(
            {"NotificationConfig_min_values",
             {"SampleRecoveryNotificationMin", "SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM",
              "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG", 1U}});
        notificationConfigs.insert(
            {"NotificationConfig_max_values",
             {"SampleRecoveryNotificationMax", "SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM",
              "/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG", 60'000'000'000U}});

        instanceSpecifierRecoveryAction_p =
            std::make_unique<ara::core::InstanceSpecifier>("SamplePublisherExe/RootSwc/SamplePPortProto");
        recoveryAction_p = std::make_unique<RecoveryActionAsyncTest>(*instanceSpecifierRecoveryAction_p);

        // SupervisionErrorInfo: failedProcessExecutionError, failedSupervisionType,
        // failedfunctionGroupMetaModelIdentifier
        supervisionErrorInfoConfigs.insert(
            {"SupervisionErrorInfoConfig_mid_values",
             {100U, static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision),
              toArray("/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG")}});
        supervisionErrorInfoConfigs.insert({"SupervisionErrorInfoConfig_min_values",
                                            {0U, static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision),
                                             toArray("/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG")}});
        supervisionErrorInfoConfigs.insert({"SupervisionErrorInfoConfig_max_values",
                                            {std::numeric_limits<uint32_t>::max(),
                                             static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision),
                                             toArray("/Vendor/SampleProduct/SampleModeDeclGroup/SampleMachineFG")}});
    }

    template <typename... Config>
    void ensureNotificationConfigExists(Config... f_config)
    {
        std::vector<std::string> configNames{f_config...};
        for (auto configName : configNames)
        {
            if (notificationConfigs.find(configName) == notificationConfigs.end())
            {
                throw std::invalid_argument("Config " + configName + " does not exist");
            }
        }
    }

    template <typename... Config>
    void ensureSupervisionErrorInfoConfigExists(Config... f_config)
    {
        std::vector<std::string> configNames{f_config...};
        for (auto configName : configNames)
        {
            if (supervisionErrorInfoConfigs.find(configName) == supervisionErrorInfoConfigs.end())
            {
                throw std::invalid_argument("Config " + configName + " does not exist");
            }
        }
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockTimeConversion_p));
    }

    ~Recovery_SCT()
    {
    }

    enum class ERecovery
    {
        correct_response,
        incorrect_response
    };

    enum class ERecoveryProxy
    {
        offer,
        no_offer
    };

    enum class ERecoveryCfg
    {
        minimum,
        maximum
    };

    void initializeRecovery(const std::string f_NotiCfgName, const std::string f_SupErrInfoCfgName)
    {
        // notification config is available
        if (f_NotiCfgName.length() > 0)
        {
            ensureNotificationConfigExists(f_NotiCfgName);
            recoveryNotification_p =
                std::make_unique<recovery::Notification>(notificationConfigs.find(f_NotiCfgName)->second);

            instanceSpecifierNotification_p = std::make_unique<ara::core::InstanceSpecifier>(
                notificationConfigs.find(f_NotiCfgName)->second.serviceInstanceSpecifierPath);

            EXPECT_EQ(recoveryNotification_p->isNotificationConfigAvailable, true);
            EXPECT_EQ(recoveryNotification_p->getConfigName(),
                      notificationConfigs.find(f_NotiCfgName)->second.configName);

            assessRecoveryState(recovery::Notification::State::kIdle);

            ASSERT_TRUE(recoveryNotification_p->initProxy());
            EXPECT_FALSE(recoveryNotification_p->hasProxy());
        }
        // notification config is not available
        else
        {
            recoveryNotification_p = std::make_unique<recovery::Notification>();

            EXPECT_EQ(recoveryNotification_p->isNotificationConfigAvailable, false);

            assessRecoveryState(recovery::Notification::State::kIdle);

            ASSERT_TRUE(recoveryNotification_p->initProxy());
            EXPECT_FALSE(recoveryNotification_p->hasProxy());
        }

        if (f_SupErrInfoCfgName.length() > 0)
        {
            ensureSupervisionErrorInfoConfigExists(f_SupErrInfoCfgName);
        }
    }

    void setProxy(ERecoveryProxy f_proxyControl)
    {
        if (f_proxyControl == ERecoveryProxy::offer)
        {
            ASSERT_THAT(recoveryAction_p->Offer(), HasValue());
            EXPECT_TRUE(wait_for(findServiceInstance(*instanceSpecifierNotification_p)));
            EXPECT_TRUE(wait_for(notificationHasProxy(*recoveryNotification_p)));
        }
        else if (f_proxyControl == ERecoveryProxy::no_offer)
        {
            EXPECT_FALSE(wait_for(findServiceInstance(*instanceSpecifierNotification_p)));
            EXPECT_FALSE(wait_for(notificationHasProxy(*recoveryNotification_p)));
        }
        else
        {
            // none
        }
    }

    void expectRecoveryHandlerAsyncCall(
        RecoveryActionAsyncTest& f_recoveryActionAsync_r,
        const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_supervisionErrorInfo_r,
        ERecovery f_responseType)
    {
        ara::phm::TypeOfSupervision expectedTypeOfSupervision =
            static_cast<ara::phm::TypeOfSupervision>(f_supervisionErrorInfo_r.failedSupervisionType);

        EXPECT_CALL(f_recoveryActionAsync_r, RecoveryHandlerAsync(_, expectedTypeOfSupervision))
            .WillOnce(::testing::Invoke(
                [&, f_responseType](const auto& receivedErrorEvent, const auto&) mutable -> ara::phm::PmrFuture<bool>
                {
                    const ara::exec::ExecutionError expectedExecutionError{
                        f_supervisionErrorInfo_r.failedProcessExecutionError};
                    const ara::core::String expectedFGMetaModelIdentifier =
                        toString(f_supervisionErrorInfo_r.failedfunctionGroupMetaModelIdentifier);

                    EXPECT_TRUE(Equal(receivedErrorEvent, expectedExecutionError, expectedFGMetaModelIdentifier))
                        << "Received ExecutionErrorEvent and expected event are different";
                    ara::phm::PmrPromise<bool> promise{std::allocator_arg, allocator};

                    // Execution of this thread blocks until the test code allows to continue
                    waitForUnblock();

                    promise.set_value(f_responseType == ERecovery::correct_response);
                    return promise.get_future();
                }));
    }

    /// @brief Make RecoveryHandlerAsync() thread block until `unblockRecoveryHandler()` is called
    void blockRecoveryHandler()
    {
        std::unique_lock<std::mutex> lock(recoverySyncMutex);
        shouldBlockRecoveryHandler = true;
    }

    /// @brief Unblock RecoveryHandlerAsync() thread
    void unblockRecoveryHandler()
    {
        std::unique_lock<std::mutex> lock(recoverySyncMutex);
        shouldBlockRecoveryHandler = false;
        condVariable.notify_all();
    }

    /// @brief Wait until `unblockRecoveryHandler()` is invoked
    void waitForUnblock()
    {
        std::unique_lock<std::mutex> lock(recoverySyncMutex);
        condVariable.wait(lock, [this] { return !shouldBlockRecoveryHandler; });
    }

    /// @brief Wait until RecoveryHandlerAsync() thread has finished
    void waitForRecoveryHandlerCompletion()
    {
        recoveryNotification_p->recoveryHandlerFutureOutput.wait_for(std::chrono::seconds(1));
    }

    void assessRecoveryState(recovery::Notification::State f_recoveryState)
    {
        EXPECT_EQ(recoveryNotification_p->currentState, f_recoveryState);
        EXPECT_EQ(recoveryNotification_p->isFinalTimeoutStateReached(),
                  (f_recoveryState == recovery::Notification::State::kTimeout));
    }

    std::map<std::string, recovery::NotificationConfig> notificationConfigs;
    std::map<std::string, xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo> supervisionErrorInfoConfigs;

    // Synchronization primitives btw. the test code and the RecoveryHandlerAsync code
    std::condition_variable condVariable;
    std::mutex recoverySyncMutex;
    bool shouldBlockRecoveryHandler{false};

    std::unique_ptr<recovery::Notification> recoveryNotification_p;
    std::unique_ptr<RecoveryActionAsyncTest> recoveryAction_p;
    std::unique_ptr<ara::core::InstanceSpecifier> instanceSpecifierRecoveryAction_p;
    std::unique_ptr<ara::core::InstanceSpecifier> instanceSpecifierNotification_p;

    useconds_t cycleTimeUs{10 * 1000};  // 10 ms
    ara::core::pmr::safe_memory_resource res{4096};
    ara::core::pmr::polymorphic_allocator<bool> allocator{&res};
    LogCheck logCheck;
};

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Idle_to_Idle`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///  Config   | Notification Config: `NotificationConfig_mid_values`_           |
///     1     | Construct recovery notification and recovery action.            | currentState = kIdle
///           | Initialize recovery successfully.                               | currentState = kIdle
///     2     | Offer proxy service.                                            | currentState = kIdle
///     3     | Call cyclicTrigger function                                     | currentState = kIdle
///     4     | Call cyclicTrigger function                                     | currentState = kIdle
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Idle_to_Idle)
{
    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("NotificationConfig_mid_values", "");

    assessRecoveryState(recovery::Notification::State::kIdle);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    setProxy(ERecoveryProxy::offer);

    assessRecoveryState(recovery::Notification::State::kIdle);

    // 3
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    recoveryNotification_p->cyclicTrigger();

    assessRecoveryState(recovery::Notification::State::kIdle);

    // 4
    timers::mockReturnValueGetMonotonicSystemClock = 40'000'000U;
    recoveryNotification_p->cyclicTrigger();

    assessRecoveryState(recovery::Notification::State::kIdle);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Proxy_initialization_fails_for_invalid_Instance_Specifier`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup1  | Create Notification with invalid InstanceSpecifier format       |
///           | "/my/invalid/instanceSpecifier"                                 |
///     1     | Call initProxy()                                                | False is returned, due to failed
///           |                                                                 | instanceSpecifier creation
///   Setup2  | Create Notification with invalid InstanceSpecifier              |
///           | (valid format, but not defined in com config)                   |
///           | "SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM123"   |
///     2     | Call initProxy()                                                | False is returned, due to failed
///           |                                                                 | StartFindService call
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Init_fails_for_invalid_Instance_Specifier)
{
    {
        recovery::NotificationConfig config{"configName", "/my/invalid/instanceSpecifier",
                                            "functionGroupMetaModelIdentifier", 1000U /*timeout*/};
        recovery::Notification notification{config};
        logCheck.capture();
        ASSERT_FALSE(notification.initProxy());
        logCheck.expectLogs(__LINE__, {{"Could not construct InstanceSpecifier"}}, true /*permissive*/);
    }
    {
        recovery::NotificationConfig config{"configName", "SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM123",
                                            "functionGroupMetaModelIdentifier", 1000U /*timeout*/};
        recovery::Notification notification{config};
        logCheck.capture();
        ASSERT_FALSE(notification.initProxy());
        logCheck.expectNoMatch(__LINE__, {"Could not construct InstanceSpecifier"});
    }
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Idle_to_Timeout_NoNotificationConfig`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config: empty
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_
///           | Initialize recovery successfully. Offer Proxy service.
///     1     | Call cyclicTrigger function.                                    | currentState = kIdle
///     2     | Call send() with SupervisionErrorInfo.                          |
///           | Call cyclicTrigger function.                                    | currentState = kTimeout
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Idle_to_Timeout_NoNotificationConfig)
{
    // Setup
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("", "SupervisionErrorInfoConfig_mid_values");

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    recoveryNotification_p->cyclicTrigger();

    assessRecoveryState(recovery::Notification::State::kIdle);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    logCheck.capture();
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second);
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"Final timeout state reached"}});

    assessRecoveryState(recovery::Notification::State::kTimeout);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config: `NotificationConfig_mid_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_  |
///           | Initialize recovery successfully. Offer Proxy service.          | currentState = kIdle
///     1     | Call send() with SupervisionErrorInfo                           | SupervisionErrorInfo is read.
///           |                                                                 | currentState = kSending
///     2     | Simulate recovery response which will be ready after 2 cycles.  | RecoveryHandlerAsync() is invoked.
///           | Call cyclicTrigger function.                                    | currentState = kWaitingForResponse
///     3     | Call cyclicTrigger function.                                    | currentState = kWaitingForResponse
///     4     | Call cyclicTrigger function.                                    | Final Timeout state is not reached.
///           |                                                                 | Correct response is received.
///           |                                                                 | currentState = kIdle
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Idle_to_Sending_to_Waiting_to_Waiting_to_Idle_CorrectResponse)
{
    // Setup
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("NotificationConfig_mid_values", "SupervisionErrorInfoConfig_mid_values");
    setProxy(ERecoveryProxy::offer);

    assessRecoveryState(recovery::Notification::State::kIdle);

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second);

    assessRecoveryState(recovery::Notification::State::kSending);

    // 2
    expectRecoveryHandlerAsyncCall(*recoveryAction_p,
                                   supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second,
                                   ERecovery::correct_response);

    blockRecoveryHandler();
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"RecoveryHandler invoked"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kWaitingForResponse);

    // 3
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    recoveryNotification_p->cyclicTrigger();

    assessRecoveryState(recovery::Notification::State::kWaitingForResponse);

    // 4
    unblockRecoveryHandler();
    waitForRecoveryHandlerCompletion();
    timers::mockReturnValueGetMonotonicSystemClock = 40'000'000U;
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLog(__LINE__, {{"Correct response received"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kIdle);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Waiting_to_Timeout_to_Timeout_Elapsed`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config: `NotificationConfig_mid_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_  |
///           | Initialize recovery successfully. Offer Proxy service.          |
///     1     | Call send() with SupervisionErrorInfo.                          |
///           | Simulate recovery response which will be ready after            | RecoveryHandlerAsync() is invoked.
///           | configured timeout (2s). Call cyclicTrigger function.           | currentState = kWaitingForResponse
///     2     | Call cyclicTrigger function after long delay (>2s).             | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
///     3     | Call cyclicTrigger function.                                    | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Waiting_to_Timeout_to_Timeout_Elapsed)
{
    // Setup
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("NotificationConfig_mid_values", "SupervisionErrorInfoConfig_mid_values");
    setProxy(ERecoveryProxy::offer);

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second);

    expectRecoveryHandlerAsyncCall(*recoveryAction_p,
                                   supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second,
                                   ERecovery::correct_response);
    blockRecoveryHandler();
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();  // staring timestamp: 20'000'000, elapsed time = 0, no error
    logCheck.expectLogs(__LINE__, {{"RecoveryHandler invoked"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kWaitingForResponse);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    recoveryNotification_p->cyclicTrigger();  // elapsed time = 10'000'000, no error

    timers::mockReturnValueGetMonotonicSystemClock = 2'021'000'000U;
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();  // elapsed time = 2'001'000'000 (>2s), timeout error
    logCheck.expectLogs(__LINE__, {{"Timeout occurred"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kTimeout);

    // 3
    unblockRecoveryHandler();
    timers::mockReturnValueGetMonotonicSystemClock = 2'022'000'000U;
    recoveryNotification_p->cyclicTrigger();

    assessRecoveryState(recovery::Notification::State::kTimeout);
    waitForRecoveryHandlerCompletion();
}

class Recovery_ParameterizedTimeout
    : public ::testing::WithParamInterface<
          std::tuple<std::string, Recovery_SCT::ERecoveryCfg, timers::NanoSecondType, timers::NanoSecondType>>,
      public Recovery_SCT
{
};

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecovery_WithBoundaryTimeout`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///    1.1    | Minimum test:                                                   |
///           | Notification Config: `NotificationConfig_min_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_min_values`_  |
///           | Initialize recovery successfully. Offer Proxy service.          |
///    1.1    | Call send() with SupervisionErrorInfo.                          | currentState = kSending
///    1.2    | Simulate recovery response which will be ready after configured | RecoveryHandlerAsync() is invoked.
///           | timeout (1 ns). Call cyclicTrigger function.                    | currentState = kWaitingForResponse
///    1.3    | Call cyclicTrigger function after delay (1 ns).                 | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
///    2.1    | Maximum test:                                                   |
///           | Notification Config: `NotificationConfig_max_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_max_values`_  |
///           | Initialize recovery successfully. Offer Proxy service.          |
///    2.2    | Call send() with SupervisionErrorInfo.                          | currentState = kSending
///    2.3    | Simulate recovery response which will be ready after configured | RecoveryHandlerAsync() is invoked.
///           | timeout (60 s). Call cyclicTrigger function.                    | currentState = kWaitingForResponse
///    2.4    | Call cyclicTrigger function after delay (60 s).                 | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_P(Recovery_ParameterizedTimeout, VerifyRecovery_WithBoundaryTimeout)
{
    // x.1
    ERecoveryCfg typeCfg = std::get<1>(GetParam());
    std::string notificationCfg;
    std::string supervisionErrorInfo;
    if (typeCfg == ERecoveryCfg::minimum)
    {
        notificationCfg = "NotificationConfig_min_values";
        supervisionErrorInfo = "SupervisionErrorInfoConfig_min_values";
    }
    else if (typeCfg == ERecoveryCfg::maximum)
    {
        notificationCfg = "NotificationConfig_max_values";
        supervisionErrorInfo = "SupervisionErrorInfoConfig_max_values";
    }
    else
    {
        // none
    }
    timers::NanoSecondType sendTimestamp{std::get<2>(GetParam())};
    timers::NanoSecondType evaluateTimestamp{std::get<3>(GetParam())};

    timers::mockReturnValueGetMonotonicSystemClock = 1U;
    initializeRecovery(notificationCfg, supervisionErrorInfo);
    setProxy(ERecoveryProxy::offer);

    // x.2
    timers::mockReturnValueGetMonotonicSystemClock = sendTimestamp;
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find(supervisionErrorInfo)->second);

    assessRecoveryState(recovery::Notification::State::kSending);

    // x.3
    blockRecoveryHandler();
    expectRecoveryHandlerAsyncCall(*recoveryAction_p, supervisionErrorInfoConfigs.find(supervisionErrorInfo)->second,
                                   ERecovery::correct_response);

    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"RecoveryHandler invoked"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kWaitingForResponse);

    // x.4
    timers::mockReturnValueGetMonotonicSystemClock = evaluateTimestamp;
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"Timeout occurred"}}, true /*permissive*/);
    assessRecoveryState(recovery::Notification::State::kTimeout);

    unblockRecoveryHandler();
    waitForRecoveryHandlerCompletion();
}

INSTANTIATE_TEST_SUITE_P(RecoveryBoundaryTests, Recovery_ParameterizedTimeout,
                         ::testing::Values(std::make_tuple(
                                               /*testname*/ "MinTimeout",
                                               /*config*/ Recovery_SCT::ERecoveryCfg::minimum,
                                               /*send*/ 20'000'000U,
                                               /*evaluate*/ 20'000'002U),
                                           std::make_tuple(
                                               /*testname*/ "MaxTimeout",
                                               /*config*/ Recovery_SCT::ERecoveryCfg::maximum,
                                               /*send*/ 1U,
                                               /*evaluate*/ 60'000'000'002U)),
                         [](const testing::TestParamInfo<Recovery_ParameterizedTimeout::ParamType>& info)
                         { return std::get<0>(info.param); });

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Sending_to_Timeout_RecoveryHandlerServiceUnavailable`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config: `NotificationConfig_mid_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_  |
///           | Initialize recovery successfully. Proxy service is not offered. |
///     1     | Call send() with SupervisionErrorInfo.                          | SupervisionErrorInfo is read.
///           |                                                                 | currentState = kSending
///     2     | Call cyclicTrigger function.                                    | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Sending_to_Timeout_RecoveryHandlerServiceUnavailable)
{
    // Setup
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("NotificationConfig_mid_values", "SupervisionErrorInfoConfig_mid_values");

    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    setProxy(ERecoveryProxy::no_offer);

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second);

    assessRecoveryState(recovery::Notification::State::kSending);

    // 2
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLog(__LINE__, {"service is not available"}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kTimeout);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Verify_Sending_to_Waiting_to_Timeout_RecoveryHandlerIncorrectResponse`
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config: `NotificationConfig_mid_values`_           |
///           | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_  |
///           | Initialize recovery successfully. Offer Proxy service.          |
///     1     | Call send() with SupervisionErrorInfo                           | SupervisionErrorInfo is read.
///           |                                                                 | currentState = kSending
///     2     | Simulate incorrect recovery response which will be ready after  | RecoveryHandlerAsync() is invoked.
///           | one cycle. Call cyclicTrigger function.                         | currentState = kWaitingForResponse
///     3     | Call cyclicTrigger function.                                    | Final Timeout state is reached.
///           |                                                                 | currentState = kTimeout
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, Verify_Sending_to_Waiting_to_Timeout_RecoveryHandlerIncorrectResponse)
{
    // Setup
    timers::mockReturnValueGetMonotonicSystemClock = 10'000'000U;
    initializeRecovery("NotificationConfig_mid_values", "SupervisionErrorInfoConfig_mid_values");
    setProxy(ERecoveryProxy::offer);

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 20'000'000U;
    recoveryNotification_p->send(supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second);

    assessRecoveryState(recovery::Notification::State::kSending);

    // 2
    expectRecoveryHandlerAsyncCall(*recoveryAction_p,
                                   supervisionErrorInfoConfigs.find("SupervisionErrorInfoConfig_mid_values")->second,
                                   ERecovery::incorrect_response);

    blockRecoveryHandler();
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"RecoveryHandler invoked"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kWaitingForResponse);

    // 3
    unblockRecoveryHandler();
    waitForRecoveryHandlerCompletion();
    timers::mockReturnValueGetMonotonicSystemClock = 30'000'000U;
    logCheck.capture();
    recoveryNotification_p->cyclicTrigger();
    logCheck.expectLogs(__LINE__, {{"Incorrect response received"}}, true /*permissive*/);

    assessRecoveryState(recovery::Notification::State::kTimeout);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    // Initialization required for ara::com usage
    ara::core::Initialize();

    int result = RUN_ALL_TESTS();

    // Deinitialization for ara::com usage
    ara::core::Deinitialize();

    delete timers::s_mockTimeConversion_p;

    return result;
}
