//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKNOTIFICATION_HPP_INCLUDED
#define MOCKNOTIFICATION_HPP_INCLUDED

#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

recovery::NotificationConfig s_recoveryNotificationConfig;

const ara::core::String& Notification::getConfigName(void) const noexcept
{
    return k_notificationConfig.configName;
}
class MockNotification : public Notification
{
public:
    MockNotification() : Notification(s_recoveryNotificationConfig)
    {
    }

    ~MockNotification() = default;

    MOCK_METHOD(void, send, (const recovery::supervision::SupervisionErrorInfo&), ());
    MOCK_METHOD(void, cyclicTrigger, (), ());
    MOCK_METHOD(bool, isFinalTimeoutStateReached, (), (const, noexcept));
    MOCK_METHOD(void, invokeRecoveryHandler, (), ());
    MOCK_METHOD(void, verifyRecoveryHandlerResponse, (), ());
    MOCK_METHOD(void, setFinalTimeoutState, (), ());
    MOCK_METHOD(bool, initProxy, (), (noexcept(false)));
    MOCK_METHOD(bool, hasProxy, (), (const noexcept));
};

static MockNotification* s_mockNotification_p = new MockNotification;

class RecoveryProxyWrapper
{
};

Notification::Notification(const NotificationConfig& f_notificationConfig_r) :
    k_notificationConfig(f_notificationConfig_r),
    messageHeader("Notification (" + k_notificationConfig.configName + ") "),
    isNotificationConfigAvailable(true),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery))

{
}

Notification::Notification() :
    messageHeader("Notification (Dummy) "),
    isNotificationConfigAvailable(false),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery))
{
}

Notification::~Notification() = default;
Notification::Notification(Notification&&) = default;

void Notification::send(const recovery::supervision::SupervisionErrorInfo& f_executionErrorInfo_r)
{
    s_mockNotification_p->send(f_executionErrorInfo_r);
}

void Notification::cyclicTrigger(void)
{
    s_mockNotification_p->cyclicTrigger();
}

bool Notification::isFinalTimeoutStateReached(void) const noexcept
{
    return s_mockNotification_p->isFinalTimeoutStateReached();
}

void Notification::invokeRecoveryHandler(void)
{
    s_mockNotification_p->invokeRecoveryHandler();
}

void Notification::verifyRecoveryHandlerResponse(void)
{
    s_mockNotification_p->verifyRecoveryHandlerResponse();
}

bool Notification::initProxy() noexcept(false)
{
    return s_mockNotification_p->initProxy();
}

bool Notification::hasProxy() const noexcept
{
    return s_mockNotification_p->hasProxy();
}

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
