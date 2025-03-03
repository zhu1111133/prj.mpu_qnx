//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      Proxy_app5_CT.cpp
/// @brief     This component test case is to verify the behaviour of the proxy class.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/com/sd/Runtime.hpp"
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/serializer/Mock_IDeserializer.hpp"
#include "mocks/com/serializer/Mock_IS2SDeserializer.hpp"

// ... COM
#include "ClientFlatConfig.cpp"

// Unit(s) under Test
#define private public
#define protected public
#include "binding_pipc/EventSubscriber.hpp"
#include "binding_pipc/S2SEventSubscriber.hpp"
#include "com/testing/ct/proxy/ipc/testinferfaceipc_proxy.cpp"
#include "com/testing/ct/proxy/someip/testinferfacesomeip_proxy.cpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace proxy
{
#define MQ_APP_NAME "/proxy_ct5"

using namespace ::testing;

/// @brief Proxy Function Behavior Component Test
///
/// @page CT_ProxyFunctionBehavior_app5
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyFunctionBehavior_CT
///     :id: TS_CT_ProxyFunctionBehavior_app5
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_BINDING_PIPC, SC_COM_BINDING, SC_COM_E2E,
///             SWS_CM_EXT_90406, SWS_CM_EXT_90412
///     :tags: test_interface, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour towards E2E protected sample within the context of
///         GetNewSamples.
///
///     **Test Design**
///
///         Test that GetNewSamples for SOMEIP Event and S2S Event are working correctly.
///
///     .. doxygenpage:: CT_ProxyFunctionBehavior_app5_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class ProxyFunctionBehavior_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerUser).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterUser).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(::com::sd::Runtime::GetInstance(), checkProxyGrant)
            .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        serializedSample_ = new (receiveBuffer) binding::SerializedSample();
    }

    /** @brief Return a Loan Ptr used in tryReceive mock function. */
    pipc::loan::LoanedSamplePtr<const binding::SerializedSample> getReceivePtr()
    {
        pipc::loan::LoanedSamplePtr<const binding::SerializedSample>::deleter_type
            deleter{&ProxyFunctionBehavior_CT::ResetLoanedObject, this, 0};
        return pipc::loan::LoanedSamplePtr<const binding::SerializedSample>{serializedSample_, deleter};
    }

    /** @brief Loan Ptr deleter. */
    static void ResetLoanedObject(ProxyFunctionBehavior_CT*, pipc::loan::LoanId)
    {
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief Memory buffer used by the serializedSample_. */
    uint8_t receiveBuffer[128];

    /** @brief Serializd Sample returned by tryReceive. */
    binding::SerializedSample* serializedSample_;
};

// clang-format off
/// @page CT_ProxyFunctionBehavior_app5_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================================= ==================================================================================
/// Case      Test Case                                                                                                         Expected result
/// ========= ================================================================================================================= ==================================================================================
///     1     Check the call of E2E check in GetNewSamples in case of SOMEIP event and no new samples are available.            The E2E check() is called within the context of GetNewSamples().
///
///     2     Check the call of E2E check/deserialize in GetNewSamples in case of SOMEIP event and new samples are available.   The E2E check()/deserialize() are called within the context of GetNewSamples().
///
///     3     Check the call of E2E check in GetNewSamples in case of S2S event and no new samples are available.               The E2E check() is called within the context of GetNewSamples().
///
///     4     Check the call of E2E check/deserialize in GetNewSamples in case of S2S event and new samples are available.      The E2E check()/SetISignalData() are called within the context of GetNewSamples().
/// ========= ================================================================================================================= ==================================================================================
///
/// **Test Steps**
///     1. Call GetNewSamples of the SOMEIP event and Mock tryReceive() to return false.
///     2. Call GetNewSamples of the SOMEIP event and Mock tryReceive() to return true.
///     3. Call GetNewSamples of the S2S event and Mock tryReceive() to return false.
///     4. Call GetNewSamples of the S2S event and Mock tryReceive() to return true.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90406, SWS_CM_EXT_90412]}
/// @}
// clang-format on
namespace getnewsamples
{
TEST_F(ProxyFunctionBehavior_CT, E2E_check_and_deserialize_in_GetNewSamples_of_SOMEIP_event)
{
    ServiceHandle handle{DeploymentType::SOME_IP, 20U, 22U, 0U};
    someip::proxy::TestInferfaceSomeipProxy testProxy(handle);
    using EventSubscriber  = com::binding_pipc::EventSubscriberSerialized<10U, uint8_t>;
    EventSubscriber* pImpl = dynamic_cast<EventSubscriber*>(testProxy.profile4Event.pImpl.get());
    auto profile4Event     = reinterpret_cast<EventSubscriber*>(testProxy.profile4Event.pImpl.get());

    UniquePtr<com::e2e::testing::Mock_IE2EChecker> uniqueE2EChecker{new com::e2e::testing::Mock_IE2EChecker{}};
    pImpl->checker_ = std::move(uniqueE2EChecker);
    auto& checker_  = static_cast<com::e2e::testing::Mock_IE2EChecker&>(*pImpl->checker_);

    UniquePtr<com::serializer::testing::Mock_IDeserializer<uint8_t>> uniqueDeserializer{
        new com::serializer::testing::Mock_IDeserializer<uint8_t>{}};
    pImpl->deserializer_ = std::move(uniqueDeserializer);
    auto& deserializer_  = static_cast<com::serializer::testing::Mock_IDeserializer<uint8_t>&>(*pImpl->deserializer_);

    // Case 1: Check the call of E2E check in GetNewSamples in case of SOMEIP event and no new samples are available
    {
        EXPECT_CALL(profile4Event->subscriber_, getSubscriptionState)
            .WillOnce(Return(pipc::pub_sub::SubscriberPublicState::kSubscribed));
        EXPECT_CALL(profile4Event->subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(1));
        EXPECT_CALL(profile4Event->subscriber_, tryReceive(_)).WillOnce(Return(false));
        EXPECT_CALL(checker_, check(_, _, _, _))
            .WillOnce(Return(com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled,
                                                      ara::com::e2e::SMState::kStateMDisabled}));

        auto result = profile4Event->GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0);
    }

    // Case 2: Check the call of E2E check/deserialize in GetNewSamples in case of SOMEIP event and new samples are available
    {
        serializedSample_->resize(16);

        EXPECT_CALL(profile4Event->subscriber_, getSubscriptionState)
            .WillOnce(Return(pipc::pub_sub::SubscriberPublicState::kSubscribed));
        EXPECT_CALL(profile4Event->subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(1)).WillOnce(Return(0));
        EXPECT_CALL(profile4Event->subscriber_, tryReceive(_))
            .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
                loanedPtr                                          = getReceivePtr();
                auto data                                          = const_cast<uint8_t*>(loanedPtr->data());
                data[binding::SomeipHeaderGen::CLIENT_ID_INDEX_H]  = 0;
                data[binding::SomeipHeaderGen::CLIENT_ID_INDEX_L]  = 0;
                data[binding::SomeipHeaderGen::PROTOCOL_INDEX]     = 1;
                data[binding::SomeipHeaderGen::INTERFACE_INDEX]    = 1;
                data[binding::SomeipHeaderGen::MESSAGE_TYPE_INDEX] = 2;
                data[binding::SomeipHeaderGen::RETURN_CODE_INDEX]  = 0;
                return true;
            });
        EXPECT_CALL(checker_, getE2EHeaderLength).WillOnce(Return(0));
        EXPECT_CALL(checker_, check(_, _, _, _))
            .WillOnce(Return(
                com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid}));
        EXPECT_CALL(deserializer_, deserialize).WillOnce(Return(true));

        auto result = profile4Event->GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 1);
    }
}

TEST_F(ProxyFunctionBehavior_CT, E2E_check_and_deserialize_in_GetNewSamples_of_S2S_event)
{
    ServiceHandle handle{DeploymentType::SOME_IP, 20U, 22U, 0U};
    someip::proxy::TestInferfaceSomeipProxy testProxy(handle);
    using S2SEventSubscriber  = com::binding_pipc::S2SEventSubscriber<10U, uint8_t>;
    S2SEventSubscriber* pImpl = dynamic_cast<S2SEventSubscriber*>(testProxy.s2sEvent.pImpl.get());
    auto s2sEvent             = reinterpret_cast<S2SEventSubscriber*>(testProxy.s2sEvent.pImpl.get());

    UniquePtr<com::e2e::testing::Mock_IE2EChecker> uniqueE2EChecker{new com::e2e::testing::Mock_IE2EChecker{}};
    pImpl->checkers_[0].checker = std::move(uniqueE2EChecker);
    auto& checker_              = static_cast<com::e2e::testing::Mock_IE2EChecker&>(*pImpl->checkers_[0].checker);

    UniquePtr<com::s2s::testing::Mock_IS2SDeserializer<uint8_t>> uniqueDeserializer{
        new com::s2s::testing::Mock_IS2SDeserializer<uint8_t>{}};
    pImpl->deserializer_ = std::move(uniqueDeserializer);
    auto& deserializer_  = static_cast<com::s2s::testing::Mock_IS2SDeserializer<uint8_t>&>(*pImpl->deserializer_);

    // Case 3: Check the call of E2E check in GetNewSamples in case of S2S event and no new samples are available
    {
        EXPECT_CALL(s2sEvent->subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(1));
        EXPECT_CALL(s2sEvent->subscriber_, tryReceive(_)).WillOnce(Return(false));
        EXPECT_CALL(checker_, check(_, _, _, _))
            .WillOnce(Return(com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled,
                                                      ara::com::e2e::SMState::kStateMDisabled}));

        auto result = s2sEvent->GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0);
    }

    // Case 4: Check the call of E2E check/deserialize in GetNewSamples in case of S2S event and new samples are available
    {
        serializedSample_->resize(8);

        EXPECT_CALL(s2sEvent->subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(1)).WillOnce(Return(0));
        EXPECT_CALL(s2sEvent->subscriber_, tryReceive(_))
            .WillOnce([&](pipc::loan::LoanedSamplePtr<const binding::SerializedSample>& loanedPtr) {
                loanedPtr = getReceivePtr();
                return true;
            });
        EXPECT_CALL(checker_, check(_, _, _, _))
            .WillOnce(Return(
                com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kOk, ara::com::e2e::SMState::kValid}));
        EXPECT_CALL(deserializer_, SetISignalData).WillOnce(Return(true));

        auto result = s2sEvent->GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 1);
    }
}
} // namespace getnewsamples
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
