/*!
 * \file
 *
 * \brief      Diagnostic trace macros, functions, ...
 *
 * \details    Diagnostic trace macros, functions, ...
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2012-2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_TRACE_H_INCLUDED
#define DIA_UCORE_TRACE_H_INCLUDED
// project headers
#include "dia_core_types.h"
#include "dia_core_macros.h"

// 3rd library headers

// C++ standard library headers
#include <string>
#include <stdarg.h>

// activate the following define for more verbose traces
// #define DIA_ENABLE_DBG_TRACE

// this function will extract function name form pretty function string
// TODO: a non-pretty-function based version is needed!
#define __COMPACT_PRETTY_FUNCTION__   dia::ukernel::Logger::extractFunctionName( __FUNCTION__, __PRETTY_FUNCTION__ )

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// Assert macros
//
// Asserts are independent of trace levels and logger activation.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

// Throw a compile time error by using a static assert in case the condition is not satisfied
#define DIA_TR_FAT_ASSERT( var, ... )                                                                               \
   do                                                                                                               \
   {                                                                                                                \
      if( !( var ) )                                                                                                \
      {                                                                                                             \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, "Assert, object is null : " ## __VA_ARGS__ ); \
         static_assert( 0, "" );                                                                                    \
      }                                                                                                             \
   } while( false )

#define DIA_TR_ASSERT( var, ... )                                                                                   \
   do                                                                                                               \
   {                                                                                                                \
      if( !( var ) )                                                                                                \
      {                                                                                                             \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, "Assert, object is null : " ## __VA_ARGS__ ); \
      }                                                                                                             \
   } while( false )

/*
 * DIA_C_CTC_OPTION will be defined dependent from the compiler option BUILD_COVERAGE. If BUILD_COVERAGE is set, the define DIA_C_CTC_OPTION
 * will be also be defined and the trace macros will have another content than for production code.
 *
 * This is necessary because the tool CTC++ which is used in VRTE environment for generating the code coverage deals with these macros
 * in another way than i.E. GCOV/LCOV in Linux environment. As a result the production code trace macros would lead to more lines which are
 * not covered in case of branches which will not be covered by a unit tests and contains such trace macros. This makes the coverage reports
 * confusing and results in a lower coverage than in reality.
 * The difference between the two versions of the following macros are that the if-statements are removed from the macros, instead they are
 * located in the called methods (i.E. dia_ukernel::Logger::logFatal(...)
 * The reason why this version cannot also be used for production code is performance. The CTC_OPTION macros needs 40 times more time than the production code
 * trace macros.
 *
 * So in the case that you want to make changes or extensions on these macros, take care that you always edit both versions.
 */
#ifdef DIA_C_CTC_OPTION
DIA_PRAGMA_WARNING( "Using CTC_OPTION trace macros - do not use in production code (lower performance)" )

#define DIA_TR_FAT( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Fatal, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_ERR( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Error, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_WRN( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Warning, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_MIN( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Minimal, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF1( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info1, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF2( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info2, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF3( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info3, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF4( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info4, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF5( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_INF( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Info, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG1( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug1, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG2( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug2, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG3( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug3, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG4( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug4, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG5( ... )               dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG( ... )                dia::ukernel::Logger::logTrace( dia::ukernel::LogLevel::Debug, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_VRB1( ... )               DIA_TR_DBG1( __VA_ARGS__ )
#define DIA_TR_VRB2( ... )               DIA_TR_DBG2( __VA_ARGS__ )
#define DIA_TR_VRB3( ... )               DIA_TR_DBG3( __VA_ARGS__ )
#define DIA_TR_VRB4( ... )               DIA_TR_DBG4( __VA_ARGS__ )
#define DIA_TR_VRB5( ... )               DIA_TR_DBG5( __VA_ARGS__ )
#define DIA_TR_VRB( ... )                DIA_TR_DBG( __VA_ARGS__ )

#define DIA_TR_FAT_CTXT( ctxt, ... )     dia::ukernel::Logger::logFatalCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_ERR_CTXT( ctxt, ... )     dia::ukernel::Logger::logErrorCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_ERR( ... )         dia::ukernel::Logger::logError( "", ## __VA_ARGS__ )
#define DIA_TR_WRN_CTXT( ctxt, ... )     dia::ukernel::Logger::logWarningCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_MIN( ... )         dia::ukernel::Logger::logMinimal( "", ## __VA_ARGS__ )
#define DIA_TR_MIN_CTXT( ctxt, ... )     dia::ukernel::Logger::logMinimalCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF( ... )         dia::ukernel::Logger::logInfo( "", ## __VA_ARGS__ )
#define DIA_TR_INF_CTXT( ctxt, ... )     dia::ukernel::Logger::logInfoCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_DBG_CTXT( ctxt, ... )     dia::ukernel::Logger::logDebugCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TR_VRB_CTXT( ctxt, ... )     DIA_TR_DBG_CTXT( ctxt, __VA_ARGS__ )

// We cannot check the Level for Scope (if we use if conditions the object will be removed if we leave the if scope)
#define DIA_TR_SCOPE_OUT( ... )          dia::ukernel::Logger::logDebug( "", ## __VA_ARGS__ )
#define DIA_TR_SCOPE_OUT_MIN( ... )      dia::ukernel::Logger::logMinimal( "", ## __VA_ARGS__ )
#define DIA_TR_SCOPE( ... )              dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__ )
#define DIA_TR_SCOPE_MIN( ... )          dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, true )
#define DIA_TR_SCOPE_CTXT( ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__ )

// For a more detailed output. You have to add -dDIA_ENABLE_DBG_TRACE to your compile flags
#if defined( DIA_ENABLE_DBG_TRACE )
   #define DIA_DBG_TR_ERR( ... )              dia::ukernel::Logger::logError( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );
   #define DIA_DBG_TR_ERR_CTXT( ctxt, ... )   dia::ukernel::Logger::logErrorCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );

   #define DIA_DBG_TR_INF( ... )              dia::ukernel::Logger::logInfo( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );
   #define DIA_DBG_TR_INF_CTXT( ctxt, ... )   dia::ukernel::Logger::logInfoCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );

   #define DIA_DBG_TR_DBG( ... )              dia::ukernel::Logger::logDebug( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );
   #define DIA_DBG_TR_VRB( ... )              DIA_DBG_TR_DBG( __VA_ARGS__ )

   #define DIA_DBG_TR_DBG_CTXT( ctxt, ... )   dia::ukernel::Logger::logDebugCtxt( ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );
   #define DIA_DBG_TR_VRB_CTXT( ctxt, ... )   DIA_DBG_TR_DBG_CTXT( ctxt, __VA_ARGS__ )
#else
   #define DIA_DBG_TR_ERR( ... )
   #define DIA_DBG_TR_ERR_CTXT( ctxt, ... )

   #define DIA_DBG_TR_INF( ... )
   #define DIA_DBG_TR_INF_CTXT( ctxt, ... )

   #define DIA_DBG_TR_DBG( ... )
   #define DIA_DBG_TR_VRB( ... )
   #define DIA_DBG_TR_DBG_CTXT( ctxt, ... )
   #define DIA_DBG_TR_VRB_CTXT( ctxt, ... )
#endif // #if defined (DIA_ENABLE_DBG_TRACE)


#define DIA_TRACE_LAMBDA( ... )

#else // if DIA_C_CTC_OPTION is not defined:

// fatal traces shall be given out always if logger is active, therefore no check of log level is implemented (otherwise we would get MISRA warnings)
#define _DIA_TRACE_LAMBDA( _level, _func, ... )                               \
   do                                                                         \
   {                                                                          \
      if( dia::ukernel::Logger::isActive() )                                  \
      {                                                                       \
         dia::ukernel::LogContextID getTraceContext();                        \
         auto ctxt = getTraceContext();                                       \
         if( ( ctxt ) &&                                                      \
             dia::ukernel::Logger::isActiveContext( ctxt ) &&                 \
             ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= _level ) ) \
         {                                                                    \
            _func ## Ctxt( ctxt, "", ## __VA_ARGS__ );                        \
         }                                                                    \
      }                                                                       \
   } while( false )

#define DIA_TR_FAT( ... )                                                               \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() )                                            \
      {                                                                                 \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )

#define DIA_TR_FAT_CTXT( ctxt, ... )                                                    \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() &&                                           \
          dia::ukernel::Logger::isActiveContext( ctxt ) )                               \
      {                                                                                 \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )

#define DIA_TR_ERR( ... )                                                               \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() &&                                           \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Error ) )    \
      {                                                                                 \
         dia::ukernel::Logger::logError( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )

#define DIA_TR_LAMBDA_ERR( ... )                                                     \
   do                                                                                \
   {                                                                                 \
      if( dia::ukernel::Logger::isActive() &&                                        \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Error ) ) \
      {                                                                              \
         dia::ukernel::Logger::logError( "", ## __VA_ARGS__ );                       \
      }                                                                              \
   } while( false )

#define DIA_TR_ERR_CTXT( ctxt, ... )                                                              \
   do                                                                                             \
   {                                                                                              \
      if( dia::ukernel::Logger::isActive() &&                                                     \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                        \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Error ) ) \
      {                                                                                           \
         dia::ukernel::Logger::logError( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                           \
   } while( false )

#define DIA_TR_WRN( ... )                                                                 \
   do                                                                                     \
   {                                                                                      \
      if( dia::ukernel::Logger::isActive() &&                                             \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Warning ) )    \
      {                                                                                   \
         dia::ukernel::Logger::logWarning( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                   \
   } while( false )

#define DIA_TR_WRN_CTXT( ctxt, ... )                                                                \
   do                                                                                               \
   {                                                                                                \
      if( dia::ukernel::Logger::isActive() &&                                                       \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                          \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Warning ) ) \
      {                                                                                             \
         dia::ukernel::Logger::logWarning( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                             \
   } while( false )

#define DIA_TR_LAMBDA_MIN( ... )                                                       \
   do                                                                                  \
   {                                                                                   \
      if( dia::ukernel::Logger::isActive() &&                                          \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Minimal ) ) \
      {                                                                                \
         dia::ukernel::Logger::logMinimal( "", ## __VA_ARGS__ );                       \
      }                                                                                \
   } while( false )

#define DIA_TR_MIN( ... )                                                                 \
   do                                                                                     \
   {                                                                                      \
      if( dia::ukernel::Logger::isActive() &&                                             \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Minimal ) )    \
      {                                                                                   \
         dia::ukernel::Logger::logMinimal( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                   \
   } while( false )

#define DIA_TR_MIN_CTXT( ctxt, ... )                                                                \
   do                                                                                               \
   {                                                                                                \
      if( dia::ukernel::Logger::isActive() &&                                                       \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                          \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Minimal ) ) \
      {                                                                                             \
         dia::ukernel::Logger::logMinimal( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                             \
   } while( false )

#define DIA_TR_LAMBDA_INF( ... )                                                    \
   do                                                                               \
   {                                                                                \
      if( dia::ukernel::Logger::isActive() &&                                       \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Info ) ) \
      {                                                                             \
         dia::ukernel::Logger::logInfo( "", ## __VA_ARGS__ );                       \
      }                                                                             \
   } while( false )

#define DIA_TR_INF( ... )                                                              \
   do                                                                                  \
   {                                                                                   \
      if( dia::ukernel::Logger::isActive() &&                                          \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Info ) )    \
      {                                                                                \
         dia::ukernel::Logger::logInfo( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                \
   } while( false )

#define DIA_TRACE_LAMBDA( loglevel, ... )                                \
   do                                                                    \
   {                                                                     \
      if( dia::ukernel::Logger::isActive() &&                            \
          ( dia::ukernel::Logger::getLogLevel() >= loglevel ) )          \
      {                                                                  \
         dia::ukernel::Logger::logTrace( loglevel, "", ## __VA_ARGS__ ); \
      }                                                                  \
   }                                                                     \
   while( false )

#define DIA_TRACE_CTXT_LAMBDA( loglevel, ctxt, ... )                               \
   do                                                                              \
   {                                                                               \
      if( dia::ukernel::Logger::isActive() &&                                      \
          ( ctxt ) &&                                                              \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                         \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= loglevel ) )       \
      {                                                                            \
         dia::ukernel::Logger::logTraceCtxt( loglevel, ctxt, "", ## __VA_ARGS__ ); \
      }                                                                            \
   }                                                                               \
   while( false )


#define DIA_TR_INF_CTXT( ctxt, ... )                                                             \
   do                                                                                            \
   {                                                                                             \
      if( dia::ukernel::Logger::isActive() &&                                                    \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                       \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Info ) ) \
      {                                                                                          \
         dia::ukernel::Logger::logInfo( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                          \
   } while( false )


// VERBOSE
#define DIA_TR_DBG( ... )                                                               \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() &&                                           \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Debug ) )    \
      {                                                                                 \
         dia::ukernel::Logger::logDebug( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )
#define DIA_TR_VRB( ... )              DIA_TR_DBG( __VA_ARGS__ )

#define DIA_TR_DBG_CTXT( ctxt, ... )                                                              \
   do                                                                                             \
   {                                                                                              \
      if( dia::ukernel::Logger::isActive() &&                                                     \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                        \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Debug ) ) \
      {                                                                                           \
         dia::ukernel::Logger::logDebug( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                           \
   } while( false )
#define DIA_TR_VRB_CTXT( ctxt, ... )   DIA_TR_DBG_CTXT( ctxt, __VA_ARGS__ )

// We cannot check the Level for Scope (if we use if conditions the object will be removed if we leave the if scope)
#define DIA_TR_SCOPE_OUT( ... )                                                      \
   do                                                                                \
   {                                                                                 \
      if( dia::ukernel::Logger::isActive() &&                                        \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Debug ) ) \
      {                                                                              \
         dia::ukernel::Logger::logDebug( "", ## __VA_ARGS__ );                       \
      }                                                                              \
   } while( false )

#define DIA_TR_SCOPE_OUT_MIN( ... )                                                    \
   do                                                                                  \
   {                                                                                   \
      if( dia::ukernel::Logger::isActive() &&                                          \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Minimal ) ) \
      {                                                                                \
         dia::ukernel::Logger::logMinimal( "", ## __VA_ARGS__ );                       \
      }                                                                                \
   } while( false )

#define DIA_TR_SCOPE( ... )              dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__ )
#define DIA_TR_SCOPE_MIN( ... )          dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, true )
#define DIA_TR_SCOPE_CTXT( ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__ )

// For a more detailed output. You have to add -dDIA_ENABLE_DBG_TRACE to your compile flags
#if defined( DIA_ENABLE_DBG_TRACE )

#define DIA_DBG_TR_ERR( ... )                                                           \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() &&                                           \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Error ) )    \
      {                                                                                 \
         dia::ukernel::Logger::logError( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )

#define DIA_DBG_TR_ERR_CTXT( ctxt, ... )                                                          \
   do                                                                                             \
   {                                                                                              \
      if( dia::ukernel::Logger::isActive() &&                                                     \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                        \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Error ) ) \
      {                                                                                           \
         dia::ukernel::Logger::logError( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                           \
   } while( false )

#define DIA_DBG_TR_INF( ... )                                                          \
   do                                                                                  \
   {                                                                                   \
      if( dia::ukernel::Logger::isActive() &&                                          \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Info ) )    \
      {                                                                                \
         dia::ukernel::Logger::logInfo( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                \
   } while( false )

#define DIA_DBG_TR_INF_CTXT( ctxt, ... )                                                         \
   do                                                                                            \
   {                                                                                             \
      if( dia::ukernel::Logger::isActive() &&                                                    \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                       \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Info ) ) \
      {                                                                                          \
         dia::ukernel::Logger::logInfo( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                          \
   } while( false )

#define DIA_DBG_TR_DBG( ... )                                                           \
   do                                                                                   \
   {                                                                                    \
      if( dia::ukernel::Logger::isActive() &&                                           \
          ( dia::ukernel::Logger::getLogLevel() >= dia::ukernel::LogLevel::Debug ) )    \
      {                                                                                 \
         dia::ukernel::Logger::logDebug( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                 \
   } while( false )
#define DIA_DBG_TR_VRB( ... )                 DIA_DBG_TR_DBG( __VA_ARGS__ )

#define DIA_DBG_TR_DBG_CTXT( ctxt, ... )                                                          \
   do                                                                                             \
   {                                                                                              \
      if( dia::ukernel::Logger::isActive() &&                                                     \
          dia::ukernel::Logger::isActiveContext( ctxt ) &&                                        \
          ( dia::ukernel::Logger::getLogLevelContext( ctxt ) >= dia::ukernel::LogLevel::Debug ) ) \
      {                                                                                           \
         dia::ukernel::Logger::logDebug( __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );           \
      }                                                                                           \
   } while( false )
#define DIA_DBG_TR_VRB_CTXT( ctxt, ... )      DIA_DBG_TR_DBG_CTXT( ctxt, __VA_ARGS__ )

#else
#   define DIA_DBG_TR_ERR( ... )              do {} while( false )
#   define DIA_DBG_TR_ERR_CTXT( ctxt, ... )   do {} while( false )

#   define DIA_DBG_TR_INF( ... )              do {} while( false )
#   define DIA_DBG_TR_INF_CTXT( ctxt, ... )   do {} while( false )

#   define DIA_DBG_TR_DBG( ... )              do {} while( false )
#   define DIA_DBG_TR_VRB( ... )              do {} while( false )
#   define DIA_DBG_TR_DBG_CTXT( ctxt, ... )   do {} while( false )
#   define DIA_DBG_TR_VRB_CTXT( ctxt, ... )   do {} while( false )
#endif // #if defined (DIA_ENABLE_DBG_TRACE)

#endif // DIA_C_CTC_OPTION

#endif // DIA_UCORE_TRACE_H_INCLUDED
