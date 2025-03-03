//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_IExecutionClientExt.hpp
/// @brief     Mock for the IExecutionClientExt class
/// @author    Avnish kasbi
//====================================================================================

#ifndef MOCK_IEXECUTIONCLIENT_EXT_HPP_INCLUDED
#define MOCK_IEXECUTIONCLIENT_EXT_HPP_INCLUDED

#include "bosch/vrte/exm/IExecutionClientExt.hpp"

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace exm
{
class Mock_IExecutionClientExt : public bosch::vrte::exm::IExecutionClientExt
{

public:
    MOCK_CONST_METHOD0(GetExecutableVersion, const char*(void));
    MOCK_CONST_METHOD0(GetlogTraceDefaultLogLevel, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceFilePath, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceFileSize, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceLogMode, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceProcessDesc, const char*(void));
    MOCK_CONST_METHOD0(GetlogTraceProcessId, const char*(void));
    MOCK_CONST_METHOD0(GetProcessIdentifier, const char*(void));
};

} // namespace exm
} // namespace vrte
} // namespace bosch
#endif