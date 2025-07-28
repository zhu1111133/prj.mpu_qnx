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
/// @file      Mock_ILog.hpp
/// @brief     Mock for the ILog class
/// @author    Denis Gurita
//====================================================================================

#ifndef MOCK_ILOG_HPP_
#define MOCK_ILOG_HPP_

#include "log/ILog.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_ILog : public log::ILog
{
public:
    MOCK_METHOD2(Log, void(const Severity severity, const log::MessageString& message));
    MOCK_METHOD0(Lock, StdReturnType());
    MOCK_METHOD0(Unlock, StdReturnType());
    MOCK_METHOD0(LogStop, void());
};

} // namespace testing
} // namespace exm

#endif
