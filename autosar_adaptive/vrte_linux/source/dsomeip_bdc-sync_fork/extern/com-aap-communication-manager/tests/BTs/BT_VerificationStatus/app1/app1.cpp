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

#define MQ_APP_NAME "/receiver" /* unique identifier */

using namespace std::chrono_literals;

using SecOCProxy                 = ara::com::testing::proxy::Test_VerificationStatusProxy;
using VerificationStatusProxy    = ara::com::secoc::proxy::VerificationStatusProxy;
using OverrideByDataIdProxy      = ara::com::secoc::proxy::VerificationStatusConfigurationByDataIdProxy;
using OverrideByFreshnessIdProxy = ara::com::secoc::proxy::VerificationStatusConfigurationByFreshnessIdProxy;

/** Global variables **/
std::unique_ptr<SecOCProxy> secOCProxy;
std::unique_ptr<VerificationStatusProxy> verificationStatusProxy;
std::unique_ptr<OverrideByDataIdProxy> overrideByDataIdProxy;
std::unique_ptr<OverrideByFreshnessIdProxy> overrideByFreshnessIdProxy;
std::unique_ptr<sock_utils::ClientSock> controlSocket;
pipc::utils::Semaphore sem{0, false};
uint8_t secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten) + 1u];

///
/// @defgroup BT_VerificationStatus_tests BT VerificationStatus tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_VerificationStatus
///     :id: TS_BT_VerificationStatus
///     :status: accepted
///     :tests: SWS_CM_11278, SWS_CM_11279, SWS_CM_11280, SWS_CM_11282, SWS_CM_11281,
///             SC_COM_ARA_COM, PUB_COM_PROXY_SKELETON, SC_COM_SIPGW_GATEWAY, SB_LIB_COM_MNGR
///
///         **Test Design**
///
///            Test that VerificationStatus, VerificationStatusConfigurationByDataId and
///            VerificationStatusConfigurationByFreshnessId can be used to configure SecOC behaviour and to receive
///            information status about SecOC verified events. Test setup consists of two machines, one scapy and one
///            adaptive. The gateway on the adaptive machine will provide VerificationStatus,
///            VerificationStatusConfigurationByDataId and VerificationStatusConfigurationByFreshnessId services to the
///            adaptive applications(the test app). The test app will use VerificationStatusConfigurationByDataId and
///            VerificationStatusConfigurationByFreshnessId to configure the behaviour the SecOC verification on the
///            gateway, and also it will subscribe to VerificationStatus event in order to receive notifications
///            from the gateway. Once the test app is ready, it can send control messages to the scapy machine in order
///            to perform the actual test cases.
///
///         .. doxygengroup:: BT_VerificationStatus_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class BT_VerificationStatus : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));

        ara::com::InstanceIdentifier client19("19");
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

        verificationStatusProxy = GetProxy<VerificationStatusProxy>(ara::com::InstanceIdentifier("VerificationStatus"));
        overrideByDataIdProxy   = GetProxy<OverrideByDataIdProxy>(
            ara::com::InstanceIdentifier("VerificationStatusConfigurationByDataId"));
        overrideByFreshnessIdProxy = GetProxy<OverrideByFreshnessIdProxy>(
            ara::com::InstanceIdentifier("VerificationStatusConfigurationByFreshnessId"));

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

        verificationStatusProxy->VerificationStatus.Subscribe(1);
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that VerificationStatus events are received. **
///
/// **Test Steps**
///
///            1. Inform scapy to send 3 ok events and 3 nok events.
///            2. Wait for all 6 VerificationStatus events.
///            3. Check that 3 events have the status kSecOcVerificationSuccess and the other 3 have
///            kSecOcVerificationFailure.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
TEST_F(BT_VerificationStatus, TestNoOverride)
{
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});

    waitForAmountOfPosts(6);

    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 3);
}

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilNotice by dataId. **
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilNotice by freshnessId. **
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilLimit by dataId. **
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
TEST_F(BT_VerificationStatus, TestOverrideDropUntilLimitByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideDropUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 2);
}

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideDropUntilLimit by freshnessId. **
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
TEST_F(BT_VerificationStatus, TestOverrideDropUntilLimitByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideDropUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_OK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationSuccess)], 2);
}

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilNotice by dataId. **
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilNotice.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 3 events have the status kSecOcVerificationFailureOverwritten, and the other 3 have the
///            status kSecOcVerificationSuccess.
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilNotice by freshnessId. **
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilNotice.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 3 events have the status kSecOcVerificationFailureOverwritten, and the other 3 have the
///            status kSecOcVerificationSuccess.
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilLimit by dataId. **
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 1 event has the status kSecOcVerificationFailureOverwritten, the other 2 have
///            kSecOcVerificationFailure, and the last three have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverridePassUntilLimit by freshnessId. **
///
/// **Test Steps**
///
///            1. Set OverrideStatus to kSecOcOverridePassUntilLimit - with a limit of 1.
///            2. Inform scapy to send 3 ok events and 3 nok events.
///            3. Check that 1 event has the status kSecOcVerificationFailureOverwritten, the other 2 have
///            kSecOcVerificationFailure, and the last three have kSecOcVerificationSuccess.
///
/// **Expected Result:**
///
///  positive
///
/// @endverbatim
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilNotice by dataId. **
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilNotice by freshnessId. **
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

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilLimit by dataId. **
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
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilLimitByDataId)
{
    overrideByDataIdProxy->VerifyStatusOverride(10, OverrideStatus::kSecOcOverrideSkipUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
}

/// @addtogroup BT_VerificationStatus_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test OverrideSkipUntilLimit by freshnessId. **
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
TEST_F(BT_VerificationStatus, TestOverrideSkipUntilLimitByFreshnessId)
{
    overrideByFreshnessIdProxy->VerifyStatusOverride(140, OverrideStatus::kSecOcOverrideSkipUntilLimit, 1);
    std::this_thread::sleep_for(100ms);
    controlSocket->send_message(ControlMessage{RequestType::EVENT_NOK, 3});
    waitForAmountOfPosts(3);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcNoVerification)], 1);
    EXPECT_EQ(secOCStatus[static_cast<uint32_t>(VerificationStatusResult::kSecOcVerificationFailure)], 2);
}
