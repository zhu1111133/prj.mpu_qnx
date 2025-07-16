//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef LOGGINGMOCK_H
#define LOGGINGMOCK_H

#include <ara/log/common.h>
#include <ara/log/logger.h>

#include <cstring>

#include "LogStreamStub.h"
#include "LoggerMock.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara {
namespace log {

class LoggingMock {
   public:
    MOCK_METHOD3(CreateLogger, ara::log::Logger&(ara::core::StringView, ara::core::StringView, ara::log::LogLevel));
    MOCK_METHOD1(RegisterConnectionStateHandler, void(ConnectionStateHandler callback));
};
} /* namespace log */
} /* namespace ara */

static std::weak_ptr<ara::log::LoggingMock> loggingMock_ptr;
static ara::log::Logger loggerTesting("", "", ara::log::LogLevel::kFatal);
bool isLoggingMock_ptrNullptr(std::weak_ptr<ara::log::LoggingMock> ptr) {
    return (ptr.lock() == nullptr);
}

namespace ara {
namespace log {

Logger& CreateLogger(
    ara::core::StringView ctxId, ara::core::StringView ctxDescription,
    ara::log::LogLevel ctxDefLogLevel) noexcept  // TODO: keep default value as input will result in ambiguous
{
    return isLoggerMock_ptrNullptr(loggerMock_ptr)
               ? loggerTesting
               : loggingMock_ptr.lock()->CreateLogger(ctxId, ctxDescription, ctxDefLogLevel);
}

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription) noexcept {
    ara::log::LogLevel ctxDefLogLevel = ara::log::LogLevel::kWarn;
    return isLoggerMock_ptrNullptr(loggerMock_ptr)
               ? loggerTesting
               : loggingMock_ptr.lock()->CreateLogger(ctxId, ctxDescription, ctxDefLogLevel);
}

void RegisterConnectionStateHandler(ConnectionStateHandler callback) noexcept {
    loggingMock_ptr.lock()->RegisterConnectionStateHandler(callback);
}

} /* namespace log */
} /* namespace ara */

#endif  // LOGGING_H
