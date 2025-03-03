//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2020-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================
//
/// @file     log_channel.cpp
/// @brief    LogChannel class
//===============================================================================================

#include "core/log_channel.h"

#include <iostream>
#include <memory>

#include "ara/core/abort.h"
#include "ara/core/string_view.h"
#include "core/internal_log.h"
#include "core/matcher_operators.h"
#include "i_log_factory.h"
#include "log_channel.h"

using ara::log::LogLevel;

namespace bosch {
namespace vrte {
namespace log {

void* ILogChannel::operator new(size_t size, const std::nothrow_t&) {
    return ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().allocate(size);
}

void ILogChannel::operator delete(void* p) noexcept {
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deallocate(p);
}
// RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because the value should not be set in other classes.", true)
LogChannel::LogChannel(std::shared_ptr<ILogFactory> factory, ara::core::StringView id,
                       ara::core::StringView description, ara::log::LogChannelLevel channel_levels)
    : ILogChannel(),
      factory_(factory),
      id_(ara::log::internal::dltId(id)),
      description_(description),
      console_level_(channel_levels.console),
      remote_level_(channel_levels.remote),
      file_level_(channel_levels.file),
      offset_(-1),
      dltContext_{} {
#ifdef PRINT_CFG
    // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "This is intentional because it is used in developer logs.", true)
    DEBUG_LOG("New id=" << id_ << " lvl(console)=" << console_level_ << " lvl(remote)=" << remote_level_
    // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "This is intentional because it is used in developer logs.", true)
                        << "lvl(file)=" << file_level_ << " with description: " << description);
#endif
    logger_ = factory_->CreateLogger(this);
}

LogChannel::~LogChannel() {
    if (is_registered_) {
        WARN_LOG("Logger dtor called before ara::core::Deinitialize()");
    }
}

#ifdef PRINT_LOGLEVEL
ara::log::internal::StringType LogLevelToString(ara::log::LogLevel lvl) {
    ara::log::internal::StringType level_str = "";

    switch (lvl) {
        case ara::log::LogLevel::kOff:
            level_str = "Off";
            break;
        case ara::log::LogLevel::kFatal:
            level_str = "Fatal";
            break;
        case ara::log::LogLevel::kError:
            level_str = "Error";
            break;
        case ara::log::LogLevel::kWarn:
            level_str = "Warn";
            break;
        case ara::log::LogLevel::kInfo:
            level_str = "Info";
            break;
        case ara::log::LogLevel::kDebug:
            level_str = "Debug";
            break;
        case ara::log::LogLevel::kVerbose:
            level_str = "Verbose";
            break;
    }
    return level_str;
}
#endif

bool LogChannel::IsEnabled(ara::log::LogLevel lvl) const noexcept {
    // Check if the input log level is lower than any of the default log levels
    bool is_enabled = (lvl <= console_level_) || (lvl <= remote_level_) || (lvl <= file_level_);

#ifdef PRINT_LOGLEVEL
    // Print the log levels for console, remote, and file
    DEBUG_LOG(" Log message level: " << LogLevelToString(lvl) << ", Console Level: " << LogLevelToString(console_level_)
                                     << ", Remote Level: " << LogLevelToString(remote_level_)
                                     << ", File Level: " << LogLevelToString(file_level_)
                                     << ", is_enabled : " << (is_enabled ? "true" : "false") << "\n");
#endif

    return is_enabled;
}

ara::log::LogStream LogChannel::Log(LogLevel lvl) noexcept {
    return factory_->CreateLogStream(this, lvl);
}

void LogChannel::Register(ILogSink* sink) {
    if (sink == nullptr) {
        ERROR_LOG("get argument failed since pointer is nullptr.");
        return;
    }
    if (!IsRegistered()) {
        auto offset = sink->RegisterContext(id_, remote_level_, description_);
        if (offset.HasValue()) {
            offset_.store(offset.Value(), std::memory_order_relaxed);
            SetRegistered(true);
        } else {
            ERROR_LOG(offset.Error().Message().data());
        }
    }
}

void LogChannel::setSink(std::shared_ptr<ILogSink> sink) {
    sink_ = sink;
}

std::shared_ptr<ILogSink> LogChannel::GetSink() const noexcept {
    return sink_;
}

void LogChannel::SetOffset(std::int32_t offset) {
    offset_.store(offset, std::memory_order_relaxed);
}

std::int32_t LogChannel::GetOffset() const {
    return offset_.load(std::memory_order_relaxed);
}

void LogChannel::SetConsoleLogLevel(ara::log::LogLevel lvl) {
    console_level_.store(lvl, std::memory_order_relaxed);
}

ara::log::LogLevel LogChannel::GetConsoleLogLevel() {
    return console_level_.load(std::memory_order_relaxed);
}

void LogChannel::SetRemoteLogLevel(ara::log::LogLevel lvl) {
    remote_level_.store(lvl, std::memory_order_relaxed);
}

ara::log::LogLevel LogChannel::GetRemoteLogLevel() {
    return remote_level_.load(std::memory_order_relaxed);
}

void LogChannel::SetFileLogLevel(ara::log::LogLevel lvl) {
    file_level_.store(lvl, std::memory_order_relaxed);
}

ara::log::LogLevel LogChannel::GetFileLogLevel() {
    return file_level_.load(std::memory_order_relaxed);
}

void LogChannel::SetRegistered(bool is_registered) {
    is_registered_ = is_registered;
}

bool LogChannel::IsRegistered() {
    return static_cast<bool>(is_registered_);
}

ara::core::StringView LogChannel::GetId() const {
    return id_.data();
}

ara::core::StringView LogChannel::GetDesc() const {
    return description_.data();
}

void* LogChannel::GetContext() noexcept {
    return &dltContext_;
}

std::uint8_t LogChannel::ReserveMcnt() noexcept {
    return mcnt_++;
}

ILogger& LogChannel::GetLogger() {
    if (!logger_) {
        ara::core::Abort("[ARA::LOG][LIB] GetLogger failed since logger_ is nullptr!");
    }
    return *(logger_.get());
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
