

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

/// @file         src/lib/log/consolechannel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CONSOLECHANNEL_HPP
#define CONSOLECHANNEL_HPP

#include "logchannel.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class ConsoleChannel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;

    /// Explicit parameterized constructor
    explicit ConsoleChannel() noexcept = default;

    explicit ConsoleChannel(const String& name = "ConsoleChannel", LogLevel level = LogLevel::LTrace);
    /// Copy Semantics
    ConsoleChannel(const ConsoleChannel&) = default;
    /// Move Semantics
    ConsoleChannel(ConsoleChannel&& that) noexcept = default;
    /// Copy Semantics
    ConsoleChannel& operator=(const ConsoleChannel& that) = default;
    /// Move Semantics
    ConsoleChannel& operator=(ConsoleChannel&&) = default;

    void write(const std::shared_ptr<LogContext>& ctx) override;

public:
    /// Virtual destructor
    ~ConsoleChannel() override = default;

private:
    std::mutex m_logMutex{};  /// logMutex
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //CONSOLECHANNEL_HPP
