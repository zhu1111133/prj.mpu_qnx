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

/// @file         src/lib/log/logger.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "typesdefine.hpp"
#include "logger.hpp"
#include "logcontext.hpp"
#include "logchannel.hpp"
#include <iostream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
#if 0
void Logger::init() const
{
}
#endif
void Logger::fini()
{
    if (m_writer != nullptr) {
        m_writer->stop();
        m_writer.reset();
    }
}
void Logger::write(const std::shared_ptr<LogContext>& ctx)
{
    if (m_isLevelSet && m_logLevel > ctx->getLogLevel()) {
        return;
    }
    if (m_writer != nullptr) {
        m_writer->write(ctx, *this);
    }
    else {
        writeChannels(ctx);
    }
}

void Logger::writeChannels(const std::shared_ptr<LogContext>& ctx)
{
    for (const auto& channel : m_channels) {
        channel.second->write(ctx);
    }
}

std::shared_ptr<Logger> Logger::get()
{
    static std::shared_ptr<Logger> the_logger{nullptr};
    if (nullptr == the_logger) {
        the_logger = std::make_shared<Logger>();
    }
    return the_logger;
}

void Logger::add(const std::shared_ptr<LogChannel>& channel)
{
    m_channels[channel->getChannelName()] = channel;
}

void Logger::del(const String& name)
{
    std::ignore = m_channels.erase(name);
}

void Logger::setLevel(LogLevel level)
{
    m_logLevel = level;
    m_isLevelSet = true;
    for (const auto& channel : m_channels) {
        channel.second->setLogLevel(level);
    }
}

void Logger::setWriter(const LogWriter::Ptr& writer)
{
    m_writer = writer;
}

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
