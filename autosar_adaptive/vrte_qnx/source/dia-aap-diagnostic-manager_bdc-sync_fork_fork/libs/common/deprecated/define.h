//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


#ifndef RB_DM_COMMON_DEFINE_H_
#define RB_DM_COMMON_DEFINE_H_

#include <string>
#include <assert.h>

#include "logger.h"


const std::string TAG_P  = "DIAGNOSTIC_MANAGER";
const std::string TAG_AP = "ARA-DIAGNOSTIC_MANAGER";
const std::string NOTAG  = "";


//#define NDEBUG //to disable debug, else enabled

/**
 * NDEBUG is generally defined in the Release Mode
 * In ReleaseWithDebugInfo, not sure, therefore below macros may behave different than expected
 * todo(tve5cob) - later, to be fixed.
 */


#ifdef NDEBUG
#define LOG_ASSERT(var) ((void)0)
#else
#define LOG_ASSERT(var) \
	if (!var) { LOG_DEBUG("assert, object is null !"); static_assert(0,"");}
#endif


#ifdef NDEBUG
#define LOG_ASSERT_MSG(var, mssg) ((void)0)
#else
#define LOG_ASSERT_MSG(condition, mssg) \
	if (!var) { LOG_DEBUG("assert, object is null ( ", mssg, " ) !"); static_assert(0,""); }
#endif


/**
 * Logging Shorthands
 */
#ifdef R_TRACE_ON
    #define LOG_DEBUG(...) ((void)0)
    #define LOG_INFO(...)  ::Logger::Log(::Logger::INFO, NOTAG, __VA_ARGS__)
    #define LOG_WARN(...)  ::Logger::Log(::Logger::WARN, NOTAG, __VA_ARGS__)
    #define LOG_FATAL(...) ::Logger::Log(::Logger::FATAL, NOTAG, __VA_ARGS__)
    #define LOG_ERROR(...) ::Logger::Log(::Logger::ERROR, NOTAG, __VA_ARGS__)
#else
    #define LOG_DEBUG(...) ::Logger::Log(::Logger::DBG, NOTAG, __VA_ARGS__)
    #define LOG_INFO(...)  ::Logger::Log(::Logger::INFO, NOTAG, __VA_ARGS__)
    #define LOG_WARN(...)  ::Logger::Log(::Logger::WARN, NOTAG, __VA_ARGS__)
    #define LOG_FATAL(...) ::Logger::Log(::Logger::FATAL, NOTAG, __VA_ARGS__)
    #define LOG_ERROR(...) ::Logger::Log(::Logger::ERROR, NOTAG, __VA_ARGS__)
#endif

//interface logging
#define LOG_INTERFACE()        ::Logger::Log(::Logger::INFO, TAG_P, __FUNCTION__)
#define LOG_INTERFACE_MSG(...) ::Logger::Log(::Logger::INFO, TAG_P, __VA_ARGS__)

//adaptive-interface logging
#define LOG_AP_INTERFACE()        ::Logger::Log(::Logger::INFO, TAG_AP, __FUNCTION__)
#define LOG_AP_INTERFACE_MSG(...) ::Logger::Log(::Logger::INFO, TAG_AP, __VA_ARGS__)


#endif  // RB_PERM_COMMON_DEFINE_H_
