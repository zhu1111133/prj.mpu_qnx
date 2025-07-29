//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_CLOGGER_H_INCLUDED
#define MOCK_CLOGGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_base.h"

#ifndef STM_LOG_CONTEXT
#define STM_LOG_CONTEXT
#endif

#include "bosch/vrte/stm/logging.hpp"
#undef STM_LOG_CONTEXT

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief: Mock implementation of CLogger
class MockCLogger
{
public:
    MOCK_METHOD2(Init, void(CLogger::callback_t, CLogger::LogLevel));
};

MockCLogger* mockCLoggerPtr = nullptr;

CLogger::callback_t g_callback = nullptr;

void CLogger::Init(callback_t f_callback, LogLevel f_min) noexcept
{
    // Store callback for testing
    g_callback = f_callback;

    return mockCLoggerPtr->Init(f_callback, f_min);
}

std::string quote(const std::string& f_message)
{
    return '"' + f_message + '"';
}

CLogger::callback_t CLogger::GetCallback()
{
    return g_callback;
}

CLogger::LogLevel CLogger::GetMinLogLevel()
{
    return CLogger::LogLevel::Verbose;
}

CLogger::CLogger(CLogger::LogLevel /*f_level*/,
                 Context /*f_context*/,
                 const char* /*f_file*/,
                 int /*f_line*/,
                 const char* /*f_func*/)
{
}

CLogger::~CLogger() = default;

// Have to return m_stream to avoid core dump
std::stringstream& CLogger::getStream()
{
    return m_stream;
}

void log_callback_stdout(std::ostream& /*f_stream*/,
                         CLogger::Context /*f_context*/,
                         CLogger::LogLevel /*f_level*/,
                         const std::string& /*f_message*/)
{
}

CREATE_MOCK_INSTANCE(MockCLogger, mockCLoggerPtr);

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_CLOGGER_H_INCLUDED
