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

// gtest, gmock need to be included before redefining private to public.
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define private public
#include "bosch/vrte/saf/recovery/Notification.hpp"
#undef private

#include <ara/core/core_error_domain.h>
#include <ara/core/promise.h>

#include "MockFunctionGroup.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockRecoveryProxyWrapper.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "helper/string_conversion.hpp"

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace ara::phm;
using namespace bosch::vrte::saf;

namespace tests
{
namespace unittests
{
// clang-format off
/// @brief Unit Test of Notification class
///
/// @page NotificationUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Notification_UT
///     :id: TS_UT_RECOVERY-NOTIFICATION
///     :status: accepted
///     :tests: SC_ARA_PHM_RECOVERY-NOTIFICATION,
///             SC_BOSCH_VRTE_SAF_RECOVERY
///     :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_SWS_PHM_00101,
///         test_SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of namespace recovery::Notification class.
///         It validates the following sequence diagrams:
///
///             - :ref:`recovery-seq-asyn`
///             - :ref:`recovery-notification-send`
///             - :ref:`recovery-notification-cyclic`
///
///     **Test Design**
///
///         Google test with mocked interfaces for RecoveryActionImpl, RecoveryProxyWrapper
///         and FunctionGroup classes.
///
///     **Test Method Rationales**
///
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | Configuration value              | Test Method     | Details                                    | Configuration reference                                                                   |
///        +==================================+=================+============================================+===========================================================================================+
///        | configName                       | Interface       | | - Valid name                             | | `midValues`_                                                                            |
///        |                                  |                 | | - Invalid: [nullptr]                     | | Case covered by tooling, mandatory DSL value                                            |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | serviceInstanceSpecifierPath     | Interface       | | - Valid: [exec_name/root_sw_component/   | | `midValues`_                                                                            |
///        |                                  |                 |     (composition)/port_prototype]          |                                                                                           |
///        |                                  |                 | | - Invalid: [(e.g. partial) nullptr]      | | Case covered by tooling, mandatory DSL value(s)                                         |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | functionGroupMetaModelIdentifier | Interface       | | - Valid Function Group autosar path      | | `midValues`_                                                                            |
///        |                                  |                 | | - Invalid: [deviation from above]        | | Case covered by tooling, mandatory DSL value                                            |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///        | timeout                          | Interface,      | | - Valid                                  | |                                                                                         |
///        |                                  | Boundary        | |   - (min) 1ns                            | | `minValues`_                                                                            |
///        |                                  |                 | |   - (mid) 2sec                           | | `midValues`_                                                                            |
///        |                                  |                 | |   - (max) 60sec                          | | `maxValues`_                                                                            |
///        |                                  |                 | | - Invalid:  [<1ns or >60sec]             | | Case covered by tooling :need:`CONSTR_SAF_RECOVERY_NOTIFICATION_TIMEOUT_TOLERANCE`      |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------------------------+
///
///
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | Interface                     | Test Method     | Details                                    | Test case reference                                                              |
///        +===============================+=================+============================================+==================================================================================+
///        | | Constructor                 | Equivalence,    | | - Success:                               | |                                                                                |
///        | | Notification() (default)    | Fault Injection,| |   - Construct without config             | | `WithoutConfig_Idle_to_Idle`_                                                  |
///        | | Notification(config)        | Interface       | |   - Construct with config                | | `WithConfig_Idle_to_Idle`_                                                     |
///        |                               |                 | | - Error: Pass through of exception       | | `Notification_ExceptionSpecifier`_                                             |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | initProxy()                   | Equivalence,    | | - Success: StartFindService              | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               | Fault Injection,| | - Error:                                 | |                                                                                |
///        |                               | Interface       | |   - StartFindService fails               | | `WithConfig_Sending_to_Timeout_NoProxyAvailable`_                              |
///        |                               |                 | |   - Pass through of exception            | | `Notification_ExceptionSpecifier`_                                             |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | send()                        | Equivalence,    | | - Set Sending state (with config)        | |                                                                                |
///        |                               | Boundary,       | |   - Min values                           | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               | Interface       | |   - Mid values                           | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               |                 | |   - Max values                           | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               |                 | | - Set Timeout state (without config)     | | `WithoutConfig_Idle_to_Timeout`_                                               |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | cyclicTrigger()               | Equivalence,    | | - State Sending                          | |                                                                                |
///        |                               | Fault Injection,| |   - Service available send recovery      | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               | Boundary,       | |   - Error: Service not available         | | `WithConfig_Sending_to_Timeout_NoProxyAvailable`_                              |
///        |                               | Interface       | | - State Waiting for response             | |                                                                                |
///        |                               |                 | |   - Error: Future invalid state          | | `WithConfig_SendingWaiting_to_Timeout_InvalidFuture`_                          |
///        |                               |                 | |   - Future ready in time (min, max)      | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        |                               |                 | |   - Future not ready (time < timeout)    | | `WithConfig_Waiting_to_Waiting_NotReadyNoTimeout`_                             |
///        |                               |                 | |   - Error: timeout occurred (min, max)   | | `WithConfig_Waiting_to_Timeout_NotReadyInTime`_                                |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | isFinalTimeoutStateReached()  | Interface       | | - State Timeout                          | | `WithConfig_Waiting_to_Timeout_NotReadyInTime`_                                |
///        |                               |                 | | - State not Timeout                      | | `WithConfig_Waiting_to_Idle_ResponseInTime`_                                   |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | getConfigName()               | Equivalence,    | | - Without config                         | | `WithoutConfig_Idle_to_Idle`_                                                  |
///        |                               | Interface       | | - With config                            | | `WithConfig_Idle_to_Idle`_                                                     |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | hasProxy()                    | Equivalence,    | | - Proxy available                        | | `WithConfig_Idle_to_Idle`_                                                     |
///        |                               | Interface       | | - Proxy not available                    | | `WithoutConfig_Idle_to_Idle`_                                                  |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///
///        .. uml:: ref-recovery-states.puml
///
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | State       | Input              | Action                              | Target State | TestCase                                                              |
///        +=============+====================+=====================================+==============+=======================================================================+
///        | Idle        | initProxy()        | With config: Initiate find service  | Idle         | `WithConfig_Idle_to_Idle`_                                            |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Without config: Ignore              | Idle         | `WithoutConfig_Idle_to_Idle`_                                         |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | send()             | With config: Capture information    | Sending      | `WithConfig_Idle_to_Sending`_                                         |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Without config: Set timeout state   | Timeout      | `WithoutConfig_Idle_to_Timeout`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | cyclicTrigger()    | None                                | Idle         | | `WithConfig_Idle_to_Idle`_                                          |
///        |             |                    |                                     |              | | `WithoutConfig_Idle_to_Idle`_                                       |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | Sending     | initProxy()        | None                                | Sending      | `WithConfig_Sending_to_Sending`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | send()             | None                                | Sending      | `WithConfig_Sending_to_Sending`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | cyclicTrigger()    | Service available: Send recovery    | Waiting      | `WithConfig_Sending_to_Waiting`_                                      |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Service not available: Set timeout  | Timeout      | `WithConfig_Sending_to_Timeout_NoProxyAvailable`_                     |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | Waiting     | initProxy()        | None                                | Waiting      | `WithConfig_Waiting_to_Waiting`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | send()             | None                                | Waiting      | `WithConfig_Waiting_to_Waiting`_                                      |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | cyclicTrigger()    | Future invalid                      | Timeout      | `WithConfig_SendingWaiting_to_Timeout_InvalidFuture`_                 |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Future ready in time and correct    | Idle         | `WithConfig_Waiting_to_Idle_ResponseInTime`_                          |
///        |             |                    | response (true)                     |              |                                                                       |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Future ready in time and incorrect  | Timeout      | `WithConfig_Waiting_to_Timeout_ResponseFalse`_                        |
///        |             |                    | response (false)                    |              |                                                                       |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Future ready in time and incorrect  | Timeout      | `WithConfig_Waiting_to_Timeout_ResponseError`_                        |
///        |             |                    | response (error)                    |              |                                                                       |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Future not ready in time            | Timeout      | `WithConfig_Waiting_to_Timeout_NotReadyInTime`_                       |
///        |             |                    +-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             |                    | Future not ready, no timeout        | Waiting      | `WithConfig_Waiting_to_Waiting_NotReadyNoTimeout`_                    |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        | Timeout     | initProxy()        | None                                | Timeout      | | `WithConfig_Timeout_to_Timeout`_                                    |
///        |             |                    |                                     |              | | `WithoutConfig_Timeout_to_Timeout`_                                 |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | send()             | None                                | Timeout      | | `WithConfig_Timeout_to_Timeout`_                                    |
///        |             |                    |                                     |              | | `WithoutConfig_Timeout_to_Timeout`_                                 |
///        |             +--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///        |             | cyclicTrigger()    | None                                | Timeout      | | `WithConfig_Timeout_to_Timeout`_                                    |
///        |             |                    |                                     |              | | `WithoutConfig_Timeout_to_Timeout`_                                 |
///        +-------------+--------------------+-------------------------------------+--------------+-----------------------------------------------------------------------+
///
///
///     **Test configurations**
///
///     .. doxygenpage:: NotificationUnitTestConfig
///        :project: Platform_Health_Management
///
///
///     **Test cases**
///
///     .. doxygenpage:: NotificationUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
using test::LogCheck;

class Notification_UT : public ::testing::Test
{
protected:
    Notification_UT()
    {
        // start_config_min_values
        recovery::NotificationConfig minValues;
        minValues.configName = "minValues";
        minValues.serviceInstanceSpecifierPath = "executable/RootSwComponent/PortPrototype";
        minValues.functionGroupMetaModelIdentifier = "ArPackage/ModeDeclarationGroup/ModeDeclarationMin";
        minValues.timeout = 1UL;  // 1 ns
        // end_config_min_values

        // start_config_mid_values
        recovery::NotificationConfig midValues;
        midValues.configName = "midValues";
        midValues.serviceInstanceSpecifierPath = "executable/RootSwComponent/Composition/PortPrototype";
        midValues.functionGroupMetaModelIdentifier = "ArPackage/ArPackage/ModeDeclarationGroup/ModeDeclarationMid";
        midValues.timeout = 2000 * 1000 * 1000UL;  // 2 sec
        // end_config_mid_values

        // start_config_max_values
        recovery::NotificationConfig maxValues;
        maxValues.configName = "maxValues";
        maxValues.serviceInstanceSpecifierPath = "executable/RootSwComponent/Composition/PortPrototype";
        maxValues.functionGroupMetaModelIdentifier = "ArPackage/ArPackage/ModeDeclarationGroup/ModeDeclarationMax";
        maxValues.timeout = 60 * 1000 * 1000 * 1000UL;  // 60 sec
        // end_config_max_values

        configs.insert(std::make_pair("minValues", minValues));
        configs.insert(std::make_pair("midValues", midValues));
        configs.insert(std::make_pair("maxValues", maxValues));

        // start_error_min_values
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo minErrorInfo{};
        // failedFunctionGroupMetaModelIdentifier is taken from the Notification config
        minErrorInfo.failedProcessExecutionError = 0;
        minErrorInfo.failedSupervisionType = static_cast<uint32_t>(TypeOfSupervision::AliveSupervision);  // enum 0
        // end_error_min_values

        // start_error_mid_values
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo midErrorInfo{};
        // failedFunctionGroupMetaModelIdentifier is taken from the Notification config
        midErrorInfo.failedProcessExecutionError = 42000U;
        midErrorInfo.failedSupervisionType = static_cast<uint32_t>(TypeOfSupervision::DeadlineSupervision);  // enum 1
        // end_error_mid_values

        // start_error_max_values
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo maxErrorInfo{};
        // failedFunctionGroupMetaModelIdentifier is taken from the Notification config
        maxErrorInfo.failedProcessExecutionError = UINT32_MAX;
        maxErrorInfo.failedSupervisionType = static_cast<uint32_t>(TypeOfSupervision::LogicalSupervision);  // enum 2
        // end_error_max_values

        errors.insert(std::make_pair("minErrorInfo", minErrorInfo));
        errors.insert(std::make_pair("midErrorInfo", midErrorInfo));
        errors.insert(std::make_pair("maxErrorInfo", maxErrorInfo));
    }

    void SetUp() override
    {
        ON_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillByDefault(Return(true));
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(recovery::s_mockRecoveryProxyWrapper_p));
    }
    ~Notification_UT()
    {
    }

    recovery::NotificationConfig& getConfig(const std::string& configName)
    {
        auto it = configs.find(configName);
        if (it != configs.end())
        {
            return it->second;
        }
        throw std::invalid_argument("Config " + configName + " does not exist");
    }

    xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& getError(const std::string& errorName)
    {
        auto it = errors.find(errorName);
        if (it != errors.end())
        {
            return it->second;
        }
        throw std::invalid_argument("Error " + errorName + " does not exist");
    }

    recovery::Notification createNotificationInState(recovery::Notification::State state, std::string configName,
                                                     std::string errorInfoName)
    {
        recovery::Notification recoveryNotification(getConfig(configName));
        EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1);
        EXPECT_EQ(recoveryNotification.initProxy(), true);
        EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);

        if (state == recovery::Notification::State::kSending)
        {
            recoveryNotification.send(getError(errorInfoName));
            EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);
        }
        if (state == recovery::Notification::State::kWaitingForResponse ||
            state == recovery::Notification::State::kTimeout)
        {
            throw std::invalid_argument("Please use createNotificationInState with response parameter");
        }

        return recoveryNotification;
    }

    recovery::Notification createNotificationInState(
        recovery::Notification::State state, std::string configName, std::string errorInfoName,
        ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>& response)
    {
        if (state == recovery::Notification::State::kIdle || state == recovery::Notification::State::kSending)
        {
            throw std::invalid_argument("Please use createNotificationInState without response parameter");
        }

        recovery::Notification recoveryNotification{
            createNotificationInState(recovery::Notification::State::kSending, configName, errorInfoName)};
        if (state == recovery::Notification::State::kWaitingForResponse ||
            state == recovery::Notification::State::kTimeout)
        {
            EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(1).WillOnce(Return(true));
            EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_))
                .Times(1)
                .WillOnce(
                    [&](const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_executionErrorInfo_r)
                    {
                        // MetaModelIdentifier is taken from the config
                        std::string receivedMetaModelIdentifier =
                            (const char*)&f_executionErrorInfo_r.failedfunctionGroupMetaModelIdentifier[0];
                        EXPECT_STREQ(receivedMetaModelIdentifier.c_str(),
                                     getConfig(configName).functionGroupMetaModelIdentifier.c_str());
                        // failedProcessExecutionError and failedSupervisionType is taken from the errorInfo
                        EXPECT_THAT(f_executionErrorInfo_r.failedProcessExecutionError,
                                    Eq(getError(errorInfoName).failedProcessExecutionError));
                        EXPECT_THAT(f_executionErrorInfo_r.failedSupervisionType,
                                    Eq(getError(errorInfoName).failedSupervisionType));
                        return response.get_future();
                    });
            recoveryNotification.cyclicTrigger();
            EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kWaitingForResponse);
        }
        if (state == recovery::Notification::State::kTimeout)
        {
            timers::mockReturnValueGetMonotonicSystemClock += getConfig(configName).timeout + 1;
            recoveryNotification.cyclicTrigger();
            EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
        }

        return recoveryNotification;
    }

    std::map<std::string, recovery::NotificationConfig> configs{};
    std::map<std::string, xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo> errors{};
    LogCheck logCheck;
};

// Adding of config needs to be below the first appearance of the key words
/// @page NotificationUnitTestConfig
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     _`minValues`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_config_min_values
///        :end-before: end_config_min_values
///
///     _`midValues`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_config_mid_values
///        :end-before: end_config_mid_values
///
///
///     _`maxValues`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_config_max_values
///        :end-before: end_config_max_values
///
///     **Recovery Error Information**
///
///     _`minError`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_error_min_values
///        :end-before: end_error_min_values
///
///     _`midError`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_error_mid_values
///        :end-before: end_error_mid_values
///
///     _`maxError`
///
///     .. literalinclude:: ../Notification/Notification_UT.cpp
///        :language: cpp
///        :start-after: start_error_max_values
///        :end-before: end_error_max_values
///
/// @endverbatim
/// @}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Notification_ExceptionSpecifier`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///    1      Check noexcept specification for Notification()               false
///    2      Check noexcept specification for initProxy()                  false
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(Notification_UT, VerifyExceptionSpecifier)
{
    static_assert(std::is_nothrow_constructible<recovery::Notification>::value == false,
                  "recovery::Notification constructor is not noexcept(false)");
    recovery::Notification notification;
    EXPECT_EQ(noexcept(notification.initProxy()), false);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithoutConfig_Idle_to_Idle`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: No config           | State is Idle
///     2     | Call hasProxy()                              | returns false (No side effect)
///     3     | Call getConfigName()                         | returns ""
///     4     | Call initProxy()                             | returns true (No side effect)
///           |                                              | State remains in Idle
///     5     | Call hasProxy()                              | returns false (No side effect)
///           |                                              | State remains in Idle
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithoutConfig_Idle_to_Idle)
{
    recovery::Notification recoveryNotification;
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
    EXPECT_EQ(recoveryNotification.hasProxy(), false);
    EXPECT_EQ(recoveryNotification.getConfigName(), "");

    EXPECT_EQ(recoveryNotification.initProxy(), true);
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
    EXPECT_EQ(recoveryNotification.hasProxy(), false);

    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithoutConfig_Idle_to_Timeout`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: No config           | State is Idle
///     2     | Call isFinalTimeoutStateReached()            | returns false
///     3     | Call send() with `midError`_                 | State switches to Timeout
///     4     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithoutConfig_Idle_to_Timeout)
{
    recovery::Notification recoveryNotification;
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithoutConfig_Timeout_to_Timeout`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: No config           | State is Timeout
///           | switch to Timeout state                      |
///     2     | Call initProxy()                             | returns true (No side effect)
///           |                                              | State remains in Timeout
///     3     | Call send() with `midError`_                 | State remains in Timeout
///     4     | Call cyclicTrigger()                         | State remains in Timeout
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithoutConfig_Timeout_to_Timeout)
{
    recovery::Notification recoveryNotification;
    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);

    EXPECT_EQ(recoveryNotification.initProxy(), true);
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);

    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Idle_to_Idle`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Idle
///     2     | Call getConfigName()                         | returns "midValues"
///     3     | Call hasProxy()                              | returns false
///           |   With RecoveryProxyWrapper not available    |
///     4     | Call initProxy()                             | returns true
///           |   With RecoveryProxyWrapper init success     | State remains in Idle
///     5     | Call hasProxy()                              | returns true
///           |   With RecoveryProxyWrapper available        |
///     6     | Call cyclicTrigger()                         | State remains in Idle
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Idle_to_Idle)
{
    recovery::Notification recoveryNotification(getConfig("midValues"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
    EXPECT_EQ(recoveryNotification.getConfigName(), getConfig("midValues").configName);

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(1).WillOnce(Return(false));
    EXPECT_EQ(recoveryNotification.hasProxy(), false);

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1);
    EXPECT_EQ(recoveryNotification.initProxy(), true);
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(1).WillOnce(Return(true));
    EXPECT_EQ(recoveryNotification.hasProxy(), true);

    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Idle_to_Sending`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Idle
///           |    successfully initialized                  |
///     2     | Call send() with `midError`_                 | State switches to Sending
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Idle_to_Sending)
{
    recovery::Notification recoveryNotification{
        createNotificationInState(recovery::Notification::State::kIdle, "midValues", "midErrorInfo")};

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Sending_to_Sending`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Sending
///           |    transition to state Sending               |
///     2     | Call initProxy()                             | returns true
///           |   With RecoveryProxyWrapper init success     | State remains in Sending
///     3     | Call send() with `midError`_                 | State remains in Sending
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Sending_to_Sending)
{
    recovery::Notification recoveryNotification{
        createNotificationInState(recovery::Notification::State::kSending, "midValues", "midErrorInfo")};

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1);
    EXPECT_EQ(recoveryNotification.initProxy(), true);
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Sending_to_Waiting`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Sending
///           |    transition to state Sending               |
///     2     | Call cyclicTrigger() with:                   | RecoveryHandler is invoked
///           |   - clock 100ms                              | State switches to Waiting
///           |   - No reply from RecoveryHandler            |
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Sending_to_Waiting)
{
    recovery::Notification recoveryNotification{
        createNotificationInState(recovery::Notification::State::kSending, "midValues", "midErrorInfo")};

    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_))
        .Times(1)
        .WillOnce([&]() { return response.get_future(); });

    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kWaitingForResponse);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Idle_ResponseInTime`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///   Config  | Repeat the following test steps with the     |
///           | following configurations:                    |
///           |   - `minValues`_                             |
///           |   - `midValues`_                             |
///           |   - `maxValues`_                             |
///   Error   | For each configuration repeate the following |
///           |  test steps with the following errors:       |
///           |   - `minError`_                              |
///           |   - `midError`_                              |
///           |   - `maxError`_                              |
///     1     | Setup Notification with: <Config>            | State is Waiting
///           |   - transition to state Waiting with <Error> |
///           |   - clock 100ms                              |
///     2     | Call cyclicTrigger() with:                   | RecoveryHandler is invoked
///           |   - clock + configured timeout               | State switches to Idle
///           |   - Reply from RecoveryHandler: true         |
///     3     | Call isFinalTimeoutStateReached()            | returns false
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
class Notification_UT_paramConfigName : public ::testing::WithParamInterface<std::tuple<std::string, std::string>>,
                                        public Notification_UT
{
};

TEST_P(Notification_UT_paramConfigName, WithConfig_Waiting_to_Idle_ResponseInTime)
{
    std::string configName{std::get<0>(GetParam())};
    std::string errorInfoName{std::get<1>(GetParam())};

    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, configName, errorInfoName, response)};

    response.set_value({true});
    timers::mockReturnValueGetMonotonicSystemClock += getConfig(configName).timeout - 1;
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);
}

INSTANTIATE_TEST_SUITE_P(Boundary, Notification_UT_paramConfigName,
                         testing::Combine(testing::Values("minValues", "midValues", "maxValues"),            // Configs
                                          testing::Values("minErrorInfo", "midErrorInfo", "maxErrorInfo")),  // Errors
                         [](const ::testing::TestParamInfo<Notification_UT_paramConfigName::ParamType>& info)
                         {
                             std::string name{std::get<0>(info.param)};
                             name += "_";
                             name += std::get<1>(info.param);
                             return name;
                         });

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Waiting`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Waiting
///           |   - transition to state Waiting `midError`_  |
///           |   - clock 100ms                              |
///     2     | Call initProxy()                             | returns true
///           |   With RecoveryProxyWrapper init success     | State remains in Waiting
///     3     | Call send() with `midError`_                 | State remains in Waiting
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Waiting_to_Waiting)
{
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, "midValues", "midErrorInfo", response)};

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1).WillOnce(Return(true));
    EXPECT_EQ(recoveryNotification.initProxy(), true);
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kWaitingForResponse);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kWaitingForResponse);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Waiting_NotReadyNoTimeout`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Waiting
///           |   - transition to state Waiting `midError`_  |
///           |   - clock 100ms                              |
///     2     | Call cyclicTrigger() with:                   | State remains in Waiting
///           |   - clock + `midValues`_ timeout value       |
///           |   - No reply from RecoveryHandler            |
///     3     | Call isFinalTimeoutStateReached()            | returns false
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Waiting_to_Waiting_NotReadyNoTimeout)
{
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, "midValues", "midErrorInfo", response)};

    timers::mockReturnValueGetMonotonicSystemClock += getConfig("midValues").timeout;
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kWaitingForResponse);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_SendingWaiting_to_Timeout_InvalidFuture`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Sending
///           |   - transition to state Sending              |
///     2     | Call cyclicTrigger() with:                   | State switches to Timeout
///           |   - clock 100ms                              | (internal transition over
///           |   - Fault injection: Future invalid          | Waiting)
///     3     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_SendingWaiting_to_Timeout_InvalidFuture)
{
    recovery::Notification recoveryNotification{
        createNotificationInState(recovery::Notification::State::kSending, "midValues", "midErrorInfo")};

    ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> invalidFuture;
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_))
        .Times(1)
        .WillOnce([&]() { return std::move(invalidFuture); });

    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    recoveryNotification.cyclicTrigger();

    // Internal transition Sending -> Waiting -> Timeout
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Timeout_ResponseFalse`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Waiting
///           |   - transition to state Waiting `midError`_  |
///           |   - clock 100ms                              |
///     2     | Call cyclicTrigger() with:                   | State switches to Timeout
///           |   - clock + 10ms                             |
///           |   - Reply from RecoveryHandler: false        |
///     3     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Waiting_to_Timeout_ResponseFalse)
{
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, "midValues", "midErrorInfo", response)};

    response.set_value({false});
    timers::mockReturnValueGetMonotonicSystemClock += 10 * 1000 * 1000;  // +10ms
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Timeout_ResponseError`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Waiting
///           |   - transition to state Waiting `midError`_  |
///           |   - clock 100ms                              |
///     2     | Call cyclicTrigger() with:                   | State switches to Timeout
///           |   - clock + 10ms                             |
///           |   - Reply from RecoveryHandler: Error        |
///     3     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Waiting_to_Timeout_ResponseError)
{
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, "midValues", "midErrorInfo", response)};

    response.SetError(ara::core::future_errc::broken_promise);
    timers::mockReturnValueGetMonotonicSystemClock += 10 * 1000 * 1000;  // +10ms
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Waiting_to_Timeout_NotReadyInTime`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///   Config  | Repeat the following test steps with the     |
///           | following configurations:                    |
///           |   - `minValues`_                             |
///           |   - `midValues`_                             |
///           |   - `maxValues`_                             |
///   Error   | For each configuration repeate the following |
///           |  test steps with the following errors:       |
///           |   - `minError`_                              |
///           |   - `midError`_                              |
///           |   - `maxError`_                              |
///     1     | Setup Notification with: <Config>            | State is Waiting
///           |   - transition to state Waiting with <Error> |
///           |   - clock 100ms                              |
///     2     | Call cyclicTrigger() with:                   | State switches to Timeout
///           |   - clock + configured timeout + 1ns         |
///           |   - No reply from RecoveryHandler            |
///     3     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_P(Notification_UT_paramConfigName, WithConfig_Waiting_to_Timeout_NotReadyInTime)
{
    std::string configName{std::get<0>(GetParam())};
    std::string errorInfoName{std::get<1>(GetParam())};

    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{createNotificationInState(
        recovery::Notification::State::kWaitingForResponse, configName, errorInfoName, response)};

    // response.set_value({true}); Issue timeout is not checked if ready.
    timers::mockReturnValueGetMonotonicSystemClock += getConfig(configName).timeout + 1;
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Sending_to_Timeout_NoProxyAvailable`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Idle
///     2     | Call initProxy()                             | returns false
///           |   With RecoveryProxyWrapper not available    |
///     3     | Call send() with `midError`_                 | State switches to Sending
///     4     | Call cyclicTrigger() with:                   | State switches to Timeout
///           |   - clock 100ms                              |
///           |   - Fault injection: No proxy available      |
///     5     | Call isFinalTimeoutStateReached()            | returns true
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Sending_to_Timeout_NoProxyAvailable)
{
    recovery::Notification recoveryNotification{getConfig("midValues")};
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillOnce(Return(false));
    ASSERT_EQ(recoveryNotification.initProxy(), false);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).WillOnce(Return(false));
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`WithConfig_Timeout_to_Timeout`
///
/// ========= ============================================== ================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ================================
///     1     | Setup Notification with: `midValues`_        | State is Timeout
///           |   - transition to state Timeout `midError`_  |
///           |   - clock 100ms                              |
///     2     | Call initProxy()                             | returns true
///           |   With RecoveryProxyWrapper init success     | State remains in Timeout
///     3     | Call send() with `midError`_                 | State remains in Timeout
///     4     | Call cyclicTrigger() with:                   | State remains in Timeout
/// ========= ============================================== ================================
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, WithConfig_Timeout_to_Timeout)
{
    timers::mockReturnValueGetMonotonicSystemClock = 100 * 1000 * 1000;  // 100ms
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> response;
    recovery::Notification recoveryNotification{
        createNotificationInState(recovery::Notification::State::kTimeout, "midValues", "midErrorInfo", response)};

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1);
    recoveryNotification.initProxy();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);

    recoveryNotification.send(getError("midErrorInfo"));
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);

    recoveryNotification.cyclicTrigger();
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
}

}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete recovery::s_mockRecoveryProxyWrapper_p;

    return retval;
}
