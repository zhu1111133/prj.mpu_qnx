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

#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_

#include "mocks/ara/log/Mock_Logger.hpp"

namespace ara
{
namespace log
{
inline namespace mockin
{
using Logger = mock::ara::log::Mock_Logger;

inline Logger& CreateLogger(const char*, const char*)
{
    return mock::ara::log::createLoggerInstance->CreateLogger();
}
} // namespace mockin
} // namespace log
} // namespace ara

#endif