//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef ARA_LOG_MOCK_LOGGERMOCK_H_INCLUDED
#define ARA_LOG_MOCK_LOGGERMOCK_H_INCLUDED

#include <ara/core/string_view.h>
#include <ara/log/common.h>
#include <ara/log/log_stream.h>
#include <ara/log/logger.h>
#include <bosch/vrte/log/ILogger.h>
#include <gmock/gmock.h>

namespace ara {
namespace log {

Logger::Logger(const ara::core::StringView& ctxId, const ara::core::StringView& ctxDescription,
               LogLevel ctxDefLogLevel) {
    (void)ctxId;
    (void)ctxDescription;
    (void)ctxDefLogLevel;
}

class LoggerMock : public bosch::vrte::log::ILogger {
   public:
    MOCK_CONST_METHOD1(IsEnabled, bool(LogLevel));
    MOCK_METHOD0(LogFatal, LogStream());
    MOCK_METHOD0(LogError, LogStream());
    MOCK_METHOD0(LogWarn, LogStream());
    MOCK_METHOD0(LogInfo, LogStream());
    MOCK_METHOD0(LogDebug, LogStream());
    MOCK_METHOD0(LogVerbose, LogStream());
    MOCK_METHOD0(GetContext, void*());
    MOCK_CONST_METHOD0(GetId, std::string());
    MOCK_CONST_METHOD0(get_impl, void*());
};
}  // namespace log
}  // namespace ara

static std::weak_ptr<ara::log::LoggerMock> loggerMock_ptr;

bool isLoggerMock_ptrNullptr(std::weak_ptr<ara::log::LoggerMock> ptr) {
    return (ptr.lock() == nullptr);
}

namespace bosch {
namespace vrte {
namespace log {
void* ILogger::operator new(size_t size, const std::nothrow_t &) {
    return ::operator new(size);
}

void ILogger::operator delete(void* p) {
    ::operator delete(p);
}
}  // namespace log
}  // namespace vrte
}  // namespace bosch
namespace ara {
namespace log {

LogStream Logger::LogFatal() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kFatal, *this)
                                                   : loggerMock_ptr.lock()->LogFatal();
}
LogStream Logger::LogError() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kError, *this)
                                                   : loggerMock_ptr.lock()->LogError();
}
LogStream Logger::LogWarn() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kWarn, *this)
                                                   : loggerMock_ptr.lock()->LogWarn();
}
LogStream Logger::LogInfo() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kInfo, *this)
                                                   : loggerMock_ptr.lock()->LogInfo();
}
LogStream Logger::LogDebug() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kDebug, *this)
                                                   : loggerMock_ptr.lock()->LogDebug();
}
LogStream Logger::LogVerbose() noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? LogStream(LogLevel::kVerbose, *this)
                                                   : loggerMock_ptr.lock()->LogVerbose();
}

bool Logger::IsEnabled(LogLevel logLevel) const noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? true : loggerMock_ptr.lock()->IsEnabled(logLevel);
}

void* Logger::GetContext() {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? nullptr : loggerMock_ptr.lock()->GetContext();
}

std::string Logger::GetId() const noexcept {
    return isLoggerMock_ptrNullptr(loggerMock_ptr) ? std::string("default stubs string")
                                                   : loggerMock_ptr.lock()->GetId();
}
}  // namespace log
}  // namespace ara

#endif  // ARA_LOG_MOCK_LOGGERMOCK_H_INCLUDED
