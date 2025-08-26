/*!
 * \file
 *
 * \brief      System Logger
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Logger.h"
#include "dia_FeatureToggle.h"
#include "dia_AdapterLogger.h"
#include "dia_AdapterLoggerDefault.h"
#include "dia_ThreadMonitor.h"
#include "dia_MicroCore.h"

// 3rd library headers

// C++ standard library headers
#include <cstdlib>


namespace dia {

namespace ukernel {

const std::map<std::string, bool> Logger::s_mapLogMode {
   { std::string( "off" ), false },
   { std::string( "on" ), true }
};

const std::map<std::string, LogLevel> Logger::s_mapLogLevel {
   { std::string( "fatal" ), LogLevel::Fatal }, { "fat", LogLevel::Fatal },
   { std::string( "error" ), LogLevel::Error }, { "err", LogLevel::Error },
   { std::string( "warning" ), LogLevel::Warning }, { "wrn", LogLevel::Warning },
   { std::string( "minimal" ), LogLevel::Minimal }, { "min", LogLevel::Minimal },
   { std::string( "info1" ), LogLevel::Info1 }, { "inf1", LogLevel::Info1 },
   { std::string( "info2" ), LogLevel::Info2 }, { "inf2", LogLevel::Info2 },
   { std::string( "info3" ), LogLevel::Info3 }, { "inf3", LogLevel::Info3 },
   { std::string( "info4" ), LogLevel::Info4 }, { "inf4", LogLevel::Info4 },
   { std::string( "info5" ), LogLevel::Info }, { "inf5", LogLevel::Info },
   { std::string( "info" ), LogLevel::Info }, { "inf", LogLevel::Info },
   { std::string( "debug1" ), LogLevel::Debug1 }, { "dbg1", LogLevel::Debug1 },
   { std::string( "debug2" ), LogLevel::Debug2 }, { "dbg2", LogLevel::Debug2 },
   { std::string( "debug3" ), LogLevel::Debug3 }, { "dbg3", LogLevel::Debug3 },
   { std::string( "debug4" ), LogLevel::Debug4 }, { "dbg4", LogLevel::Debug4 },
   { std::string( "debug5" ), LogLevel::Debug }, { "dbg5", LogLevel::Debug },
   { std::string( "debug" ), LogLevel::Debug }, { "dbg", LogLevel::Debug },
   { std::string( "verbose1" ), LogLevel::Debug1 }, { "vrb1", LogLevel::Debug1 },
   { std::string( "verbose2" ), LogLevel::Debug2 }, { "vrb2", LogLevel::Debug2 },
   { std::string( "verbose3" ), LogLevel::Debug3 }, { "vrb3", LogLevel::Debug3 },
   { std::string( "verbose4" ), LogLevel::Debug4 }, { "vrb4", LogLevel::Debug4 },
   { std::string( "verbose5" ), LogLevel::Debug }, { "vrb5", LogLevel::Debug },
   { std::string( "verbose" ), LogLevel::Debug }, { "vrb", LogLevel::Debug }
};

const std::map<LogLevel, std::string> Logger::s_mapLogLevelRev
{
   { LogLevel::Fatal, "FAT" },
   { LogLevel::Error, "ERR" },
   { LogLevel::Warning, "WRN" },
   { LogLevel::Minimal, "MIN" },
   { LogLevel::Info1, "INF1" },
   { LogLevel::Info2, "INF2" },
   { LogLevel::Info3, "INF3" },
   { LogLevel::Info4, "INF4" },
   { LogLevel::Info, "INF5" },
   { LogLevel::Debug1, "VRB1" },
   { LogLevel::Debug2, "VRB2" },
   { LogLevel::Debug3, "VRB3" },
   { LogLevel::Debug4, "VRB4" },
   { LogLevel::Debug, "VRB5" }
};

bool                           Logger::s_log2File { false };
bool                           Logger::s_logFilePathAvailable { false };
std::string                    Logger::s_logFilePath { "" };
bool                           Logger::s_log2StdOut { false };
bool                           Logger::s_logTimestamp { false };
std::mutex                     Logger::s_syncObj;
bool                           Logger::s_isLogLevelConfigured { false };
bool                           Logger::s_isInitialized { false };
std::string                    Logger::s_appContextName { "NONE" };
uint16_t                       Logger::s_contextSerial { 0U };
std::shared_ptr<AdapterLogger> Logger::s_logger_sp { nullptr };

//! Should Logger be active at startup, can be set via FeatureToggle
bool     Logger::s_isActive { FeatureToggle::FEATURE_LOGGER_START_ENABLED };
LogLevel Logger::s_level { FeatureToggle::FEATURE_LOGGER_START_LOG_LEVEL };

constexpr char g_envVarNameTraceMode[] { "UCORE_TRACE_MODE" };
constexpr char g_envVarNameTraceLevel[] { "UCORE_TRACE_LEVEL" };
constexpr char g_envVarNameTraceContextCfg[] { "UCORE_TRACE_CONTEXT_CONFIG" };


// global object with file scope must be created here to ensure that the other static variables were initialized before
Logger oLogger;

Logger::Logger()
{
   if( nullptr == s_logger_sp )
   {
      // only set default adapter if not already done by another static initializer
      s_logger_sp = std::make_shared<AdapterLoggerDefault>( "AdapterLoggerDefault" );
   }
}

// ------------------------------------------------------------------------------------------------

std::map<std::string, uint16_t>& Logger::getContextNameIdMap()
{
   DIA_STD_TRACER( __FUNCTION__ );
   static std::map<std::string, uint16_t> s_contextNameIdMap {};

   return s_contextNameIdMap;
}

// ------------------------------------------------------------------------------------------------

std::map<uint16_t, std::string>& Logger::getContextIdNameMap()
{
   DIA_STD_TRACER( __FUNCTION__ );
   static std::map<uint16_t, std::string> s_contextIdNameMap {};              //!< Map to hold the context ID and context name

   return s_contextIdNameMap;
}

// ------------------------------------------------------------------------------------------------

void Logger::initContextRep( std::vector<std::shared_ptr<LogContext>>& f_repo )
{
   DIA_STD_TRACER( __FUNCTION__ );
   const std::lock_guard<std::mutex> lock( s_syncObj );

   auto appContext_sp { std::make_shared<LogContext>( s_appContextName ) };

   appContext_sp->setID( 0U );
   appContext_sp->setMode( Logger::s_isActive );
   appContext_sp->setLogLevel( Logger::s_level );
   f_repo.push_back( appContext_sp );
}

// ------------------------------------------------------------------------------------------------

std::vector<std::shared_ptr<LogContext>>& Logger::getContextRep()
{
   DIA_STD_TRACER( __FUNCTION__ );
   static std::vector<std::shared_ptr<LogContext>> s_contextRep {};           //!< Repository for Contexts

   static bool firstTime { true };

   if( firstTime )
   {
      DIA_STD_TRACER( __FUNCTION__, "First call of ContextRep" );
      initContextRep( s_contextRep );

      firstTime = false;
   }

   DIA_STD_TRACER( __FUNCTION__, " size of context repo ", s_contextRep.size() );

   return s_contextRep;
}

// ------------------------------------------------------------------------------------------------

/*
 * Request the command line arguments from uCore to manipulate TraceMode/TraceLevel
 */
tDiaResult Logger::evaluateCommandLineArguments( std::vector<std::string> const& f_args )
{
   DIA_STD_TRACER( __FUNCTION__ );
   tDiaResult retCode { DIA_SUCCESS };

   for( size_t index { 0U }; index < f_args.size(); ++index )
   {
      std::string curArgument { f_args[index] };
      std::transform( curArgument.begin(), curArgument.end(), curArgument.begin(), ::tolower );
      bool const nextArgumentExists = ( ( index + 1 ) < f_args.size() );

      //! parse LogMode
      if( "-logmode" == curArgument )
      {
         if( nextArgumentExists )
         {
            std::string newLogMode = f_args[index + 1];
            std::transform( newLogMode.begin(), newLogMode.end(), newLogMode.begin(), ::tolower );

            auto it { s_mapLogMode.find( newLogMode ) };

            if( s_mapLogMode.end() != it )
            {
               setLoggerMode( it->second );
               ++index;
            }
            else
            {
               (void) fprintf( stderr, "ERROR: commandline argument -logmode parameter not supported." );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -logmode parameter missing." );
            retCode = DIA_FAILED;
         }
      }

      //! parse LogLevel
      if( "-loglevel" == curArgument )
      {
         if( nextArgumentExists )
         {
            std::string newLogLevel = f_args[index + 1];
            std::transform( newLogLevel.begin(), newLogLevel.end(), newLogLevel.begin(), ::tolower );

            auto it { s_mapLogLevel.find( newLogLevel ) };

            if( s_mapLogLevel.end() != it )
            {
               setLogLevel( it->second );
               ++index;
            }
            else
            {
               (void) fprintf( stderr, "ERROR: commandline parameter for -loglevel  == %s not supported.", newLogLevel.c_str() );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -loglevel parameter missing." );
            retCode = DIA_FAILED;
         }
      }

      //! parse LogLevel
      if( "-logcontext" == curArgument )
      {
         if( nextArgumentExists )
         {
            std::string contextCfg = f_args[index + 1];
            evaluateTraceContextConfiguration( contextCfg );
            ++index;
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -logcontext parameter missing." );
            retCode = DIA_FAILED;
         }
      }

      if( "-log2file" == curArgument )
      {
         if( nextArgumentExists )
         {
            std::string filePath { f_args[index + 1] };

            // extract folder
            std::size_t foundSlash = filePath.find_last_of( "/" );

            if( std::string::npos != foundSlash )
            {
               std::string l_FolderPath = filePath.substr( 0, foundSlash );

               // check for access on folder
               if( 0 == access( l_FolderPath.c_str(), W_OK ) )
               {
                  s_log2File             = true;
                  s_logFilePath          = filePath;
                  s_logFilePathAvailable = true;

                  setLog2File( true, filePath.c_str() );
               }
               else
               {
                  (void) fprintf( stderr, "ERROR: commandline argument -log2file: FilePath not accessible (path must be existing)\n" );
                  retCode = DIA_FAILED;
               }
            }
            ++index;
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -log2file: no FilePath given (Example: -log2file /tmp/rb_diag.log)\n" );
            retCode = DIA_FAILED;
         }
      }

      if( "-log2stdout" == curArgument )
      {
         // this parameter can be followed by true or false. It might also stand alone.
         // If it stands alone, it will be set to true
         s_log2StdOut = true;

         if( nextArgumentExists )
         {
            std::string log2stdOut { f_args[index + 1] };
            std::transform( log2stdOut.begin(), log2stdOut.end(), log2stdOut.begin(), ::tolower );

            // only increase the index, if the argument is true or false. Otherwise assume that
            // the function was called without an argument
            if( "false" == log2stdOut )
            {
               s_log2StdOut = false;
               ++index;
            }
            else if( "true" == log2stdOut )
            {
               ++index;
            }
            else
            {
               DIA_TR_INF( "-log2stdout without further parameter. True is assumed" );
            }
         }
         setLog2StdOut( s_log2StdOut );
      }

      if( "-logtimestamp" == curArgument )
      {
         s_logTimestamp = true;
         setLogTimestamp( s_logTimestamp );
      }
   }

   return retCode;
}

/*
 * Deprecated method to request the command line arguments from uCore to manipulate TraceMode/TraceLevel.
 * Retained for backward compatibility only
 */
tDiaResult Logger::evaluateCommandLineArguments()
{
   return evaluateCommandLineArguments( MicroCore::getCmdLineArguments() );
}

// ------------------------------------------------------------------------------------------------

void Logger::setLoggerInstance( const std::shared_ptr<AdapterLogger>& f_adapter_sp )
{
   DIA_STD_TRACER( __FUNCTION__ );

   if( nullptr != f_adapter_sp )
   {
      DIA_STD_TRACER( __FUNCTION__, "with name", f_adapter_sp->getName() );
      s_logger_sp = f_adapter_sp;
      auto const& contextRep { Logger::getContextRep() };

      for(auto const& ctx_sp: contextRep)
      {
         if( nullptr != ctx_sp )
         {
            s_logger_sp->registerContext( ctx_sp->getID(), ctx_sp->getName() );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "Pointer to logging adapter is nullptr!" );
   }

   // update Log2File and Log2StdOut for new LoggerInstance
   if( s_logFilePathAvailable )
   {
      setLog2File( s_log2File, s_logFilePath.c_str() );
   }
   setLog2StdOut( s_log2StdOut );
   setLogTimestamp( s_logTimestamp );
}

// ------------------------------------------------------------------------------------------------

void Logger::createLogger( std::string const& f_appContextName )
{
   DIA_STD_TRACER( __FUNCTION__ );
   (void) f_appContextName;

   if( !s_isInitialized )
   {
      s_contextSerial = 0U;
      (void) Logger::getContextRep();

      // mark as initialized
      s_isInitialized = true;
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::deleteLogger()
{
   DIA_STD_TRACER( __FUNCTION__ );
   s_contextSerial = 0U;
   // we have to delete the default ukernel Logging Adapter
   auto& contextRep { Logger::getContextRep() };
   auto& contextNameIdMap { getContextNameIdMap() };
   auto& contextIdNameMap { getContextIdNameMap() };

   contextRep.clear();
   initContextRep( contextRep );
   s_contextSerial = 0U;

   contextNameIdMap.clear();
   contextIdNameMap.clear();

   s_isInitialized = false;
   s_logger_sp     = nullptr;
}

// ------------------------------------------------------------------------------------------------

LogContextID Logger::createLoggerContext( std::string const& f_ctxtName )
{
   DIA_STD_TRACER( __FUNCTION__ );
   LogContextID ctxtId { 0U };

   auto& contextNameIdMap { Logger::getContextNameIdMap() };
   auto& contextIdNameMap { Logger::getContextIdNameMap() };
   auto& contextRep { Logger::getContextRep() };

   const std::lock_guard<std::mutex> lock( s_syncObj );

   auto iter { contextNameIdMap.find( f_ctxtName ) };

   if( iter != contextNameIdMap.end() )
   {
      ctxtId = iter->second;
      DIA_STD_TRACER( __FUNCTION__, "context exists: ctxtId", ctxtId, "ctxtName", f_ctxtName );
   }
   else
   {
      ctxtId = ( ++s_contextSerial );
      auto context_sp { std::make_shared<LogContext>( f_ctxtName ) };

      context_sp->setID( ctxtId );
      context_sp->setLogLevel( s_level );
      context_sp->setMode( s_isActive );

      if( nullptr != s_logger_sp )
      {
         s_logger_sp->registerContext( ctxtId, f_ctxtName );
      }
      contextRep.push_back( context_sp );
      contextNameIdMap.insert( { f_ctxtName, ctxtId } );
      contextIdNameMap.insert( { ctxtId, f_ctxtName } );
      DIA_STD_TRACER( __FUNCTION__, "context newly added: ctxtId", ctxtId, "ctxtName", f_ctxtName );
   }

   return ctxtId;
}

// ------------------------------------------------------------------------------------------------

uint16_t Logger::queryContextIDByContextName( std::string const& f_ctxtName )
{
   DIA_STD_TRACER( __FUNCTION__ );
   uint16_t ctxtId { 0U };

   auto& contextNameIdMap { Logger::getContextNameIdMap() };

   const std::lock_guard<std::mutex> lock( s_syncObj );

   // \todo: remove the traces below completely when the problem of several names for the same Id is solved in the UTs
   // iterate over contextNameIdMap and cout its values
   //for(const auto& pair : contextNameIdMap)
   //{
   //   std::cout << "Context Name: " << pair.first << ", Context ID: " << pair.second << std::endl;
   //}

   auto iter { contextNameIdMap.find( f_ctxtName ) };

   if( iter != contextNameIdMap.end() )
   {
      ctxtId = iter->second;
   }

   return ctxtId;
}

// ------------------------------------------------------------------------------------------------

std::string Logger::queryContextNameByContextID( uint16_t f_ctxtId )
{
   DIA_STD_TRACER( __FUNCTION__ );
   std::string ctxtName;

   auto& contextIdNameMap { Logger::getContextIdNameMap() };

   const std::lock_guard<std::mutex> lock( s_syncObj );

   // \todo: remove the traces below completely when the problem of several names for the same Id is solved in the UTs
   // iterate over contextNameIdMap and cout its values
   //for(const auto& pair : contextIdNameMap)
   //{
   //   std::cout << "Context ID: " << pair.first << ", Context Name: " << pair.second << std::endl;
   //}

   auto iter { contextIdNameMap.find( f_ctxtId ) };

   if( iter != contextIdNameMap.end() )
   {
      ctxtName = iter->second;
   }

   return ctxtName;
}

// ------------------------------------------------------------------------------------------------

std::string Logger::formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, std::string const& f_prefixString )
{
   std::string output;

   if( nullptr != s_logger_sp )
   {
      std::string                   separator;
      std::list<LogFormatSpecifier> formatSpecifiers;
      s_logger_sp->getFormatSpecifiers( formatSpecifiers, separator );

      for( auto elem : formatSpecifiers )
      {
         switch( elem )
         {
            case LogFormatSpecifier::TIMESTAMP:
               output += ( s_logger_sp->getTimestamp() + separator );
               break;

            case LogFormatSpecifier::APPNAME:
               output += ( getAppContextName() + separator );
               break;

            case LogFormatSpecifier::LEVEL:
               output += f_logLevel;
               output += separator;
               break;

            case LogFormatSpecifier::PAYLOAD:
               output += " ";

               if( 0U != f_prefixString.length() )
               {
                  output += ( f_prefixString + " >>  " + f_inputString );
               }
               else
               {
                  output += f_inputString;
               }
               break;

            case LogFormatSpecifier::THREADID:
            {
               char        buffer_p[256U];
               int         currentThreadId { static_cast<int>( getCurrentThreadId() ) };
               int         currentThreadAffinity { getCurrentThreadCpuAffinity() };
               std::string strThreadAffinity { ( currentThreadAffinity < 0 ) ? "?" : std::to_string( currentThreadAffinity ) };

               if( currentThreadId >= 0 )
               {
                  (void) ::sprintf( buffer_p, "[%d|%s]", currentThreadId, strThreadAffinity.c_str() );
               }
               else
               {
                  currentThreadId = static_cast<int>( getCurrentSystemThreadId() );
#if defined ( __QNXNTO__ )
                  std::string threadID_str { std::to_string( currentThreadId ) };
                  (void) ::sprintf( buffer_p, "[?, %s|%s]", threadID_str.c_str(), strThreadAffinity.c_str() );
#else
                  (void) ::sprintf( buffer_p, "[?,0x%0x|%s]", currentThreadId, strThreadAffinity.c_str() );
#endif
               }
               output += ( buffer_p + separator );
            }

            break;

            default:
               break;
         }
      }
   }
   else
   {
      output += f_inputString;
   }

   return output;
}

// ------------------------------------------------------------------------------------------------

std::string Logger::formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, const uint16_t f_ctxtId, std::string const& f_prefixString )
{
   std::string output;

   if( nullptr != s_logger_sp )
   {
      std::string                   separator;
      std::list<LogFormatSpecifier> formatSpecifiers;
      s_logger_sp->getFormatSpecifiers( formatSpecifiers, separator );
      auto const& contextRep { Logger::getContextRep() };

      for( auto elem : formatSpecifiers )
      {
         switch( elem )
         {
            case LogFormatSpecifier::TIMESTAMP:
               output += ( s_logger_sp->getTimestamp() + separator );
               break;

            case LogFormatSpecifier::APPNAME:

               try {
                  output += ( contextRep.at( f_ctxtId )->getName() + separator );
               }
               catch( std::out_of_range& ) {
                  output += "wrong ctxtId";
               }
               break;

            case LogFormatSpecifier::LEVEL:
               output += f_logLevel;
               output += separator;
               break;

            case LogFormatSpecifier::PAYLOAD:
               output += " ";

               if( 0U != f_prefixString.length() )
               {
                  output += ( f_prefixString + " >>  " + f_inputString );
               }
               else
               {
                  output += f_inputString;
               }
               break;

            case LogFormatSpecifier::THREADID:
            {
               char        buffer_p[256U];
               int         currentThreadId { static_cast<int>( getCurrentThreadId() ) };
               int         currentThreadAffinity { getCurrentThreadCpuAffinity() };
               std::string strThreadAffinity { ( currentThreadAffinity < 0 ) ? "?" : std::to_string( currentThreadAffinity ) };

               if( currentThreadId >= 0 )
               {
                  (void) ::sprintf( buffer_p, "[%d|%s]", currentThreadId, strThreadAffinity.c_str() );
               }
               else
               {
                  currentThreadId = static_cast<int>( getCurrentSystemThreadId() );
#if defined ( __QNXNTO__ )
                  std::string threadID_str { std::to_string( currentThreadId ) };
                  (void) ::sprintf( buffer_p, "[?, %s|%s]", threadID_str.c_str(), strThreadAffinity.c_str() );
#else
                  (void) ::sprintf( buffer_p, "[?,0x%0x|%s]", currentThreadId, strThreadAffinity.c_str() );
#endif
               }
               output += ( buffer_p + separator );
            }

            break;

            default:
               break;
         }
      }
   }
   else
   {
      output += f_inputString;
   }

   return output;
}

// ------------------------------------------------------------------------------------------------

/*!
 *  \param[in] f_func         -- function (normally you should present __FUNCTION__ output)
 *  \param[in] f_prettyFunc   -- pretty function representation (normally you should present __PRETTY_FUNCTION__ output)
 *
 *  \note: needs a __PRETTY_FUNCTION__ like function representation support
 */
std::string Logger::extractFunctionName( std::string const& f_func, std::string const& f_prettyFunc )
{
   std::string retValue { "" };

   size_t locFunName { f_prettyFunc.find( f_func ) }; // If the input is a constructor, it gets the beginning of the class name, not of the method. That's why later on we have to search for the first parenthesys

   if( std::string::npos == locFunName )
   {
      return "unknown()";
   }

   size_t locFunNameBegin { f_prettyFunc.rfind( " ", locFunName ) + 1U };

   if( std::string::npos == locFunNameBegin )
   {
      return "unknown()";
   }

   size_t locFunNameEnd { f_prettyFunc.find( "(", locFunName + f_func.length() ) }; //Adding function.length() make this faster and also allows to handle operator parenthesys!

   if( std::string::npos == locFunNameEnd )
   {
      return "unknown()";
   }

   if( f_prettyFunc[locFunNameEnd + 1U] == ')' )
   {
      retValue = ( f_prettyFunc.substr( locFunNameBegin, locFunNameEnd - locFunNameBegin ) + "()" );
   }
   else
   {
      retValue = ( f_prettyFunc.substr( locFunNameBegin, locFunNameEnd - locFunNameBegin ) + "(...)" );
   }

   return retValue;
}

// ------------------------------------------------------------------------------------------------

void Logger::setLoggerMode( const bool f_mode )
{
   s_isActive = f_mode;
   auto& contextRep { Logger::getContextRep() };

   for( auto& ctx_sp : contextRep )
   {
      if( nullptr != ctx_sp )
      {
         ctx_sp->setMode( s_isActive );
      }
   }

   if( nullptr != s_logger_sp )
   {
      s_logger_sp->onLogModeChanged( s_isActive );
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::setLoggerModeContext( LogContextID const f_ctxtId, const bool f_mode )
{
   auto& contextRep { Logger::getContextRep() };

   try {
      contextRep.at( f_ctxtId )->setMode( f_mode );

      if( nullptr != s_logger_sp )
      {
         s_logger_sp->onLogModeContextChanged( f_ctxtId, f_mode );
      }
   }
   catch( std::out_of_range& ) {
      // do nothing
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::setLoggerModeAndLevelContext( LogContextID const f_ctxtId, const bool f_mode, const LogLevel f_level )
{
   auto& contextRep { Logger::getContextRep() };

   try {
      auto ctxt_p { contextRep.at( f_ctxtId ) };

      if( nullptr != ctxt_p )
      {
         // adjust mode if required
         bool isModeChanged { false };
         auto currentMode { ctxt_p->isActive() };

         if( currentMode != f_mode )
         {
            ctxt_p->setMode( f_mode );
            isModeChanged = true;
         }

         bool isLevelChanged { false };
         auto currentLevel { ctxt_p->getLogLevel() };

         if( currentLevel != f_level )
         {
            // level change for the given context detected
            ctxt_p->setLogLevel( f_level );
            isLevelChanged = true;
         }

         if( nullptr != s_logger_sp )
         {
            if( isModeChanged && isLevelChanged )
            {
               s_logger_sp->onLogModeAndLevelContextChanged( f_ctxtId, f_mode, f_level );
            }
            else if( isModeChanged )
            {
               s_logger_sp->onLogModeContextChanged( f_ctxtId, f_mode );
            }
            else if( isLevelChanged )
            {
               s_logger_sp->onLogLevelContextChanged( f_ctxtId, f_level );
            }
            else
            {
               // neither mode or level were changed
            }
         }
      }
   }
   catch( std::out_of_range& ) {
      // do nothing
   }
}

// ------------------------------------------------------------------------------------------------

bool Logger::isActive()
{
   static bool isFirstTime { true };

   if( true == isFirstTime )
   {
      evaluateEnvVars();
      isFirstTime = false;
   }

   return s_isActive;
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateEnvVars()
{
   evaluateEnvTraceMode();
   evaluateEnvTraceLevel();
   evaluateEnvTraceContexts();
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateEnvTraceMode()
{
   char const* envTraceMode_p { std::getenv( g_envVarNameTraceMode ) };

   if( nullptr != envTraceMode_p )
   {
      const std::string envTraceMode { envTraceMode_p };

      if( ( "ON" == envTraceMode ) || ( "On" == envTraceMode ) || ( "on" == envTraceMode ) || ( "1" == envTraceMode ) )
      {
         s_isActive = true;
      }
      else
      {
         s_isActive = false;
      }

      auto& contextRep { Logger::getContextRep() };

      if( !contextRep.empty() )
      {
         contextRep.front()->setMode( s_isActive );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateEnvTraceLevel()
{
   char const* envTraceLevel_p { std::getenv( g_envVarNameTraceLevel ) };

   if( nullptr != envTraceLevel_p )
   {
      std::string const envTraceLevel { envTraceLevel_p };
      s_level                = getLogLevelId( envTraceLevel );
      s_isLogLevelConfigured = true;

      auto& contextRep { Logger::getContextRep() };

      if( ( !contextRep.empty() ) )
      {
         contextRep.front()->setLogLevel( s_level );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateTraceContextConfiguration( std::string const& f_configStr )
{
   std::string const        sep1 { ";" };
   std::string const        sep2 { ":" };
   std::string              contextConfigStr { f_configStr };
   std::vector<std::string> contextConfigs;

   // split the configuration string into substrings. each substring contains one context configuration
   do
   {
      auto                   ctxtItem { contextConfigStr };
      std::string::size_type position { contextConfigStr.find( sep1 ) };

      if( position != std::string::npos )
      {
         ctxtItem = contextConfigStr.substr( 0, position );
         //Remove the extra space from the front of the splitted string
         contextConfigs.push_back( ctxtItem.erase( 0, ctxtItem.find_first_not_of( ";" ) ) );
         contextConfigStr.erase( 0, position + sep1.length() );
      }
      else
      {
         if( !( contextConfigStr.empty() ) )
         {
            contextConfigs.push_back( ctxtItem );
            contextConfigStr.clear();
         }
      }
   } while( !( contextConfigStr.empty() ) );

   for( auto ctxtItem : contextConfigs )
   {
      std::string::size_type position { 0U };

      while( ( position = ctxtItem.find( sep2 ) ) != std::string::npos )
      {
         auto ctxtName { ctxtItem.substr( 0, position ) };
         auto ctxtLevel { ctxtItem.substr( position + sep2.length() ) };
         auto levelID { getLogLevelId( ctxtLevel ) };
         setLoggerModeContext( ctxtName, true );
         setLogLevelContext( ctxtName, levelID );
         ctxtItem.erase( 0, position + sep2.length() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateEnvTraceContexts()
{
   char const* envTraceContextConfig_p { std::getenv( g_envVarNameTraceContextCfg ) };

   if( nullptr != envTraceContextConfig_p )
   {
      std::string envTraceContextConfig { envTraceContextConfig_p };
      evaluateTraceContextConfiguration( envTraceContextConfig );
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::setLogLevel( const LogLevel f_level, bool f_forceMode )
{
   DIA_STD_TRACER( __FUNCTION__ );

   if( ( false == s_isLogLevelConfigured ) || ( true == f_forceMode ) )
   {
      LogLevel currentLogLevel { s_level };

      s_level                = f_level;
      s_isLogLevelConfigured = true;

      DIA_TR_MIN( "setLogLevel: %s", getLogLevelName().c_str() );
      auto& contextRep { Logger::getContextRep() };

      // assign the new system log level to all contexts
      for(auto& ctx_sp : contextRep)
      {
         if( nullptr != ctx_sp )
         {
            LogLevel currentLevel { ctx_sp->getLogLevel() };

            if( currentLevel != f_level )
            {
               ctx_sp->setLogLevel( f_level );

               if( nullptr != s_logger_sp )
               {
                  s_logger_sp->onLogLevelContextChanged( ctx_sp->getID(), f_level );
               }
            }
         }
      }

      if( nullptr != s_logger_sp )
      {
         // only notify in case the log level was really changed
         if( currentLogLevel != f_level )
         {
            s_logger_sp->onLogLevelChanged( f_level );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::setLogLevelContext( LogContextID const f_ctxtId, const LogLevel f_level )
{
   auto& contextRep { Logger::getContextRep() };

   try {
      auto ctxt_p { contextRep.at( f_ctxtId ) };

      if( nullptr != ctxt_p )
      {
         LogLevel currentLevel { ctxt_p->getLogLevel() };

         if( currentLevel != f_level )
         {
            // level change for the given context detected
            ctxt_p->setLogLevel( f_level );

            if( nullptr != s_logger_sp )
            {
               s_logger_sp->onLogLevelContextChanged( f_ctxtId, f_level );
            }
         }
      }
   }
   catch( std::out_of_range& ) {
      // do nothing
   }
}

// ------------------------------------------------------------------------------------------------

ScopeLog::ScopeLog( std::string const f_Data )
   : m_logData( std::move( f_Data ) ),
     m_level{ LogLevel::Debug },
     m_contextId{ 0U }
{
   DIA_TRACE_LAMBDA( m_level, ">>>> %s", m_logData.c_str() );
}

// ------------------------------------------------------------------------------------------------

ScopeLog::ScopeLog( std::string const f_data, LogLevel const f_level, uint16_t const f_ctxtId )
   : m_logData( std::move( f_data ) ),
     m_level{ f_level },
     m_contextId{ f_ctxtId }
{
   if( 0U == m_contextId )
   {
      DIA_TRACE_LAMBDA( m_level, ">>>> %s", m_logData.c_str() );
   }
   else
   {
      DIA_TRACE_CTXT_LAMBDA( m_level, m_contextId, ">>>> %s", m_logData.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

ScopeLog::~ScopeLog() noexcept
{
   if( 0U == m_contextId )
   {
      DIA_TRACE_LAMBDA( m_level, "<<<< %s", m_logData.c_str() );
   }
   else
   {
      DIA_TRACE_CTXT_LAMBDA( m_level, m_contextId, "<<<< %s", m_logData.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel )
{
   static std::string errorReturnString { "???" };

   auto it { Logger::s_mapLogLevelRev.find( f_logLevel ) };

   if( Logger::s_mapLogLevelRev.end() != it )
   {
      f_string += it->second;
   }
   else
   {
      f_string += errorReturnString;
   }

   return f_string;
}

// ------------------------------------------------------------------------------------------------

LogContextID Logger::getTraceContext( std::string const& f_ctxtName, bool f_mode )
{
   DIA_STD_TRACER( __FUNCTION__ );
   LogContextID ctxtId { 0U };

   if( f_mode )
   {
      ctxtId = createLoggerContext( f_ctxtName );
   }
   else
   {
      auto&                             contextNameIdMap { Logger::getContextNameIdMap() };
      const std::lock_guard<std::mutex> lock( s_syncObj );

      auto iter { contextNameIdMap.find( f_ctxtName ) };

      if( iter != contextNameIdMap.end() )
      {
         ctxtId = iter->second;
      }
   }

   return ctxtId;
}

// ------------------------------------------------------------------------------------------------

// implementation of getTraceContext() to be used in namespace 'ukernel'
DIA_IMPL_TRACE_CONTEXT( "ukernel" )

} // namespace ukernel

// implementation of getTraceContext() to be used in namespace 'dia'
DIA_IMPL_TRACE_CONTEXT( "dia" )

} // namespace dia

// implementation of getTraceContext() to be used in global scope
dia::ukernel::LogContextID getTraceContext()
{
   return 0;
}
