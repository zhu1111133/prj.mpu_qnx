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
//
/// @file     log_channel.cpp
/// @brief    LogChannel class
//=====================================================================================

#include "core/log_channel.h"

#include <iostream>
#include <memory>

#include "ara/core/string_view.h"
#include "core/internal_log.h"
#include "dlt/dlt_utils.h"
#include "i_log_factory.h"
#include "log_channel.h"
#include "ara/core/abort.h"

using ara::log::LogLevel;

namespace bosch {
namespace vrte {
namespace log {

LogChannel::LogChannel(std::shared_ptr<ILogFactory> factory, ara::core::StringView id,
                       ara::core::StringView description, ara::log::LogChannelLevel channel_levels)
    : factory_(factory),
      id_(dltId(id)),
      description_(description),
      console_level_(channel_levels.console),
      remote_level_(channel_levels.remote),
      file_level_(channel_levels.file) {
#ifdef PRINT_CFG
    std::stringstream ss;
    ss << "New id=" << id_ << " lvl(console)=" << console_level_ << " lvl(remote)=" << remote_level_
       << "lvl(file)=" << file_level_ << " with description: " << description;
    DEBUG_LOG(ss.str());
#endif
    logger_ = factory_->CreateLogger(this);

    offset_ = -1;
}

LogChannel::~LogChannel() {
    if (is_registered_) {
        WARN_LOG("Logger dtor called before ara::core::Deinitialize()");
    }
}

bool LogChannel::IsEnabled(ara::log::LogLevel lvl) const noexcept {
    return (lvl <= console_level_) || (lvl <= remote_level_) || (lvl <= file_level_);
}

ara::log::LogStream LogChannel::Log(LogLevel lvl) noexcept {
    return factory_->CreateLogStream(this, lvl);
}

void LogChannel::Register(ILogSink* sink) {
    if (!IsRegistered()) {
        auto offset = sink->RegisterContext(id_, remote_level_, description_);
        if (offset) {
            offset_ = offset.Value();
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
    offset_ = offset;
}

std::int32_t LogChannel::GetOffset() const {
    return offset_;
}

void LogChannel::SetConsoleLogLevel(ara::log::LogLevel lvl) {
    console_level_ = lvl;
}

ara::log::LogLevel LogChannel::GetConsoleLogLevel() {
    return console_level_;
}

void LogChannel::SetRemoteLogLevel(ara::log::LogLevel lvl) {
    remote_level_ = lvl;
}

ara::log::LogLevel LogChannel::GetRemoteLogLevel() {
    return remote_level_;
}

void LogChannel::SetFileLogLevel(ara::log::LogLevel lvl) {
    file_level_ = lvl;
}

ara::log::LogLevel LogChannel::GetFileLogLevel() {
    return file_level_;
}

void LogChannel::SetRegistered(bool is_registered) {
    is_registered_ = is_registered;
}

bool LogChannel::IsRegistered() {
    return static_cast<bool>(is_registered_);
}

std::string LogChannel::GetId() const {
    return id_.data();
}

std::string LogChannel::GetDesc() const {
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
        ara::core::Abort("GetLogger failed since logger_ is nullptr!");
    }
    return *(logger_.get());
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
