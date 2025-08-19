//====================================================================================
// C O P Y R I G H T

//-----------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      PrintVariant.hpp
/// @brief     To get the information about used variant optionsl by ExM deamon.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi
//====================================================================================

#ifndef PRINT_VARIANT_HPP_INCLUDED
#define PRINT_VARIANT_HPP_INCLUDED

#ifndef LOGGER_TYPE_PRINTF
#define LOGGER_TYPE_PRINTF 0
#endif

#ifndef LOGGER_TYPE_ARALOG
#define LOGGER_TYPE_ARALOG 0
#endif

#ifndef LOGGER_TYPE_SLOGGER
#define LOGGER_TYPE_SLOGGER 0
#endif

#ifndef LOGGER_TYPE_LOG_STD_OUT_STREAM
#define LOGGER_TYPE_LOG_STD_OUT_STREAM 0
#endif

#ifndef CONFIG_TYPE_MANUAL
#define CONFIG_TYPE_MANUAL 0
#endif

#ifndef CONFIG_TYPE_FLATBUFER
#define CONFIG_TYPE_FLATBUFER 0
#endif

#include "log/Log.hpp"

namespace exm
{
/// @brief Print the information about used variant options via logging.
/// @return  void
static void PrintVariant()
{
    if (EXM_AR_VERSION_R2111)
        log::Log(Severity::INFO, "AR version : R2111");
#else
log::Log(Severity::WARN, "AR version :  Unknown");
#endif

        // printing logger info
#if (LOGGER_TYPE_PRINTF)
    log::Log(Severity::INFO, "Logger type : PRINTF");
#elif (LOGGER_TYPE_SLOGGER)
log::Log(Severity::INFO, "Logger type : SLOGGER");
#elif (LOGGER_TYPE_ARALOG)
log::Log(Severity::INFO, "Logger type : ARALOG");
#elif (LOGGER_TYPE_LOG_STD_OUT_STREAM)
log::Log(Severity::INFO, "Logger type : LOG_STD_OUT_STREAM");
#else
log::Log(Severity::WARN, "Logger type :  Unknown");
#endif

    // printing Configuration info
#if (CONFIG_TYPE_MANUAL)
    log::Log(Severity::INFO, "Config type : MANUAL");
#elif (CONFIG_TYPE_FLATBUFFER)
log::Log(Severity::INFO, "Config type : FLATBUFFER");
#else
log::Log(Severity::WARN, "Config type :  Unknown");
#endif
}
} // namespace exm
