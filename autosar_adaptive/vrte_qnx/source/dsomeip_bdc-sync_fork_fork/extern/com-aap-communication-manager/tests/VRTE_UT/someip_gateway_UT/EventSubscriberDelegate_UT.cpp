//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"
#include "mockins/com/someip/Runtime.hpp"
#include "mockins/secoc/SecOCAuthenticate.hpp"

// COM stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// Unit Under Test
#define private public
#define protected public
#include "EventSubscriberDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace com::someip;
using namespace ::testing;

/// @defgroup EventSubscriberDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EventSubscriberDelegate_UT
///     :id: TS_UT_EventSubscriberDelegate
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of EventSubscriberDelegate.
///
///     **Test Design**
///
///         Construct a new EventSubscriberDelegate instance and call the various member functions.
///
///         .. doxygengroup:: EventSubscriberDelegate_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class EventSubscriberDelegate_UT : public ::testing::Test
{
public:
    using SecOCAuthenticate = bosch::vrte::sec::secoc::SecOCAuthenticate;

    EventSubscriberDelegate_UT()
    {
        secOCAuthenticate = std::make_unique<SecOCAuthenticate>();
        serializedSample  = new (receiveBuffer) binding::SerializedSample();
        testDelegateOptional.emplace(baseProviderId, eventCfg_, someIpRuntime);
        testDelegateOptional->init();
    }

    ~EventSubscriberDelegate_UT()
    {
        testDelegateOptional->deinit();
    }

    pipc::loan::LoanedSamplePtr<const binding::SerializedSample> getReceivePtr()
    {
        pipc::loan::LoanedSamplePtr<const binding::SerializedSample>::deleter_type
            deleter{&EventSubscriberDelegate_UT::ResetLoanedObject, this, 0};
        return pipc::loan::LoanedSamplePtr<const binding::SerializedSample>{serializedSample, deleter};
    }

    static void ResetLoanedObject(EventSubscriberDelegate_UT*, pipc::loan::LoanId)
    {
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief SecOC Verify. */
    std::unique_ptr<SecOCAuthenticate> secOCAuthenticate;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<EventSubscriberDelegate> testDelegateOptional;
    EventSubscriberDelegate& testDelegate_ = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    InstanceId instanceId = 2;
    EventId eventId       = 3;
    MajorVersion majorVer = 4;
    size_t sampleSize     = 128;
    PipcProviderId baseProviderId{serviceId, instanceId, eventId, majorVer};
    EventDefinition eventCfg_{"MyEvent",
                              eventId,
                              sampleSize,
                              20,
                              20,
                              false,
                              COMFlatBuffer::TransportLayerProtocolEnum::Udp,
                              1392,
                              {}};

    /** @brief Try receive sample */
    uint8_t receiveBuffer[128];
    binding::SerializedSample* serializedSample;
};

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct instances of EventSubscriberDelegate with different constructors.**
///
/// **Test Steps**
///  1. Use constructor with EventDefinition (tested by Fixture setup).
///  2. Use constructor with EventDefinition which has SecOC set.
///  3. Use constructor with FieldDefinition
///  4. Deinit is called on constructed instance.
///
/// **Expected Result**
///  1. Constructor calls succeed (no crash nor exception)
///  2. Constructor expects registerEventSubscriber to be called
///  3. Deinit expects unregisterEventSubscriber to be called
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, Constructors)
{
    // EventDefinition constructor is tested by Fixture setup.

    // EventDefinition constructor with SecOC config.
    {
        EventDefinition eventCfgSecOC{"SecOCEvent",
                                      41,
                                      10240,
                                      20,
                                      10,
                                      false,
                                      COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                      1404,
                                      {ara::core::InstanceSpecifier{ara::core::StringView{"my/crypto/specifier"}},
                                       "CMAC/AES-128",
                                       1,
                                       1,
                                       32,
                                       16,
                                       16,
                                       5,
                                       7,
                                       static_cast<uint8_t>(SecOCState::kSomeipOk)}};
        PipcProviderId baseId{serviceId, instanceId, static_cast<uint16_t>(0), majorVer};
        EventSubscriberDelegate(baseId, eventCfgSecOC, someIpRuntime).deinit();
    }

    // Test constructor with FieldDefinition.
    {
        FieldDefinition fieldCfg{"MyField", 9U, 0xFFFF, 0xFFFF, 1U, sampleSize, 20U, 20U, 20U};
        PipcProviderId baseId{serviceId, instanceId, static_cast<uint16_t>(0), majorVer};
        EventSubscriberDelegate(baseId, fieldCfg, someIpRuntime).deinit();
    }
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tat the locally received event is forwarded to the Gateway Runtime.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64.
///  2. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is called with the correct IDs and Version as well as the correct data.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveEvent)
{
    serializedSample->resize(64);

    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(someIpRuntime, sendEvent)
        .WillOnce([&](ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data) {
            EXPECT_EQ(serviceId, serviceId);
            EXPECT_EQ(majorVer, majorVer);
            EXPECT_EQ(instanceId, instanceId);
            EXPECT_EQ(eventId, eventId);
            EXPECT_EQ(data.size(), 64);
            EXPECT_EQ(data.begin(), serializedSample->data());
        });

    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tat the locally received s2s event is forwarded to the Gateway Runtime.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 8.
///  2. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendS2SEvent is called with the correct IDs and Version as well as the correct data.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveS2SEvent)
{
    serializedSample->resize(8);

    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(someIpRuntime, sendS2SEvent)
        .WillOnce([&](ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data) {
            EXPECT_EQ(serviceId, serviceId);
            EXPECT_EQ(majorVer, majorVer);
            EXPECT_EQ(instanceId, instanceId);
            EXPECT_EQ(eventId, eventId);
            EXPECT_EQ(data.size(), 8);
            EXPECT_EQ(data.begin(), serializedSample->data());
        });

    testDelegate_.signalBased_ = true;
    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tat the locally received event is not forwarded to the Gateway Runtime if GetAuthenticationLen
/// fails.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64.
///  2. Mock ``secOC_.authenticate_`` SecOCGetAuthenticationLen to return 0
///  3. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is not called.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveS2SEvent_GetAuthenticationLen_Fail)
{
    serializedSample->resize(64);

    testDelegate_.secOC_.authenticate_ = std::move(secOCAuthenticate);
    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCGetAuthenticationLen).WillOnce(Return(0));

    EXPECT_CALL(someIpRuntime, sendEvent).Times(0);

    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tat the locally received event is not forwarded to the Gateway Runtime if AuthenticateMessage
/// fails.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64.
///  2. Mock ``secOC_.authenticate_`` SecOCGetAuthenticationLen to return 8
///  3. Mock ``secOC_.authenticate_`` SecOCAuthenticateMessage to return a verification failure
///  4. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is not called.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveS2SEvent_AuthenticateMessage_Fail)
{
    serializedSample->resize(64);

    testDelegate_.secOC_.authenticate_ = std::move(secOCAuthenticate);
    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCGetAuthenticationLen).WillOnce(Return(8));
    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCAuthenticateMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationFailure));

    EXPECT_CALL(someIpRuntime, sendEvent).Times(0);

    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tat the locally received event is forwarded to the Gateway Runtime if SecOC is ok.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64.
///  2. Mock ``secOC_.authenticate_`` SecOCGetAuthenticationLen to return 8
///  3. Mock ``secOC_.authenticate_`` SecOCAuthenticateMessage to return a verification success
///  4. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is called with the correct IDs and Version as well as the correct data.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveS2SEvent_SecOC_Ok)
{
    serializedSample->resize(64);

    testDelegate_.secOC_.authenticate_ = std::move(secOCAuthenticate);
    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCGetAuthenticationLen).WillOnce(Return(8));
    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCAuthenticateMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));

    EXPECT_CALL(someIpRuntime, sendEvent)
        .WillOnce([&](ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data) {
            EXPECT_EQ(serviceId, serviceId);
            EXPECT_EQ(majorVer, majorVer);
            EXPECT_EQ(instanceId, instanceId);
            EXPECT_EQ(eventId, eventId);
            EXPECT_EQ(data.size(), 72); // SampleSize (64) + SecOC Len (8)
        });

    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that the locally received secOc event is not forwarded to the Gateway Runtime if the data
/// length + SecOC Authenticator length is greater than SOME/IP-TP segment size and sessionId is 0.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64 and sessionId 0.
///  2. Mock ``secOC_.authenticate_`` SecOCGetAuthenticationLen to return 1392
///  3. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is not called.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveSecOcEvent_MultipleSegmentsData_SessionHandlingInactive)
{
    serializedSample->resize(64);
    // Set session id to 0
    serializedSample->data()[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_H] = 0;
    serializedSample->data()[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L] = 0;

    testDelegate_.secOC_.authenticate_ = std::move(secOCAuthenticate);
    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCGetAuthenticationLen).WillOnce(Return(1392));
    EXPECT_CALL(someIpRuntime, sendEvent).Times(0);

    testDelegate_.onPipcEventReceive();
}

/// @addtogroup EventSubscriberDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that the locally received secOc event is forwarded to the Gateway Runtime if the data
/// length + SecOC Authenticator length is greater than SOME/IP-TP segment size and sessionId is set.**
///
/// **Test Steps**
///  1. Mock ``pipcSubscriber_`` tryReceive to return successfully a sample pointer with size 64 and sessionId 1.
///  2. Mock ``secOC_.authenticate_`` SecOCGetAuthenticationLen to return 1392
///  3. Mock ``secOC_.authenticate_`` SecOCAuthenticateMessage to return a verification success
///  4. Call onPipcEventReceive
///
/// **Expected Result**
///  1. Expect that Runtime sendEvent is called with the correct IDs and Version as well as the correct data.
///
/// @endverbatim
TEST_F(EventSubscriberDelegate_UT, ReceiveSecOcEvent_MultipleSegmentsData_SessionHandlingActive)
{
    serializedSample->resize(64);
    uint8_t* sampleData = serializedSample->data();
    // set session id (session handling is active)
    sampleData[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L] = static_cast<uint8_t>(1 & 0xFF);

    testDelegate_.secOC_.authenticate_ = std::move(secOCAuthenticate);
    EXPECT_CALL(testDelegate_.pipcSubscriber_, tryReceive(_, pipc::utils::NoLock{}))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& samplePtr, auto) {
            samplePtr = getReceivePtr();
            return true;
        });

    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCGetAuthenticationLen).WillOnce(Return(1392));
    EXPECT_CALL(*(testDelegate_.secOC_.authenticate_), SecOCAuthenticateMessage)
        .WillOnce(Return(SecOcStatusResult::kSecOcVerificationSuccess));

    EXPECT_CALL(someIpRuntime, sendEvent)
        .WillOnce([&](ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data) {
            EXPECT_EQ(serviceId, serviceId);
            EXPECT_EQ(majorVer, majorVer);
            EXPECT_EQ(instanceId, instanceId);
            EXPECT_EQ(eventId, eventId);
            EXPECT_EQ(data.size(), 1456); // SampleSize (64) + SecOC Len (1392)
        });

    testDelegate_.onPipcEventReceive();
}
} // namespace testing
} // namespace someip
} // namespace com
