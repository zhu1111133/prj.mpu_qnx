//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2020-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file logger.cpp
/// @brief This file contains the DLT context abstraction for the logging API.
//==============================================================================

#include "ara/log/logger.h"

#include <cassert>
#include <iostream>
#include <memory>

#include "core/pool_allocator.h"
#include "i_log_channel.h"

using bosch::vrte::log::ILogChannel;

namespace bosch {
namespace vrte {
namespace log {
void* ILogger::operator new(size_t size, const std::nothrow_t&) {
    return ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().allocate(size);
}

void ILogger::operator delete(void* p) {
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deallocate(p);
}
}  // namespace log
}  // namespace vrte
}  // namespace bosch

namespace ara {
namespace log {

Logger::Logger(ILogChannel* log_channel) : bosch::vrte::log::ILogger(), log_channel_{log_channel} {
}

std::string Logger::GetId() const noexcept {
    return log_channel_->GetId().data();
}

LogStream Logger::LogFatal() noexcept {
    return log_channel_->Log(LogLevel::kFatal);
}

LogStream Logger::LogError() noexcept {
    return log_channel_->Log(LogLevel::kError);
}

LogStream Logger::LogWarn() noexcept {
    return log_channel_->Log(LogLevel::kWarn);
}

LogStream Logger::LogInfo() noexcept {
    return log_channel_->Log(LogLevel::kInfo);
}

LogStream Logger::LogDebug() noexcept {
    return log_channel_->Log(LogLevel::kDebug);
}

LogStream Logger::LogVerbose() noexcept {
    return log_channel_->Log(LogLevel::kVerbose);
}

bool Logger::IsEnabled(LogLevel logLevel) const noexcept {
    return log_channel_->IsEnabled(logLevel);
}

void* Logger::GetContext() {
    return log_channel_->GetContext();
}

}  // namespace log
}  // namespace ara
