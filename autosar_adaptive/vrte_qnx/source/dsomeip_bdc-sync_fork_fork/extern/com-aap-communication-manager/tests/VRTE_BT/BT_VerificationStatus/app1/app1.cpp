/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "ControlMessages.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/secoc/verificationstatus_proxy.h"
#include "ara/com/secoc/verificationstatusconfigurationbydataid_proxy.h"
#include "ara/com/secoc/verificationstatusconfigurationbyfreshnessid_proxy.h"
#include "ara/com/testing/test_verificationstatus_proxy.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "utils_new.h"

#include "gtest/gtest.h"

#define MQ_APP_NAME "/app1" /* unique identifier */

namespace tests
{
namespace binarytests
{
namespace bt_verificationstatus
{
namespace
{
using namespace std::chrono_literals;
using namespace ara::com::secoc;

using SecOCProxy                 = ara::com::testing::proxy::Test_VerificationStatusProxy;
using VerificationStatusProxy    = proxy::VerificationStatusProxy;
using OverrideByDataIdProxy      = proxy::VerificationStatusConfigurationByDataIdProxy;
using OverrideByFreshnessIdProxy = proxy::VerificationStatusConfigurationByFreshnessIdProxy;

/** Global variables **/
std::unique_ptr<SecOCProxy> secOCProxy;
std::unique_ptr<VerificationStatusProxy> verificationStatusProxy;
std::unique_ptr<OverrideByDataIdProxy> overrideByDataIdProxy;
std::unique_ptr<OverrideByFreshnessIdProxy> overrideByFreshnessIdProxy;
std::unique_ptr<sock_utils::ClientSock> controlSocket;
pipc::utils::Semaphore sem{0, false};
ara::core::InstanceSpecifier ISVerificationStatus("app1/app1_RootSwComponent/sw_comp_2/rp_VerificationStatus");
ara::core::InstanceSpecifier ISConfigurationByDataId(
    "app1/app1_RootSwComponent/sw_comp_2/rp_VerificationStatusConfigurationByDataId");
ara::core::InstanceSpecifier ISConfigurationByFreshnessId(
    "app1/app1_RootSwComponent/sw_comp_2/rp_VerificationStatusConfigurationByFreshnessId");
uint8_t secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten) + 1u];
} // namespace

/// @brief Binary Test for configuring SecOC behaviour by verification status.
/// @page BT_VerificationStatus
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_VerificationStatus
///     :id: TS_BT_VerificationStatus
///     :status: accepted
///     :tests: SWS_CM_EXT_10600, SWS_CM_EXT_11278_1, SWS_CM_EXT_11279_1, SWS_CM_EXT_11280_1, SWS_CM_EXT_11282_1,
///             SWS_CM_EXT_11281_1, SC_COM_ARA_COM, PUB_COM_PROXY_SKELETON, SC_COM_SIPGW_GATEWAY, SB_LIB_COM_MNGR,
///             SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///
///            Test that VerificationStatus, VerificationStatusConfigurationByDataId and
///            VerificationStatusConfigurationByFreshnessId can be used to configure SecOC behaviour and to receive
///            information status about SecOC verified events.
///
///         **Test Design**
///
///            Test setup consists of two machines, one scapy and one adaptive. The gateway on the  adaptive machine
///            will provide VerificationStatus, VerificationStatusConfigurationByDataId and
///            VerificationStatusConfigurationByFreshnessId services to the adaptive applications(the test app).
///            The test app will use VerificationStatusConfigurationByDataId and
///            VerificationStatusConfigurationByFreshnessId to configure the behaviour the SecOC verification on the
///            gateway, and also it will subscribe to VerificationStatus event in order to receive notifications from
///            the gateway. Once the test app is ready, it can send control messages to the scapy machine in order to
///            perform the actual test cases.
///
///         .. doxygenpage:: BT_VerificationStatus_Test_Cases
///             :project: VRTE
///
/// @endverbatim
/// @}

namespace fixture
{
class BT_VerificationStatus : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));

        ara::com::InstanceIdentifier client19("SOMEIP:19");
        secOCProxy = GetProxy<SecOCProxy>(client19);

        if (secOCProxy == nullptr)
        {
            std::cout << "FATAL: Couldn't find SecOC service" << std::endl;
            std::abort();
        }

        secOCProxy->secOCEvent.SetReceiveHandler(
            []() { secOCProxy->secOCEvent.GetNewSamples([](const ara::com::SamplePtr<const uint8_t>&) {}); });

        secOCProxy->secOCEvent.Subscribe(10);
        WaitForEventSubscription(secOCProxy->secOCEvent);

        verificationStatusProxy    = GetProxy<VerificationStatusProxy>(ISVerificationStatus);
        overrideByDataIdProxy      = GetProxy<OverrideByDataIdProxy>(ISConfigurationByDataId);
        overrideByFreshnessIdProxy = GetProxy<OverrideByFreshnessIdProxy>(ISConfigurationByFreshnessId);

        if (verificationStatusProxy == nullptr)
        {
            std::cout << "FATAL: Couldn't find verificationStatusProxy" << std::endl;
            std::abort();
        }

        if (overrideByDataIdProxy == nullptr)
        {
            std::cout << "FATAL: Couldn't find overrideByDataIdProxy" << std::endl;
            std::abort();
        }

        if (overrideByFreshnessIdProxy == nullptr)
        {
            std::cout << "FATAL: Couldn't find overrideByFreshnessIdProxy" << std::endl;
            std::abort();
        }

        verificationStatusProxy->VerificationStatus.SetReceiveHandler([&]() {
            verificationStatusProxy->VerificationStatus.GetNewSamples(
                [](const ara::com::SamplePtr<const VerificationStatusContainer>& sample) {
                    ASSERT_EQ(sample->freshnessValueID, 140);
                    ASSERT_EQ(sample->secOCDataId, 10);
                    secOCStatus[static_cast<uint32_t>(sample->verificationStatus)]++;
                    sem.post();
                });
        });

        // The subscription max sample count has to be set to at least 6U because this is the max amount of events
        // awaited during the tests. Scapy sends the events so fast, that the sample queue between someip gateway and
        // test application are not emptied fast enough which results in not sent samples and failing tests.
        verificationStatusProxy->VerificationStatus.Subscribe(6U);
        WaitForEventSubscription(verificationStatusProxy->VerificationStatus);
    }

    static void TearDownTestSuite()
    {
        secOCProxy.reset(nullptr);
        verificationStatusProxy.reset(nullptr);
        overrideByDataIdProxy.reset(nullptr);
        overrideByFreshnessIdProxy.reset(nullptr);
    }

    void SetUp() override
    {
        cleanUp();
    }

    void cleanUp()
    {
        memset(secOCStatus, 0, sizeof(secOCStatus));
    }

    void waitForAmountOfPosts(uint8_t amount)
    {
        for (uint8_t i = 0U; i < amount; i++)
        {
            ASSERT_TRUE(sem.waitFor(5s));
        }
    }
};
} // namespace fixture

using fixture::BT_VerificationStatus;

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the information of instance specifiers**
///
/// **Test Steps**
///
///            1. Call ResolveInstanceIDs with VerificationStatus instance specifier
///            2. Call ResolveInstanceIDs with VerificationStatusConfigurationByDataId instance specifier
///            3. Call ResolveInstanceIDs with VerificationStatusConfigurationByFreshnessId instance specifier
///
/// **Expected Result:**
///
///            1. VerificationStatus instance specifier resolves to "IPC:1:65504"
///            2. VerificationStatusConfigurationByDataId instance specifier resolves to "IPC:1:65505"
///            3. VerificationStatusConfigurationByFreshnessId instance specifier resolves to "IPC:1:65506"
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestResolveInstanceSpecifiers)
{
    {
        auto result = ara::com::runtime::ResolveInstanceIDs(ISVerificationStatus);
        ASSERT_TRUE(result.HasValue());

        auto instances = result.Value();
        ASSERT_EQ(instances.size(), 1);
        ASSERT_EQ(instances[0], ara::com::InstanceIdentifier("IPC:1:65504"));
    }

    {
        auto result = ara::com::runtime::ResolveInstanceIDs(ISConfigurationByDataId);
        ASSERT_TRUE(result.HasValue());

        auto instances = result.Value();
        ASSERT_EQ(instances.size(), 1);
        ASSERT_EQ(instances[0], ara::com::InstanceIdentifier("IPC:1:65505"));
    }

    {
        auto result = ara::com::runtime::ResolveInstanceIDs(ISConfigurationByFreshnessId);
        ASSERT_TRUE(result.HasValue());

        auto instances = result.Value();
        ASSERT_EQ(instances.size(), 1);
        ASSERT_EQ(instances[0], ara::com::InstanceIdentifier("IPC:1:65506"));
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that VerificationStatus events are received**
///
/// **Test Steps**
///
///            1. Inform scapy to send 3 ok events and 3 nok events.
///            2. Wait for all 6 VerificationStatus events.
///            3. Check that 3 events have the status kSecOcVerificationSuccess and the other 3 have
///               kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestNoOverride)
{
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});

    waitForAmountOfPosts(6);

    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 3);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilNotice by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideDropUntilNotice.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 3 events have the status kSecOcNoVerification.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 ok events.
///            7. Check that 3 events have the status kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideDropUntilNoticeByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideDropUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 3);
    }

    cleanUp();

    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilNotice by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideDropUntilNotice.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 3 events have the status kSecOcNoVerification.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 ok events.
///            7. Check that 3 events have the status kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideDropUntilNoticeByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideDropUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 3);
    }

    cleanUp();

    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilLimit by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideDropUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 1 event has the status kSecOcNoVerification, and the other 2 have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideDropUntilLimitByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideDropUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 2);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilLimit by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideDropUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 1 event has the status kSecOcNoVerification, and the other 2 have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideDropUntilLimitByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideDropUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 2);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilNotice by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilNotice.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 3 events have the status kSecOcVerificationFailureOverwritten, and the other 3 have the
///               status kSecOcVerificationSuccess.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 nok events.
///            7. Check that 3 events have the status kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverridePassUntilNoticeByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(6);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten)], 3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }

    cleanUp();

    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilNotice by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilNotice.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 3 events have the status kSecOcVerificationFailureOverwritten, and the other 3 have the
///               status kSecOcVerificationSuccess.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 nok events.
///            7. Check that 3 events have the status kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverridePassUntilNoticeByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverridePassUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(6);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten)], 3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }

    cleanUp();

    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilLimit by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 1 event has the status kSecOcVerificationFailureOverwritten, the other 2 have
///               kSecOcVerificationFailure, and the last three have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverridePassUntilLimitByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverridePassUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(6);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilLimit by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 1 event has the status kSecOcVerificationFailureOverwritten, the other 2 have
///               kSecOcVerificationFailure, and the last three have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverridePassUntilLimitByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverridePassUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(6);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilNotice by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideSkipUntilNotice.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 3 events have the status kSecOcNoVerification.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 ok events.
///            7. Check that 3 events have the status kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilNoticeByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 3);
    }

    cleanUp();

    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilNotice by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideSkipUntilNotice.
///            2. Inform scapy to send 3 ok events.
///            3. Check that 3 events have the status kSecOcNoVerification.
///            4. Clean up.
///            5. Set OverrideStatus to kSecOcOverrideCancel.
///            6. Inform scapy to send 3 ok events.
///            7. Check that 3 events have the status kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilNoticeByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideSkipUntilNotice, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 3);
    }

    cleanUp();

    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideCancel, 0);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    {
        waitForAmountOfPosts(3);
        EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    }
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilLimit by dataId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideSkipUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 nok events.
///            3. Check that 1 event has the status kSecOcNoVerification, and the other 2 have kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilLimitByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideSkipUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
}

/// @page BT_VerificationStatus_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilLimit by freshnessId**
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverrideSkipUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 nok events.
///            3. Check that 1 event has the status kSecOcNoVerification, and the other 2 have kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
/// @}
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilLimitByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideSkipUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
}

} // namespace bt_verificationstatus
} // namespace binarytests
} // namespace tests
