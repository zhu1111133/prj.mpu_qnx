//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/diagnosticconversationproxyimpl_UT/diagnosticconversationproxyimpl_UT.cpp
/// @brief     Unit test of CDiagnosticConversationProxyImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CDiagnosticConversationProxyImpl class.</ts_dd>

#define STM_LOG_CONTEXT EH

#include "ara/core/core_error_domain.h"
#include "external_interfaces/diagnostic_conversation/diagnosticconversationproxyimpl.hpp"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include <condition_variable>
#include <gtest/gtest.h>
#include <mutex>

using ::testing::_;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
namespace ara
{
namespace diag
{
ara::core::Vector<ara::diag::Conversation::ConversationRef> Conversation::m_conversations;
}  // namespace diag
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{
class CDiagnosticConversationProxyImpl_UT : public ::testing::Test
{
protected:
    void SetUp() override {}
    void TearDown() override
    {
        // ara::diag::id_diagnosticconversation::proxy::DiagnosticConversationProxy::m_proxyInstance = nullptr;
        ara::diag::Conversation::m_conversations.clear();
    }

    eh::testing::CMockEventHandler m_eh;

    ara::diag::Conversation m_conversation;
};

/// <dt>Description</dt><dd>Activity Status notifier registration</dd>
/// <dt>Expected result</dt><dd>Activits Status notifier successfully registered</dd>
TEST_F(CDiagnosticConversationProxyImpl_UT, callbackRegsitration_success)
{
    ara::diag::Conversation::m_conversations.push_back(m_conversation);
    EXPECT_CALL(m_conversation, SetActivityNotifier(_)).Times(1);
    CDiagnosticConversationProxyImpl testObj(m_eh);
}

/// <dt>Description</dt><dd>Activity Status notifier registration</dd>
/// <dt>Expected result</dt><dd>Activits Status notifier registration failed. No converation instance found</dd>
TEST_F(CDiagnosticConversationProxyImpl_UT, callbackRegsitration_noInstanceFound)
{
    EXPECT_CALL(m_conversation, SetActivityNotifier(_)).Times(0);
    CDiagnosticConversationProxyImpl testObj(m_eh);
}

/// <dt>Description</dt><dd>Activity Status notification (active)</dd>
/// <dt>Expected result</dt><dd>Activity status kActive forwarded to EH</dd>
TEST_F(CDiagnosticConversationProxyImpl_UT, activityStatus_Active)
{
    std::function<void(ara::diag::ActivityStatusType)> notifier;
    ara::diag::Conversation::m_conversations.push_back(m_conversation);
    ara::core::Result<void> result{};
    EXPECT_CALL(m_conversation, SetActivityNotifier(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&notifier), ::testing::Return(result)));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAG_ACTIVITY_ACTIVE, _)).Times(1);
    CDiagnosticConversationProxyImpl testObj(m_eh);

    ASSERT_NE(nullptr, notifier);
    notifier(ara::diag::ActivityStatusType::kActive);
}

/// <dt>Description</dt><dd>Activity Status notification (inactive)</dd>
/// <dt>Expected result</dt><dd>Activity status kInactive forwarded to EH</dd>
TEST_F(CDiagnosticConversationProxyImpl_UT, activityStatus_Inactive)
{
    std::function<void(ara::diag::ActivityStatusType)> notifier;
    ara::diag::Conversation::m_conversations.push_back(m_conversation);
    ara::core::Result<void> result{};
    EXPECT_CALL(m_conversation, SetActivityNotifier(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&notifier), ::testing::Return(result)));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAG_ACTIVITY_INACTIVE, _)).Times(1);
    CDiagnosticConversationProxyImpl testObj(m_eh);

    ASSERT_NE(nullptr, notifier);
    notifier(ara::diag::ActivityStatusType::kInactive);
}

/// <dt>Description</dt><dd>Activity Status notification (invalid)</dd>
/// <dt>Expected result</dt><dd>Activity status ignored</dd>
TEST_F(CDiagnosticConversationProxyImpl_UT, activityStatus_Invalid)
{
    std::function<void(ara::diag::ActivityStatusType)> notifier;
    ara::core::Result<void>                            result{};
    ara::diag::Conversation::m_conversations.push_back(m_conversation);

    EXPECT_CALL(m_conversation, SetActivityNotifier(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&notifier), ::testing::Return(result)));

    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);
    CDiagnosticConversationProxyImpl testObj(m_eh);

    ASSERT_NE(nullptr, notifier);
    notifier(static_cast<ara::diag::ActivityStatusType>(0xFF));
}

// Test for Code coverage. No handling of event done
TEST_F(CDiagnosticConversationProxyImpl_UT, acceptEventFromEh)
{
    EXPECT_CALL(m_conversation, SetActivityNotifier(_)).Times(0);
    CDiagnosticConversationProxyImpl testObj(m_eh);
    testObj.acceptEventFromEh(0xFFFFFFFFFFFFFFFF, "");
}

// Test for Code coverage. No handling of event done
TEST_F(CDiagnosticConversationProxyImpl_UT, failedToSetActivityNotifierAtConstructor)
{
    ara::diag::Conversation::m_conversations.push_back(m_conversation);
    EXPECT_CALL(m_conversation, SetActivityNotifier(_))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));
    CDiagnosticConversationProxyImpl testObj(m_eh);
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
