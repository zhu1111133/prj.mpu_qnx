//========================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------
// [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//========================================================================================
//
/// @file     log_channel.h
/// @brief    LogChannel class
//========================================================================================
#ifndef BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_H_

#include <memory>
#include <string>

#include "ara/core/string_view.h"
#include "bosch/vrte/log/ILogStream.h"
#include "bosch/vrte/log/ILogger.h"
#include "core/config.h"
#include "core/pool_allocator.h"
#include "i_log_channel.h"
#include "i_log_factory.h"
#include "i_log_sink.h"

namespace bosch {
namespace vrte {
namespace log {

class LogChannel : public ILogChannel {
   public:
    LogChannel(std::shared_ptr<ILogFactory> factory, ara::core::StringView id, ara::core::StringView description,
               ara::log::LogChannelLevel channel_levels = ara::log::LogChannelLevel{});

    LogChannel(LogChannel const&) = delete;

    LogChannel(LogChannel&&) = delete;

    ~LogChannel() override;

    LogChannel& operator=(LogChannel const&) = delete;

    LogChannel& operator=(LogChannel&&) = delete;


    bool IsEnabled(ara::log::LogLevel lvl) const noexcept override;

    ara::log::LogStream Log(ara::log::LogLevel lvl) noexcept override;

    void Register(ILogSink* sink) override;

    std::int32_t GetOffset() const override;

    void SetOffset(std::int32_t offset) override;

    ara::core::StringView GetId() const override;

    ara::core::StringView GetDesc() const override;

    void* GetContext() noexcept override;

    void SetConsoleLogLevel(ara::log::LogLevel lvl) override;
    void SetRemoteLogLevel(ara::log::LogLevel lvl) override;
    void SetFileLogLevel(ara::log::LogLevel lvl) override;

    ara::log::LogLevel GetConsoleLogLevel() override;
    ara::log::LogLevel GetRemoteLogLevel() override;
    ara::log::LogLevel GetFileLogLevel() override;

    std::uint8_t ReserveMcnt() noexcept override;

    std::shared_ptr<ILogSink> GetSink() const noexcept override;
    void setSink(std::shared_ptr<ILogSink> sink) override;

    bool IsRegistered() override;
    void SetRegistered(bool is_registered) override;

    ILogger& GetLogger() override;

   private:
    std::unique_ptr<ILogger> logger_ = nullptr;
    std::shared_ptr<ILogFactory> factory_ = nullptr;
    std::shared_ptr<ILogSink> sink_ = nullptr;

    ara::log::internal::StringType id_;
    ara::log::internal::StringType description_;

    std::atomic<ara::log::LogLevel> console_level_;
    std::atomic<ara::log::LogLevel> remote_level_;
    std::atomic<ara::log::LogLevel> file_level_;

    /* context id to the protocol/position ids map and incremental offset */
    std::atomic_int32_t offset_;

    std::atomic<bool> is_registered_{false};
    std::atomic<std::uint8_t> mcnt_{0};

    DltContext dltContext_;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_H_
