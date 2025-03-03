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

/// @file       Debug.hpp
/// @brief      Debug framework: set of macros that can be used for internal debugging.
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef DEBUG_HPP_INCLUDED
#define DEBUG_HPP_INCLUDED

#include "log/Log.hpp"

#define DEBUG_LEVEL_NONE    (-1) ///<   DEBUG_LEVEL_NONE : Debug disabled
#define DEBUG_LEVEL_DEBUG   (0)  ///<    DEBUG_LEVEL_DEBUG : debug information
#define DEBUG_LEVEL_ERRORS  (1)  ///<    DEBUG_LEVEL_ERRORS : Debug level show errors
#define DEBUG_LEVEL_WARNING (2)  ///<    DEBUG_LEVEL_WARNING : debug level show warnings and errors
#define DEBUG_LEVEL_INFO    (3)  ///<    DEBUG_LEVEL_INFO : debug level all above

/// @brief    DEBUG_LEVEL : debug level information
#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL DEBUG_LEVEL_NONE
#endif

/// @brief    DEBUG_DEBUG : Macro to collect debug information in given format
#if (DEBUG_LEVEL >= DEBUG_LEVEL_DEBUG)
#define DEBUG_DEBUG(msg)   exm::log::Log(exm::Severity::DEBUG, msg)
#define DEBUG_DEBUG_F(msg) exm::log::Log(exm::Severity::DEBUG, msg)
#else
#define DEBUG_DEBUG(msg)
#define DEBUG_DEBUG_F(msg)
#endif

/// @brief    DEBUG_ERROR : A critical error
#if (DEBUG_LEVEL >= DEBUG_LEVEL_ERRORS)
#define DEBUG_ERROR(msg)   exm::log::Log(exm::Severity::ERROR, msg)
#define DEBUG_ERROR_F(msg) exm::log::Log(exm::Severity::ERROR, msg)
#else
#define DEBUG_ERROR(msg)
#define DEBUG_ERROR_F(msg)
#endif

/// @brief    DEBUG_WARNING : A non-critical error, may  be useful to debug
#if (DEBUG_LEVEL >= DEBUG_LEVEL_WARNING)
#define DEBUG_WARNING(msg)   exm::log::Log(exm::Severity::WARN, msg)
#define DEBUG_WARNING_F(msg) exm::log::Log(exm::Severity::WARN, msg)
#else
#define DEBUG_WARNING(msg)
#define DEBUG_WARNING_F(msg)
#endif

/// @brief    DEBUG_INFO : Macro to collect debug information in given format
#if (DEBUG_LEVEL >= DEBUG_LEVEL_INFO)
#define DEBUG_INFO(msg)   exm::log::Log(exm::Severity::INFO, msg)
#define DEBUG_INFO_F(msg) exm::log::Log(exm::Severity::INFO, msg)
#else
#define DEBUG_INFO(msg) \
    do                  \
    {                   \
    } while (false)
#define DEBUG_INFO_F(msg) \
    do                    \
    {                     \
    } while (false)
#endif

#endif // DEBUG_HPP_INCLUDED
