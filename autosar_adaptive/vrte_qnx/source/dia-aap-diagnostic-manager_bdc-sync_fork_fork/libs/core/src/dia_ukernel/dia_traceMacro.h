/*!
 * \file
 *
 * \brief      Diagnostic trace macros, functions, ...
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
#ifndef DIA_UCORE_TRACE_MACRO_H_INCLUDED
#define DIA_UCORE_TRACE_MACRO_H_INCLUDED

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// Internal helper macros. Shall not be used directly in production code
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define _DIA_TRACE( f_level, f_func, ... )                                      \
   do                                                                              \
   {                                                                               \
      if( dia::ukernel::Logger::isActive() )                                       \
      {                                                                            \
         auto __ctxt = getTraceContext();                                          \
         /*fixme: HACK for coverity needs to be fixed*/                            \
         __ctxt = ( __ctxt ) ?__ctxt : 0U;                                         \
         if( dia::ukernel::Logger::isActiveContext( __ctxt ) &&                    \
             ( dia::ukernel::Logger::getLogLevelContext( __ctxt ) >= f_level ) )   \
         {                                                                         \
            f_func ## Ctxt( __ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
         }                                                                         \
      }                                                                            \
   }                                                                               \
   while( false )
#else // DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define _DIA_TRACE( f_level, f_func, ... )                                                                                 \
   do                                                                                                                         \
   {                                                                                                                          \
      if( dia::ukernel::Logger::isActive() )                                                                                  \
      {                                                                                                                       \
         dia::ukernel::LogContextID getTraceContext( void );            /* Added 'void' to prevent -Wvexing-parse warnings */ \
         auto __ctxt = getTraceContext();                                                                                     \
         /*fixme: HACK for coverity needs to be fixed*/                                                                       \
         __ctxt = ( __ctxt ) ? __ctxt : 0U;                                                                                   \
         if( dia::ukernel::Logger::isActiveContext( __ctxt ) &&                                                               \
             ( dia::ukernel::Logger::getLogLevelContext( __ctxt ) >= ( f_level ) ) )                                          \
         {                                                                                                                    \
            f_func ## Ctxt( __ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ );                                            \
         }                                                                                                                    \
      }                                                                                                                       \
   }                                                                                                                          \
   while( false )
#endif // DIA_TRACE_USING_ANONYMOUS_NAMESPACE

#define _DIA_TRACE_CTXT( f_level, f_ctxt, f_func, ... )                         \
   do                                                                           \
   {                                                                            \
      if( dia::ukernel::Logger::isActive() &&                                   \
          dia::ukernel::Logger::isActiveContext( f_ctxt ) &&                    \
          ( dia::ukernel::Logger::getLogLevelContext( f_ctxt ) >= f_level ) )   \
      {                                                                         \
         f_func ## Ctxt( f_ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                         \
   }                                                                            \
   while( false )

#define _DIA_TRACE_LAMBDA( f_level, f_func, ... )                                                                          \
   do                                                                                                                      \
   {                                                                                                                       \
      if( dia::ukernel::Logger::isActive() )                                                                               \
      {                                                                                                                    \
         dia::ukernel::LogContextID getTraceContext( void );         /* Added 'void' to prevent -Wvexing-parse warnings */ \
         auto __ctxt = getTraceContext();                                                                                  \
         /*fixme: HACK for coverity needs to be fixed*/                                                                    \
         __ctxt = ( __ctxt ) ?__ctxt : 0U;                                                                                 \
         if( dia::ukernel::Logger::isActiveContext( __ctxt ) &&                                                            \
             ( dia::ukernel::Logger::getLogLevelContext( __ctxt ) >= ( f_level ) ) )                                       \
         {                                                                                                                 \
            f_func ## Ctxt( __ctxt, "", ## __VA_ARGS__ );                                                                  \
         }                                                                                                                 \
      }                                                                                                                    \
   }                                                                                                                       \
   while( false )

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// General purpose trace macros
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#define DIA_TRACE( f_level, ... )                                                                \
   do                                                                                            \
   {                                                                                             \
      if( dia::ukernel::Logger::isActive() &&                                                    \
          ( dia::ukernel::Logger::getLogLevel() >= ( f_level ) ) )                               \
      {                                                                                          \
         dia::ukernel::Logger::logTrace( f_level, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                          \
   }                                                                                             \
   while( false )

#define DIA_TRACE_LAMBDA( f_level, ... )                                \
   do                                                                   \
   {                                                                    \
      if( dia::ukernel::Logger::isActive() &&                           \
          ( dia::ukernel::Logger::getLogLevel() >= ( f_level ) ) )      \
      {                                                                 \
         dia::ukernel::Logger::logTrace( f_level, "", ## __VA_ARGS__ ); \
      }                                                                 \
   }                                                                    \
   while( false )

#define DIA_TRACE_CTXT( f_level, _f_ctxt, ... )                                                               \
   do                                                                                                         \
   {                                                                                                          \
      if( dia::ukernel::Logger::isActive() &&                                                                 \
          dia::ukernel::Logger::isActiveContext( _f_ctxt ) &&                                                 \
          ( dia::ukernel::Logger::getLogLevelContext( _f_ctxt ) >= ( f_level ) ) )                            \
      {                                                                                                       \
         dia::ukernel::Logger::logTraceCtxt( f_level, _f_ctxt, __COMPACT_PRETTY_FUNCTION__, ## __VA_ARGS__ ); \
      }                                                                                                       \
   }                                                                                                          \
   while( false )

#define DIA_TRACE_CTXT_LAMBDA( f_level, f_ctxt, ... )                               \
   do                                                                               \
   {                                                                                \
      if( dia::ukernel::Logger::isActive() &&                                       \
          dia::ukernel::Logger::isActiveContext( f_ctxt ) &&                        \
          ( dia::ukernel::Logger::getLogLevelContext( f_ctxt ) >= ( f_level ) ) )   \
      {                                                                             \
         dia::ukernel::Logger::logTraceCtxt( f_level, f_ctxt, "", ## __VA_ARGS__ ); \
      }                                                                             \
   }                                                                                \
   while( false )

// default macro to be used (not assigned to any trace context)
#ifdef DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define DIA_TR_SCOPE( ... )                    \
   auto __ctxt = getTraceContext();               \
   /*fixme: HACK for coverity needs to be fixed*/ \
   __ctxt = ( __ctxt )?__ctxt:0U;                 \
   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, __ctxt )
#else // DIA_TRACE_USING_ANONYMOUS_NAMESPACE
   #define DIA_TR_SCOPE( ... )                                                                                     \
   dia::ukernel::LogContextID getTraceContext( void );       /* Added 'void' to prevent -Wvexing-parse warnings */ \
   auto __ctxt = getTraceContext();                                                                                \
   /*fixme: HACK for coverity needs to be fixed*/                                                                  \
   __ctxt = ( __ctxt )?__ctxt:0U;                                                                                  \
   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, __ctxt )
#endif // DIA_TRACE_USING_ANONYMOUS_NAMESPACE

#define DIA_TR_SCOPE_CTXT( ... )  DIA_TR_SCOPE_CTXT_BASE(__VA_ARGS__, "")
#define DIA_TR_SCOPE_CTXT_BASE( f_ctxt, ... ) \
   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, dia::ukernel::LogLevel::Debug, f_ctxt )

#define DIA_TR_SCOPE_LAMBDA( ... )                                                                              \
   dia::ukernel::LogContextID getTraceContext( void );    /* Added 'void' to prevent -Wvexing-parse warnings */ \
   auto __ctxt = getTraceContext();                                                                             \
   /*fixme: HACK for coverity needs to be fixed*/                                                               \
   __ctxt = ( __ctxt )?__ctxt:0U;                                                                               \
   dia::ukernel::ScopeLog oScopeLog( "", dia::ukernel::LogLevel::Debug, __ctxt )

// default macro to be used (not assigned to any trace context)
#define DIA_TR_SCOPE_CTXT_LAMBDA( f_ctxt, ... ) \
   dia::ukernel::ScopeLog oScopeLog( "", dia::ukernel::LogLevel::Debug, ( f_ctxt ) )

// default macro to be used (not assigned to any trace context)
#define DIA_TRACE_SCOPE( f_level, ... )                                                                         \
   dia::ukernel::LogContextID getTraceContext( void );    /* Added 'void' to prevent -Wvexing-parse warnings */ \
   auto __ctxt = getTraceContext();                                                                             \
   /*fixme: HACK for coverity needs to be fixed*/                                                               \
   __ctxt = ( __ctxt )?__ctxt:0U;                                                                               \
   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, f_level, __ctxt )

// default macro to be used (not assigned to any trace context)
#define DIA_TRACE_SCOPE_CTXT( f_level, f_ctxt, ... ) \
   dia::ukernel::ScopeLog oScopeLog( __PRETTY_FUNCTION__, ( f_level ), ( f_ctxt ) )

#endif // DIA_UCORE_TRACE_MACRO_H_INCLUDED
