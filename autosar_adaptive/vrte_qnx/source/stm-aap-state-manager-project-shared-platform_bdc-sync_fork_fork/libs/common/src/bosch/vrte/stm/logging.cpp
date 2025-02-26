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
/// @file      libs/common/src/bosch/vrte/stm/logging.cpp
/// @brief     STM Generic Version Information (Implementation)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <iostream>

namespace bosch
{
namespace vrte
{
namespace stm
{

/*RULECHECKER_comment(2, 2, check_static_object_dynamic_initialization,
"true but not defect - std::mutex and std::function c'tor is not a constexpr and noexcept", true_no_defect);*/
CLogger::callback_t CLogger::m_callback{};
std::mutex          CLogger::m_callbackMutex{};
CLogger::LogLevel   CLogger::m_minLogLevel{CLogger::LogLevel::Verbose};

String quote(const String& f_message)
{
    return "\"" + String(f_message) + "\"";
}

String quote(const char* f_message)
{
    return "\"" + String(f_message) + "\"";
}

void CLogger::Init(callback_t f_callback, LogLevel f_min) noexcept
{
    std::lock_guard<std::mutex> lock{m_callbackMutex};
    m_callback    = f_callback;
    m_minLogLevel = f_min;
}

CLogger::callback_t CLogger::GetCallback()
{
    std::lock_guard<std::mutex> lock{m_callbackMutex};
    return m_callback;
}

CLogger::LogLevel CLogger::GetMinLogLevel()
{
    std::lock_guard<std::mutex> lock{m_callbackMutex};
    return m_minLogLevel;
}

CLogger::CLogger(LogInfo f_info)
    : m_context(f_info.context)
    , m_level(f_info.level)
    , m_stream{}
    , m_appendix{}
{
    // Strip path from file name.
    const char* filename{"none"};
    const char* function{"none"};
    if (f_info.file != nullptr)
    {
        filename = f_info.file;
        const char* filenameStr{strrchr(filename, '/')};
        if (filenameStr)
        {
            filename = filenameStr;
        }
    }
    if (f_info.func != nullptr)
    {
        function = f_info.func;
    }
    char stringBufferForLine[SimpleStringStream<>::MaxLogNumSizeAsCharBuflen];
    static_cast<void>(snprintf(stringBufferForLine, SimpleStringStream<>::MaxLogNumSizeAsChar, "%d", f_info.line));
    stringBufferForLine[SimpleStringStream<>::MaxLogNumSizeAsChar] = '\0';

    m_appendix << "(" << filename << ":" << stringBufferForLine << "," << function << ")";
}

SimpleStringStream<CLogger::MaxLogMsgSize>& CLogger::getStream()
{
    return m_stream;
}

CLogger::~CLogger()
{
    // Add the previously calculated appendix.
    m_stream << m_appendix.c_str();
    std::lock_guard<std::mutex> lock{m_callbackMutex};
    if ((m_callback != nullptr) && (m_level <= m_minLogLevel))
    {
        m_callback(m_context, m_level, m_stream.c_str());
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
