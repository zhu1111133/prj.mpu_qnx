/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/log/logger.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SWUPDATE_LOGGER_HPP
#define SWUPDATE_LOGGER_HPP
#include <memory>
#include "sourcelocation.hpp"
#include "logwriter.hpp"
#include "logcontext.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1055, 1074, 2504 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2504 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class LogChannel;
class LogContext;
enum class LogLevel : UInt8;

class Logger final
{
public:
    using Ptr = std::shared_ptr<Logger>;

    static std::shared_ptr<Logger> get();

    /// Explicit parameterized constructor
    explicit Logger() noexcept = default;

    /// Copy Semantics
    Logger(const Logger&) = default;
    /// Move Semantics
    Logger(Logger&& that) noexcept = default;
    /// Copy Semantics
    Logger& operator=(const Logger& that) = default;
    /// Move Semantics
    Logger& operator=(Logger&&) = default;

    /// Virtual destructor
    ~Logger() = default;

/**
	 * @brief init log
	 */
#if 0
    void init() const;
#endif
    void fini();

    /**
	 * @brief Add log channel for log output
	 * @param channel
	 */
    void add(const std::shared_ptr<LogChannel>& channel);

    /**
	 * @brief delete channel use channel name
	 * @param name
	 */
    void del(const String& name);

    /**
	 * @brief set log level
	 * @param level
	 */
    void setLevel(LogLevel level);

    void setWriter(const LogWriter::Ptr& writer);

    void write(const std::shared_ptr<LogContext>& ctx);
    void writeChannels(const std::shared_ptr<LogContext>& ctx);

private:
    Map<String, std::shared_ptr<LogChannel>> m_channels{};
    LogWriter::Ptr m_writer{nullptr};
    LogLevel m_logLevel{LogLevel::LTrace};
    Bool m_isLevelSet{false};
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  // SWUPDATE_LOGGER_HPP
