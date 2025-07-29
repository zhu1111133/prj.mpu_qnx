//=============================================================================
// C O P Y R I G H T

//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      PrintVariant.hpp
/// @brief     To get the information about used variant optionsl by ExM deamon.
/// @copyright Robert Bosch GmbH 2018
/// @author    Avnish Kasbi
//=============================================================================

#ifndef PRINT_VARIANT_HPP_INCLUDED
#define PRINT_VARIANT_HPP_INCLUDED

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif

#ifndef EXM_AR_VERSION_R1911
#define EXM_AR_VERSION_R1911 0
#endif

#ifndef EXM_AR_VERSION_R1810
#define EXM_AR_VERSION_R1810 0
#endif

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

#ifndef CONFIG_TYPE_ECUCFG
#define CONFIG_TYPE_ECUCFG 0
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
        //printing AR version
#if (EXM_AR_VERSION_R2011)
        log::Log(Severity::INFO, "AR version : R2011");
#elif (EXM_AR_VERSION_R1911)
        log::Log(Severity::INFO, "AR version : R1911");
#elif (EXM_AR_VERSION_R1810)
        log::Log(Severity::INFO, "AR version : R1810");
#elif (EXM_AR_VERSION_R2111)
        log::Log(Severity::INFO, "AR version : R2111");
#else
        log::Log(Severity::WARN, "AR version :  Unknown");
#endif

        //printing logger info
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

        //printing Configuration info    
#if (CONFIG_TYPE_MANUAL)
        log::Log(Severity::INFO, "Config type : MANUAL");            
#elif (CONFIG_TYPE_ECUCFG)
        log::Log(Severity::INFO, "Config type : ECUCFG");
#elif (CONFIG_TYPE_FLATBUFFER)
        log::Log(Severity::INFO, "Config type : FLATBUFFER");        
#else
        log::Log(Severity::WARN, "Config type :  Unknown");
#endif

    }
}

#endif