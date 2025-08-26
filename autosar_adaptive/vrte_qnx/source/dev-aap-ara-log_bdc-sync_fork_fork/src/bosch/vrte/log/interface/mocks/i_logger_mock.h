//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef BOSCH_VRTE_LOG_AR_21_11_I_LOGGER_MOCK_H_
#define BOSCH_VRTE_LOG_AR_21_11_I_LOGGER_MOCK_H_

#include <gmock/gmock.h>

#include <string>

#include "bosch/vrte/log/ILogger.h"

namespace ara {
namespace log {

class LoggerMock : public bosch::vrte::log::ILogger {
   public:
    MOCK_CONST_METHOD1(IsEnabled, bool(LogLevel));
    MOCK_METHOD0(LogFatal, LogStream());
    MOCK_METHOD0(LogError, LogStream());
    MOCK_METHOD0(LogWarn, LogStream());
    MOCK_METHOD0(LogInfo, LogStream());
    MOCK_METHOD0(LogDebug, LogStream());
    MOCK_METHOD0(LogVerbose, LogStream());
    MOCK_METHOD0(GetContext, void*());
    MOCK_CONST_METHOD0(GetId, std::string());
    MOCK_CONST_METHOD0(get_impl, void*());
};
}  // namespace log
}  // namespace ara

#endif  // BOSCH_VRTE_LOG_AR_20_11_I_LOGGER_MOCK_H_
