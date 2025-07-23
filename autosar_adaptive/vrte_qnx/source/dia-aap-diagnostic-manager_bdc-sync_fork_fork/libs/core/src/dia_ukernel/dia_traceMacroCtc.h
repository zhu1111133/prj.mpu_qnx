/*!
 * \file
 *
 * \brief      Diagnostic trace macros, functions, ... for CTC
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
#ifndef DIA_UCORE_TRACE_MACRO_CTC_H_INCLUDED
#define DIA_UCORE_TRACE_MACRO_CTC_H_INCLUDED

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// Internal helper macros. Shall not be used directly in production code
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define _DIA_TRACE( f_level, f_func, ... )             f_func ## Ctxt( 0U, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#else // DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define _DIA_TRACE( f_level, f_func, ... )             f_func ## Ctxt( 0U, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#endif // DIA_TRACE_USING_ANONYMOUS_NAMESPACE

#define _DIA_TRACE_CTXT( f_level, f_ctxt, f_func, ... )   f_func ## Ctxt( 0U, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define _DIA_TRACE_LAMBDA( f_level, f_func, ... )         f_func ## Ctxt( 0U, "", ## __VA_ARGS__ )

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// General purpose trace macros
//
///////////////////////////////////////////////////////////////////////////////////////////////////

// for CTC the context will not be used. Non-context macros are used instead, because otherwise we have non-covered if-statements at all places where the macros are used
#define DIA_TRACE( f_level, ... )                       dia::ukernel::Logger::logTrace( ( f_level ), __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TRACE_LAMBDA( f_level, ... )                dia::ukernel::Logger::logTrace( ( f_level ), "", ## __VA_ARGS__ )
#define DIA_TRACE_CTXT( f_level, f_ctxt, ... )          dia::ukernel::Logger::logTraceCtxt( ( f_level ), 0U, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ )
#define DIA_TRACE_CTXT_LAMBDA( f_level, f_ctxt, ... )   dia::ukernel::Logger::logTraceCtxt( ( f_level ), 0U, "", ## __VA_ARGS__ )

#define DIA_TR_SCOPE( ... )                             DIA_TR_SCOPE_BASE( __VA_ARGS__, "" )
#define DIA_TR_SCOPE_BASE( ... )                        dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, 0U )
#define DIA_TR_SCOPE_CTXT( f_ctxt, ... )                DIA_TR_SCOPE_CTXT_BASE( f_ctxt, __VA_ARGS__, "" )
#define DIA_TR_SCOPE_CTXT_BASE( f_ctxt, ... )           dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, f_ctxt )
#define DIA_TR_SCOPE_LAMBDA( ... )                      dia::ukernel::ScopeLog oScopeLog( "", dia::ukernel::LogLevel::Debug, 0U )
#define DIA_TR_SCOPE_CTXT_LAMBDA( f_ctxt, ... )         dia::ukernel::ScopeLog oScopeLog( "", dia::ukernel::LogLevel::Debug, ( f_ctxt ) )
#define DIA_TRACE_SCOPE( f_level, ... )                 dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, f_level, 0U )
#define DIA_TRACE_SCOPE_CTXT( f_level, f_ctxt, ... )    dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, ( f_level ), ( f_ctxt ) )

#endif // DIA_UCORE_TRACE_MACRO_CTC_H_INCLUDED
