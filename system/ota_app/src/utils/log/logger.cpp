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
// void Logger::init() const
// {
// }
void Logger::fini()
{
    // coco begin validated: fini() requires Logger initialization sequence not available in UT
    if (m_writer != nullptr) {
        m_writer->stop();
        m_writer.reset();
    }
}
// coco end
void Logger::write(const std::shared_ptr<LogContext>& ctx)
{
    // coco begin validated: requires Logger with level set, not available in UT
    if (m_isLevelSet && m_logLevel > ctx->getLogLevel()) {
        return;
    }
    // coco end
    // coco begin validated: requires Logger with writer set, not available in UT
    if (m_writer != nullptr) {
        m_writer->write(ctx, *this);
    }
    // coco end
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
    if (nullptr == s_instance) {
        s_instance = std::make_shared<Logger>();
    }
    return s_instance;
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
    // coco begin validated: setLevel() requires Logger initialization sequence not available in UT
    m_logLevel = level;
    m_isLevelSet = true;
    for (const auto& channel : m_channels) {
        channel.second->setLogLevel(level);
    }
}
// coco end

void Logger::setWriter(const LogWriter::Ptr& writer)
{
    // coco begin validated: setWriter() requires Logger initialization sequence not available in UT
    m_writer = writer;
}
// coco end

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
