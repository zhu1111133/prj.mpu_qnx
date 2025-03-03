/*!
 * \file
 *
 * \brief      Diagnostic trace entry point (select for CTC special macros)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
// #define __CTC__

/*
 * __CTC__ will be defined automatically if Testwell CTC++ code instrumentation is activated or dependent from the compiler option BUILD_COVERAGE.
 * If BUILD_COVERAGE is set to "gcov", the define __CTC__ will also be defined and the trace macros will have another content than for production code.
 *
 * This is necessary because the tool CTC++ used for generating code coverage information deals with these macros
 * in another way than e.g. GCOV/LCOV in Linux environments. As a result the production code trace macros would lead to more lines which are
 * not covered in case of branches which will not be covered by a unit tests and contains such trace macros. This makes the coverage reports
 * confusing and results in a lower coverage than in reality.
 * The difference between the two versions of the following macros are that the if-statements are removed from the macros, instead they are
 * located in the called methods (e.g. dia_ukernel::Logger::logFatal(...)
 * The reason why this version cannot also be used for production code is performance. The CTC_OPTION macros needs 40 times more time than the production code
 * trace macros.
 *
 * So in the case that you want to make changes or extensions on these macros, take care that you always edit both versions.
 */
#ifdef __CTC__
   #include <dia_traceMacroCtc.h>
#else // __CTC__
   #include <dia_traceMacro.h>
#endif // __CTC__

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
// to support single parameter and multiple parameters
#define DIA_TR_FAT_ASSERT( ... )   DIA_TR_FAT_ASSERT_BASE( __VA_ARGS__, "" )
#define DIA_TR_FAT_ASSERT_BASE( var, ... )                                                                           \
   do                                                                                                                \
   {                                                                                                                 \
      if( !( var ) )                                                                                                 \
      {                                                                                                              \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, "Assert, object is null : ", ## __VA_ARGS__ ); \
         static_assert( 0, "" );                                                                                     \
      }                                                                                                              \
   } while( false )

// to support single parameter and multiple parameters
#define DIA_TR_ASSERT( ... )   DIA_TR_ASSERT_BASE( __VA_ARGS__, "" )
#define DIA_TR_ASSERT_BASE( var, ... )                                                                               \
   do                                                                                                                \
   {                                                                                                                 \
      if( !( var ) )                                                                                                 \
      {                                                                                                              \
         dia::ukernel::Logger::logFatal( __COMPACT_PRETTY_FUNCTION__, "Assert, object is null : ", ## __VA_ARGS__ ); \
      }                                                                                                              \
   } while( false )

// trace macros for normal usage
#define DIA_TR_FAT( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Fatal, dia::ukernel::Logger::logFatal,   ## __VA_ARGS__ )
#define DIA_TR_ERR( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Error, dia::ukernel::Logger::logError,   ## __VA_ARGS__ )
#define DIA_TR_WRN( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Warning, dia::ukernel::Logger::logWarning, ## __VA_ARGS__ )
#define DIA_TR_MIN( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Minimal, dia::ukernel::Logger::logMinimal, ## __VA_ARGS__ )
#define DIA_TR_INF1( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Info1, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_INF2( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Info2, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_INF3( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Info3, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_INF4( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Info4, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_INF5( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_INF( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_DBG1( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Debug1, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_DBG2( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Debug2, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_DBG3( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Debug3, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_DBG4( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Debug4, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_DBG5( ... )               _DIA_TRACE( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_DBG( ... )                _DIA_TRACE( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_VRB1( ... )               DIA_TR_DBG1( __VA_ARGS__ )
#define DIA_TR_VRB2( ... )               DIA_TR_DBG2( __VA_ARGS__ )
#define DIA_TR_VRB3( ... )               DIA_TR_DBG3( __VA_ARGS__ )
#define DIA_TR_VRB4( ... )               DIA_TR_DBG4( __VA_ARGS__ )
#define DIA_TR_VRB5( ... )               DIA_TR_DBG5( __VA_ARGS__ )
#define DIA_TR_VRB( ... )                DIA_TR_DBG( __VA_ARGS__ )

// trace macros for normal usage
#define DIA_TR_CTXT_FAT( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Fatal, ( _ctxt ), dia::ukernel::Logger::logFatal,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_ERR( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Error, ( _ctxt ), dia::ukernel::Logger::logError,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_WRN( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Warning, ( _ctxt ), dia::ukernel::Logger::logWarning, ## __VA_ARGS__ )
#define DIA_TR_CTXT_MIN( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Minimal, ( _ctxt ), dia::ukernel::Logger::logMinimal, ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF1( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info1, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF2( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info2, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF3( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info3, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF4( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info4, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF5( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_INF( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Info, ( _ctxt ), dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB1( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug1, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB2( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug2, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB3( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug3, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB4( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug4, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB5( _ctxt, ... )   _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_CTXT_VRB( _ctxt, ... )    _DIA_TRACE_CTXT( dia::ukernel::LogLevel::Debug, ( _ctxt ), dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )

// trace macros to be used in lambda function as function name cannot be extracted from lambda functions
#define DIA_TR_LAMBDA_FAT( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Fatal, dia::ukernel::Logger::logFatal,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_ERR( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Error, dia::ukernel::Logger::logError,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_WRN( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Warning, dia::ukernel::Logger::logWarning, ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_MIN( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Minimal, dia::ukernel::Logger::logMinimal, ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF1( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info1, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF2( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info2, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF3( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info3, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF4( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info4, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF5( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_INF( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB1( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug1, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB2( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug2, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB3( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug3, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB4( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug4, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB5( ... )        _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
#define DIA_TR_LAMBDA_VRB( ... )         _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )


///////////////////////////////////////////////////////////////////////////////////////////////////
//
// Debug traces
//
// Debug traces are intended to be used for development purposes and will only produce trace logs in
// case the source code was compiled with compiler option '-dDIA_ENABLE_DBG_TRACE'. The idea is to
// retain very detailed trace information without increasing the size of the binaries (library or
// executable). The code must be recompiled with compiler option '-dDIA_ENABLE_DBG_TRACE' to see
// these traces.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#if defined( DIA_ENABLE_DBG_TRACE )
   #define DIA_DBG_TR_FAT( ... )           DIA_TR_FAT( __VA_ARGS__ )
   #define DIA_DBG_TR_ERR( ... )           DIA_TR_ERR( __VA_ARGS__ )
   #define DIA_DBG_TR_WRN( ... )           DIA_TR_WRN( __VA_ARGS__ )
   #define DIA_DBG_TR_MIN( ... )           DIA_TR_MIN( __VA_ARGS__ )
   #define DIA_DBG_TR_INF1( ... )          DIA_TR_INF1( __VA_ARGS__ )
   #define DIA_DBG_TR_INF2( ... )          DIA_TR_INF2( __VA_ARGS__ )
   #define DIA_DBG_TR_INF3( ... )          DIA_TR_INF3( __VA_ARGS__ )
   #define DIA_DBG_TR_INF4( ... )          DIA_TR_INF4( __VA_ARGS__ )
   #define DIA_DBG_TR_INF5( ... )          DIA_TR_INF5( __VA_ARGS__ )
   #define DIA_DBG_TR_INF( ... )           DIA_TR_INF( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB1( ... )          DIA_TR_VRB1( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB2( ... )          DIA_TR_VRB2( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB3( ... )          DIA_TR_VRB3( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB4( ... )          DIA_TR_VRB4( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB5( ... )          DIA_TR_VRB5( __VA_ARGS__ )
   #define DIA_DBG_TR_VRB( ... )           DIA_TR_VRB( __VA_ARGS__ )

// trace macros to be used in lambda function as function name cannot be extracted from lambda functions
   #define DIA_DBG_TR_LAMBDA_FAT( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Fatal, dia::ukernel::Logger::logFatal,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_ERR( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Error, dia::ukernel::Logger::logError,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_WRN( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Warning, dia::ukernel::Logger::logWarning, ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_MIN( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Minimal, dia::ukernel::Logger::logMinimal, ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF1( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info1, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF2( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info2, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF3( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info3, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF4( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info4, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF5( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_INF( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Info, dia::ukernel::Logger::logInfo,    ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB1( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug1, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB2( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug2, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB3( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug3, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB4( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug4, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB5( ... )   _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )
   #define DIA_DBG_TR_LAMBDA_VRB( ... )    _DIA_TRACE_LAMBDA( dia::ukernel::LogLevel::Debug, dia::ukernel::Logger::logDebug,   ## __VA_ARGS__ )

//! Trace method will print out to std::cout (needed to debug Logger class)
void DIA_STD_TRACER();

//! Trace method will print out to std::cout (needed to debug Logger class)
template<typename Head, typename ... Args>
void DIA_STD_TRACER( const Head& head, const Args&... args )
{
   std::cout << head << " ";
   DIA_STD_TRACER( args ... );
}

#else
   #define DIA_DBG_TR_FAT( ... )           do {} while( false )
   #define DIA_DBG_TR_ERR( ... )           do {} while( false )
   #define DIA_DBG_TR_WRN( ... )           do {} while( false )
   #define DIA_DBG_TR_MIN( ... )           do {} while( false )
   #define DIA_DBG_TR_INF1( ... )          do {} while( false )
   #define DIA_DBG_TR_INF2( ... )          do {} while( false )
   #define DIA_DBG_TR_INF3( ... )          do {} while( false )
   #define DIA_DBG_TR_INF4( ... )          do {} while( false )
   #define DIA_DBG_TR_INF5( ... )          do {} while( false )
   #define DIA_DBG_TR_INF( ... )           do {} while( false )
   #define DIA_DBG_TR_VRB1( ... )          do {} while( false )
   #define DIA_DBG_TR_VRB2( ... )          do {} while( false )
   #define DIA_DBG_TR_VRB3( ... )          do {} while( false )
   #define DIA_DBG_TR_VRB4( ... )          do {} while( false )
   #define DIA_DBG_TR_VRB5( ... )          do {} while( false )
   #define DIA_DBG_TR_VRB( ... )           do {} while( false )

// trace macros to be used in lambda function as function name cannot be extracted from lambda functions
   #define DIA_DBG_TR_LAMBDA_FAT( ... )    do {} while( false )
   #define DIA_DBG_TR_LAMBDA_ERR( ... )    do {} while( false )
   #define DIA_DBG_TR_LAMBDA_WRN( ... )    do {} while( false )
   #define DIA_DBG_TR_LAMBDA_MIN( ... )    do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF1( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF2( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF3( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF4( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF5( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_INF( ... )    do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB1( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB2( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB3( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB4( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB5( ... )   do {} while( false )
   #define DIA_DBG_TR_LAMBDA_VRB( ... )    do {} while( false )

//! Trace method will print out to std::cout (needed to debug Logger class)
template<typename Head, typename ... Args>
void DIA_STD_TRACER( const Head& /*head*/, const Args&... /*args*/ )
{
}

#endif // #if defined (DIA_ENABLE_DBG_TRACE

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// Scope traces
//
// Scope traces will create a small local object. The lifetime of these objects is bound to the
// surrounding scope. During construction an enter trace message is logged and during destruction
// a leaving trace message is generated. The objects are destroyed automatically when their
// surrounding scope is left. These trace statements shall be inserted as first statement in their
// surrounding scope.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

// macros to be used for trace output optimizations only (not assigned to any trace context)
#define DIA_TR_SCOPE_FAT( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Fatal, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_ERR( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Error, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_WRN( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Warning, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_MIN( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Minimal, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF1( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info1, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF2( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info2, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF3( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info3, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF4( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info4, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF5( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_INF( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Info, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB1( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug1, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB2( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug2, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB3( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug3, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB4( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug4, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB5( ... )               DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug, ## __VA_ARGS__ )
#define DIA_TR_SCOPE_VRB( ... )                DIA_TRACE_SCOPE( dia::ukernel::LogLevel::Debug, ## __VA_ARGS__ )

// macros to be used for trace output optimizations only (not assigned to any trace context)
#define DIA_TR_SCOPE_CTXT_FAT( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Fatal, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_ERR( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Error, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_WRN( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Warning, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_MIN( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Minimal, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF1( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info1, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF2( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info2, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF3( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info3, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF4( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info4, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF5( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_INF( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Info, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB1( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug1, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB2( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug2, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB3( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug3, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB4( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug4, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB5( _ctxt, ... )   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, ( _ctxt ) )
#define DIA_TR_SCOPE_CTXT_VRB( _ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, ( _ctxt ) )

#endif // DIA_UCORE_TRACE_H_INCLUDED
