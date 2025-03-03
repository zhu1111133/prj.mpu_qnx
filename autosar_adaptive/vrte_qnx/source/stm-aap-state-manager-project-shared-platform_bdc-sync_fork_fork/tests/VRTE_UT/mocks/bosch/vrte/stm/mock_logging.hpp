//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_logging.hpp
/// @brief     Mock for class "CLogger"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_LOGGING_HPP_INCLUDED
#define MOCK_LOGGING_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#ifndef STM_LOG_CONTEXT
#define STM_LOG_CONTEXT ALL
#endif
#include "bosch/vrte/stm/logging.hpp"
#undef STM_LOG_CONTEXT

#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{

CLogger::callback_t g_callback = nullptr;

class Mock_CLogger
{
public:
    MOCK_METHOD2(Init, void(CLogger::callback_t, CLogger::LogLevel));
    MOCK_METHOD3(trace, void(CLogger::Context, CLogger::LogLevel, const std::string& message));
};

Mock_CLogger* g_mockCLogger = nullptr;

String quote(const String& f_message)
{
    return "\"" + String(f_message.c_str()) + "\"";
}

String quote(const char* f_message)
{
    return "\"" + String(f_message) + "\"";
}

#ifdef STM_SAFE_MEMORY_ALLOCATOR
std::string quote(const std::string& f_message)
{
    return "\"" + f_message + "\"";
}
#endif

void CLogger::Init(callback_t f_callback, LogLevel f_min) noexcept
{
    g_callback = f_callback;
    return g_mockCLogger->Init(f_callback, f_min);
}

CLogger::callback_t CLogger::GetCallback()
{
    return g_callback;
}

CLogger::LogLevel CLogger::GetMinLogLevel()
{
    return CLogger::LogLevel::Verbose;
}

CLogger::CLogger(LogInfo f_info)
    : m_context(f_info.context)
    , m_level(f_info.level)
{
    // Strip path from file name.
    const char* filename = "none";
    const char* function = "none";
    if (f_info.file != nullptr)
    {
        filename                = f_info.file;
        const char* filenameStr = strrchr(filename, '/');
        if (filenameStr)
        {
            filename = filenameStr;
        }
    }
    if (f_info.func != nullptr)
    {
        function = f_info.func;
    }
    char buffer[24];
    snprintf(buffer, 24, "%d", f_info.line);

    m_appendix << "(" << filename << ":" << buffer << "," << function << ")";
}

SimpleStringStream<CLogger::MaxLogMsgSize>& CLogger::getStream()
{
    return m_stream;
}

CLogger::~CLogger()
{
    // Add the previously calculated appendix.
    m_stream << m_appendix.c_str();
    if (g_callback)
    {
        g_callback(m_context, m_level, m_stream.c_str());
    }
    g_mockCLogger->trace(m_context, m_level, m_stream.c_str());
}

CREATE_MOCK_INSTANCE(Mock_CLogger, g_mockCLogger);

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_LOGGING_HPP_INCLUDED
