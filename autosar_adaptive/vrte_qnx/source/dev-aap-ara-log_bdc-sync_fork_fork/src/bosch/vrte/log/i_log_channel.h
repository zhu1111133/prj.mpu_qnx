//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file     i_log_channel.h
/// @brief    LogChannel interface
//=============================================================================
#ifndef BOSCH_VRTE_LOG_I_LOG_CHANNEL_H_
#define BOSCH_VRTE_LOG_I_LOG_CHANNEL_H_

#include <memory>
#include <string>

#include "ara/log/log_stream.h"
#include "ara/core/string_view.h"
#include "bosch/vrte/log/ILogger.h"
#include "core/i_log_buffer.h"
#include "i_log_sink.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogChannel {
   public:
    ILogChannel() = default;
    
    ILogChannel(ILogChannel const&) = delete; 
    
    ILogChannel(ILogChannel&&) = delete;
    
    virtual ~ILogChannel() = default;
    
    ILogChannel& operator=(ILogChannel const&) = delete; 
    
    ILogChannel& operator=(ILogChannel&&) = delete;

    /// @brief class-specific operator new. Implemented to avoid dynamic memory allocation by using LOG internal memory
    /// pool
    /// @param size nr. of bytes to allocate
    /// @return pointer to alocated memory
    static void* operator new(size_t size, const std::nothrow_t &);

    /// @brief class-specific operator delete. Implemented to avoid dynamic memory allocation by using LOG internal
    /// memory pool
    /// @param p pointer to memory which will be freed
    static void operator delete(void* p) noexcept;

    /// @brief Check the current configured log reporting level
    ///
    /// Applications may want to check the actual configured reporting log level of certain loggers
    /// before doing log data preparation that is runtime intensive.
    ///
    /// @param[in] log_level The log level to be checked
    /// @return True if desired log level satisfies the configured reporting level
    virtual bool IsEnabled(ara::log::LogLevel lvl) const = 0;

    /// @brief Create LogStream object with severity lvl
    /// @param[in] log_level Level for new object
    virtual ara::log::LogStream Log(ara::log::LogLevel lvl) = 0;

    /// @brief Register with sink backend
    /// @param[in] sink Backend sink
    virtual void Register(ILogSink *sink) = 0;

    virtual std::int32_t GetOffset() const = 0;

    /// @brief Set offset of context
    /// @param[in] offset Offset
    virtual void SetOffset(std::int32_t offset) = 0;

    virtual ara::core::StringView GetId() const = 0;

    virtual ara::core::StringView GetDesc() const = 0;

    virtual void *GetContext() = 0;

    /// @brief set console log level
    /// @param[in] lvl loglevel
    virtual void SetConsoleLogLevel(ara::log::LogLevel lvl) = 0;

    /// @brief set remote log level
    /// @param[in] lvl loglevel
    virtual void SetRemoteLogLevel(ara::log::LogLevel lvl) = 0;

    /// @brief set file log level
    /// @param[in] lvl loglevel
    virtual void SetFileLogLevel(ara::log::LogLevel lvl) = 0;

    /// @brief get console log level
    /// @return Logger loglevel
    virtual ara::log::LogLevel GetConsoleLogLevel() = 0;

    /// @brief get remote log level
    /// @return Logger loglevel
    virtual ara::log::LogLevel GetRemoteLogLevel() = 0;

    /// @brief get file log level
    /// @return Logger loglevel
    virtual ara::log::LogLevel GetFileLogLevel() = 0;

    /// @brief get and increment message count
    /// @return Current message count
    virtual std::uint8_t ReserveMcnt() = 0;

    /// @brief get log sink
    /// @return Sink chain
    virtual std::shared_ptr<ILogSink> GetSink() const = 0;

    /// @brief set log sink
    /// @param[in] Sink chain
    virtual void setSink(std::shared_ptr<ILogSink> sink) = 0;

    /// @brief Get is_registered flag
    /// @return Boolean flag whether Logger is registered
    virtual bool IsRegistered() = 0;

    /// @brief Set is_registered flag
    /// @param[in] is_registered is_registered flag
    virtual void SetRegistered(bool is_registered) = 0;

    virtual ILogger &GetLogger() = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_CHANNEL_H_
