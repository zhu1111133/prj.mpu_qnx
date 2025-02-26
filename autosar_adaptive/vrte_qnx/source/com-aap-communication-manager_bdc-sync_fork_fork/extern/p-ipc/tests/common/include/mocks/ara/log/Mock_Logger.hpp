//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_ARA_LOG_MOCK_LOGGER_HPP
#define PIPC_ARA_LOG_MOCK_LOGGER_HPP

#include <gmock/gmock.h>
#include <string>

namespace mock
{
namespace ara
{
namespace log
{
class Mock_LogStream
{
public:
    MOCK_METHOD(void, WithLocation_, (std::string, int));
    Mock_LogStream& WithLocation(std::string file, int line)
    {
        WithLocation_(file, line);
        return *this;
    }

    MOCK_METHOD(void, operatorInsert_, ());
    template<typename T>
    Mock_LogStream& operator<<(const T&)
    {
        operatorInsert_();
        return *this;
    }
};

class Mock_Logger
{
public:
    MOCK_METHOD(Mock_LogStream&, LogFatal, ());
    MOCK_METHOD(Mock_LogStream&, LogError, ());
    MOCK_METHOD(Mock_LogStream&, LogWarn, ());
    MOCK_METHOD(Mock_LogStream&, LogInfo, ());
    MOCK_METHOD(Mock_LogStream&, LogDebug, ());
    MOCK_METHOD(Mock_LogStream&, LogVerbose, ());
};

class Mock_CreateLogger
{
public:
    MOCK_METHOD(Mock_Logger&, CreateLogger, ());
};

Mock_CreateLogger* createLoggerInstance;

} // namespace log
} // namespace ara
} // namespace mock

#endif