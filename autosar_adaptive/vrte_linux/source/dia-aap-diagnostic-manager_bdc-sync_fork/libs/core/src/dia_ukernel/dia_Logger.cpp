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
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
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

bool        Logger::s_log2File { false };
bool        Logger::s_logFilePathAvailable { false };
std::string Logger::s_logFilePath { "" };
bool        Logger::s_log2StdOut { false };
bool        Logger::s_logTimestamp { false };
std::mutex  Logger::s_syncObj;
bool        Logger::s_isInitialized { false };

//! Should Logger be active at startup, can be set via FeatureToggle
bool     Logger::s_isActive = FeatureToggle::FEATURE_LOGGER_START_ENABLED;
LogLevel Logger::s_level    = FeatureToggle::FEATURE_LOGGER_START_LOG_LEVEL;

std::string Logger::s_appContextName { "uKERNEL" };
uint16_t    Logger::s_contextSerial { 0U };

std::shared_ptr<AdapterLogger>                            Logger::s_logger_sp { nullptr };
std::shared_ptr<std::vector<std::shared_ptr<LogContext>>> Logger::s_contextRep_sp { Logger::getContextRepPtr() };
std::shared_ptr<std::map<std::string, uint16_t>>          Logger::s_contextNameIdMap_sp { Logger::getContextNameIdMapPtr() };

constexpr char g_envVarNameTraceMode[] { "UCORE_TRACE_MODE" };
constexpr char g_envVarNameTraceLevel[] { "UCORE_TRACE_LEVEL" };
constexpr char g_envVarNameTraceContextCfg[] { "UCORE_TRACE_CONTEXT_CONFIG" };

// global object with file scope must be created here to ensure that the other static variables were initialized before
Logger oLogger;

Logger::Logger()
{
   if( nullptr != s_logger_sp )
   {
      // only set default adapter if not already done by another static initializer
      s_logger_sp = std::make_shared<AdapterLoggerDefault>( "AdapterLoggerDefault" );
   }
}

std::shared_ptr<std::map<std::string, uint16_t>> Logger::getContextNameIdMapPtr()
{
   const std::lock_guard<std::mutex> lock( s_syncObj );

   static bool firstTime { true };

   if( firstTime )
   {
      s_contextNameIdMap_sp = std::make_shared<std::map<std::string, uint16_t>>();
      firstTime             = false;
   }

   return s_contextNameIdMap_sp;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<std::vector<std::shared_ptr<LogContext>>> Logger::getContextRepPtr()
{
   const std::lock_guard<std::mutex> lock( s_syncObj );

   static bool firstTime { true };

   if( firstTime )
   {
      s_contextRep_sp = std::make_shared<std::vector<std::shared_ptr<LogContext>>>();
      s_contextRep_sp->push_back( std::make_shared<LogContext>( s_appContextName ) );
      firstTime = false;
   }

   return s_contextRep_sp;
}

// ------------------------------------------------------------------------------------------------

/*
 * Request the command line arguments from uCore to manipulate TraceMode/TraceLevel
 */
tDiaResult Logger::evaluateCommandLineArguments( std::vector<std::string> const& f_args )
{
   static std::map<std::string, bool> mapLogMode {
      { "OFF", false }, { "Off", false }, { "off", false },
      { "ON", true }, { "On", true }, { "on", true }
   };

   static std::map<std::string, LogLevel> mapLogLevel {
      { "fatal", LogLevel::Fatal }, { "fat", LogLevel::Fatal },
      { "error", LogLevel::Error }, { "err", LogLevel::Error },
      { "warning", LogLevel::Warning }, { "wrn", LogLevel::Warning },
      { "minimal", LogLevel::Minimal }, { "min", LogLevel::Minimal },
      { "info1", LogLevel::Info1 }, { "inf1", LogLevel::Info1 },
      { "info2", LogLevel::Info2 }, { "inf2", LogLevel::Info2 },
      { "info3", LogLevel::Info3 }, { "inf3", LogLevel::Info3 },
      { "info4", LogLevel::Info4 }, { "inf4", LogLevel::Info4 },
      { "info5", LogLevel::Info }, { "inf5", LogLevel::Info },
      { "info", LogLevel::Info }, { "inf", LogLevel::Info },
      { "debug1", LogLevel::Debug1 }, { "dbg1", LogLevel::Debug1 },
      { "debug2", LogLevel::Debug2 }, { "dbg2", LogLevel::Debug2 },
      { "debug3", LogLevel::Debug3 }, { "dbg3", LogLevel::Debug3 },
      { "debug4", LogLevel::Debug4 }, { "dbg4", LogLevel::Debug4 },
      { "debug5", LogLevel::Debug }, { "dbg5", LogLevel::Debug },
      { "debug", LogLevel::Debug }, { "dbg", LogLevel::Debug },
      { "verbose1", LogLevel::Debug1 }, { "vrb1", LogLevel::Debug1 },
      { "verbose2", LogLevel::Debug2 }, { "vrb2", LogLevel::Debug2 },
      { "verbose3", LogLevel::Debug3 }, { "vrb3", LogLevel::Debug3 },
      { "verbose4", LogLevel::Debug4 }, { "vrb4", LogLevel::Debug4 },
      { "verbose5", LogLevel::Debug }, { "vrb5", LogLevel::Debug },
      { "verbose", LogLevel::Debug }, { "vrb", LogLevel::Debug }
   };

   tDiaResult retCode { DIA_SUCCESS };

   for( size_t index = 0; index < f_args.size(); ++index )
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

            if( mapLogMode.end() != mapLogMode.find( newLogMode ) )
            {
               setLoggerMode( mapLogMode[newLogMode] );
               ++index;
            }
            else
            {
               fprintf( stderr, "ERROR: commandline argument -logmode parameter not supported." );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            fprintf( stderr, "ERROR: commandline argument -logmode parameter missing." );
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

            if( mapLogLevel.end() != mapLogLevel.find( newLogLevel ) )
            {
               setLogLevel( mapLogLevel[newLogLevel] );
               ++index;
            }
            else
            {
               fprintf( stderr, "ERROR: commandline parameter for -loglevel  == %s not supported.", newLogLevel.c_str() );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            fprintf( stderr, "ERROR: commandline argument -loglevel parameter missing." );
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
            fprintf( stderr, "ERROR: commandline argument -logcontext parameter missing." );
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
                  fprintf( stderr, "ERROR: commandline argument -log2file: FilePath not accessible (path must be existing)\n" );
                  retCode = DIA_FAILED;
               }
            }
            ++index;
         }
         else
         {
            fprintf( stderr, "ERROR: commandline argument -log2file: no FilePath given (Example: -log2file /tmp/rb_diag.log)\n" );
            retCode = DIA_FAILED;
         }
      }

      if( "-log2stdout" == curArgument )
      {
         s_log2StdOut = true;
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
   s_logger_sp = f_adapter_sp;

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
   if( !s_isInitialized )
   {
      s_contextSerial = 0U;
      auto contextRep_sp = Logger::getContextRepPtr();

      if( nullptr != contextRep_sp )
      {
         // we have to delete the default ukernel Logging Adapter
         contextRep_sp->clear();
         // add Logger to Repo
         contextRep_sp->push_back( std::make_shared<LogContext>( f_appContextName ) );
         // set the ID (we are using increasing ID)
         contextRep_sp->at( 0U )->setID( 0U );
         // set Name
         s_appContextName = f_appContextName;
         // mark as initialized
         s_isInitialized = true;
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::deleteLogger()
{
   s_contextSerial = 0U;
   // we have to delete the default ukernel Logging Adapter
   auto contextRep_sp = Logger::getContextRepPtr();

   if( nullptr != contextRep_sp )
   {
      contextRep_sp->clear();
   }
   // mark as initialized
   s_isInitialized = false;
   s_logger_sp     = nullptr;
}

// ------------------------------------------------------------------------------------------------

/*!
 *  \note
 *  Currently we don't support removing Contextes from a Logger
 */
LogContextID Logger::createLoggerContext( std::string const& f_ctxtName )
{
   LogContextID ctxtId { 0U };

   auto contextNameIdMap_sp = Logger::getContextNameIdMapPtr();
   auto contextRep_sp       = Logger::getContextRepPtr();

   if( ( nullptr != contextNameIdMap_sp ) && ( nullptr != contextRep_sp ) )
   {
      const std::lock_guard<std::mutex> lock( s_syncObj );

      auto iter = contextNameIdMap_sp->find( f_ctxtName );

      if( iter != contextNameIdMap_sp->end() )
      {
         ctxtId = iter->second;
      }
      else
      {
         ctxtId = ( ++s_contextSerial );
         auto pContext = std::make_shared<LogContext>( f_ctxtName );

         if( nullptr != pContext )
         {
            pContext->setID( ctxtId );
            pContext->setLogLevel( s_level );
            pContext->setMode( s_isActive );
            contextRep_sp->push_back( pContext );
            contextNameIdMap_sp->insert( { f_ctxtName, ctxtId } );
         }
      }
   }

   return ctxtId;
}

// ------------------------------------------------------------------------------------------------

uint16_t Logger::queryContextIDByContextName( std::string const& f_ctxtName )
{
   uint16_t ctxtId { 0U };

   auto s_contextNameIdMap = Logger::getContextNameIdMapPtr();

   if( nullptr != s_contextNameIdMap )
   {
      const std::lock_guard<std::mutex> lock( s_syncObj );

      auto iter = s_contextNameIdMap->find( f_ctxtName );

      if( iter != s_contextNameIdMap->end() )
      {
         ctxtId = iter->second;
      }
   }

   return ctxtId;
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
               output += s_logger_sp->getTimestamp() + separator;
               break;

            case LogFormatSpecifier::APPNAME:
               output += getAppContextName() + separator;
               break;

            case LogFormatSpecifier::LEVEL:
               output += f_logLevel;
               output += separator;
               break;

            case LogFormatSpecifier::PAYLOAD:
               output += " ";

               if( 0U != f_prefixString.length() )
               {
                  output += f_prefixString + " >>  " + f_inputString;
               }
               else
               {
                  output += f_inputString;
               }
               break;

            case LogFormatSpecifier::THREADID:
            {
               char        buffer_p[256U];
               int         currentThreadId { static_cast<int>( getCurrentThreadID() ) };
               int         currentThreadAffinity { 0 };
               std::string strThreadAffinity { ( currentThreadAffinity < 0 ) ? "?" : std::to_string( currentThreadAffinity ) };

               if( currentThreadId >= 0 )
               {
                  ::sprintf( buffer_p, "[%d|%s]", currentThreadId, strThreadAffinity.c_str() );
               }
               else
               {
                  currentThreadId = static_cast<int>( getCurrentSystemThreadID() );
#if defined ( __QNXNTO__ )
                  std::string threadID_str { std::to_string( currentThreadId ) };
                  ::sprintf( buffer_p, "[?, %s|%s]", threadID_str.c_str(), strThreadAffinity.c_str() );
#else
                  ::sprintf( buffer_p, "[?,0x%0x|%s]", currentThreadId, strThreadAffinity.c_str() );
#endif
               }
               output += buffer_p + separator;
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

   return /*std::move(*/ output /*)*/;
}

std::string Logger::formatLoggerOutput( std::string const& inputString, LogLevel const& logLevel, const uint16_t ctxtId, std::string const& prefixString )
{
   std::string output;

   auto contextRep_sp = Logger::getContextRepPtr();

   if( ( nullptr != s_logger_sp ) && ( nullptr != contextRep_sp ) )
   {
      std::string                   separator;
      std::list<LogFormatSpecifier> formatSpecifiers;
      s_logger_sp->getFormatSpecifiers( formatSpecifiers, separator );

      for( auto elem : formatSpecifiers )
      {
         switch( elem )
         {
            case LogFormatSpecifier::TIMESTAMP:
               output += s_logger_sp->getTimestamp() + separator;
               break;

            case LogFormatSpecifier::APPNAME:
               output += contextRep_sp->at( ctxtId )->getName() + separator;
               break;

            case LogFormatSpecifier::LEVEL:
               output += logLevel;
               output += separator;
               break;

            case LogFormatSpecifier::PAYLOAD:
               output += " ";

               if( 0U != prefixString.length() )
               {
                  output += prefixString + " >>  " + inputString;
               }
               else
               {
                  output += inputString;
               }
               break;

            case LogFormatSpecifier::THREADID:
            {
               char        buffer_p[256U];
               int         currentThreadId { static_cast<int>( getCurrentThreadID() ) };
               int         currentThreadAffinity { 0 };
               std::string strThreadAffinity { ( currentThreadAffinity < 0 ) ? "?" : std::to_string( currentThreadAffinity ) };

               if( currentThreadId >= 0 )
               {
                  ::sprintf( buffer_p, "[%d|%s]", currentThreadId, strThreadAffinity.c_str() );
               }
               else
               {
                  currentThreadId = static_cast<int>( getCurrentSystemThreadID() );
#if defined ( __QNXNTO__ )
                  std::string threadID_str { std::to_string( currentThreadId ) };
                  ::sprintf( buffer_p, "[?, %s|%s]", threadID_str.c_str(), strThreadAffinity.c_str() );
#else
                  ::sprintf( buffer_p, "[?,0x%0x|%s]", currentThreadId, strThreadAffinity.c_str() );
#endif
               }
               output += buffer_p + separator;
            }

            break;

            default:
               break;
         }
      }
   }
   else
   {
      output += inputString;
   }

   return /*std::move(*/ output /*)*/;
}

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
   auto contextRep_sp = Logger::getContextRepPtr();

   if( nullptr != contextRep_sp )
   {
      for( size_t index { 0U }; index < contextRep_sp->size(); ++index )
      {
         if( nullptr != contextRep_sp->at( index ) )
         {
            contextRep_sp->at( index )->setMode( s_isActive );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

bool Logger::isActive()
{
   static bool isFirstTime { true };

   if( true == isFirstTime )
   {
      evaluateEnvTraceMode();
      evaluateEnvTraceLevel();
      evaluateEnvTraceContexts();
      isFirstTime = false;
   }

   return s_isActive;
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
   }
}

// ------------------------------------------------------------------------------------------------

void Logger::evaluateEnvTraceLevel()
{
   char const* envTraceLevel_p { std::getenv( g_envVarNameTraceLevel ) };

   if( nullptr != envTraceLevel_p )
   {
      std::string const envTraceLevel { envTraceLevel_p };
      s_level = getLogLevelID( envTraceLevel );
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
      auto                   ctxtItem = contextConfigStr;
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
         auto ctxtName  = ctxtItem.substr( 0, position );
         auto ctxtLevel = ctxtItem.substr( position + sep2.length() );
         auto levelID   = getLogLevelID( ctxtLevel );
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

//-----------------------------------------------------------------------------

void Logger::setLogLevel( const LogLevel f_level )
{
   s_level = f_level;
   DIA_TR_MIN( "setLogLevel: %s", getLogLevelName().c_str() );
   auto contextRep_sp = Logger::getContextRepPtr();

   if( nullptr != contextRep_sp )
   {
      for( size_t index { 0U }; index < contextRep_sp->size(); ++index )
      {
         if( nullptr != contextRep_sp->at( index ) )
         {
            contextRep_sp->at( index )->setLogLevel( f_level );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

ScopeLog::ScopeLog( std::string const f_Data )
   : m_logData( std::move( f_Data ) ),
     m_level{ LogLevel::Debug },
     m_contextId{ 0 }
{
   DIA_TRACE_LAMBDA( m_level, ">>>> %s", m_logData.c_str() );
}

// ------------------------------------------------------------------------------------------------

ScopeLog::ScopeLog( std::string const f_data, bool const /*f_useLevelMin*/ )
   : m_logData( std::move( f_data ) )
     // mClassID(0), mIsTracingActivated(traceActivated),
{
   //std::string traceLevel = ::testing::GMOCK_FLAG(verbose);
   //mIsTracingActivated = (traceLevel == ((const char*)"info")) ? true : false;
//  if ( mIsTracingActivated )
//  {
//     std::string trcData = std::string(">>>> ") + mTraceData;
//     DIA_M_FILL_TRACE_BUFFER_WITH_DATA("%s",trcData.c_str());
//     DIA_M_WRITE_TRACE("FUNC");
//  }
   if( 0 == m_contextId )
   {
      DIA_TR_SCOPE_OUT_MIN( ">>>> %s", m_logData.c_str() );
   }
   else
   {
      DIA_TR_SCOPE_OUT( ">>>> %s", m_logData.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

ScopeLog::ScopeLog( std::string const f_data, LogLevel f_level, uint16_t f_ctxtId )
   : m_logData( std::move( f_data ) ),
     m_level{ f_level },
     m_contextId{ f_ctxtId }
{
   if( 0 == m_contextId )
   {
      DIA_TRACE_LAMBDA( m_level, ">>>> %s", m_logData.c_str() );
   }
   else
   {
      // DIA_TRACE_CTXT_LAMBDA( m_level, m_contextId, ">>>> %s", m_logData.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

ScopeLog::~ScopeLog() noexcept
{
   if( 0 == m_contextId )
   {
      DIA_TRACE_LAMBDA( m_level, "<<<< %s", m_logData.c_str() );
   }
   else
   {
      // DIA_TRACE_CTXT_LAMBDA( m_level, m_contextId, "<<<< %s", m_logData.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel )
{
   static std::string errorReturnString { "???" };

   static std::map<LogLevel, std::string> translateTable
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

   if( translateTable.end() != translateTable.find( f_logLevel ) )
   {
      f_string += translateTable[f_logLevel];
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
   LogContextID ctxtId { 0U };

   if( f_mode )
   {
      ctxtId = createLoggerContext( f_ctxtName );
   }
   else
   {
      auto contextNameIdMap_sp = Logger::getContextNameIdMapPtr();

      if( nullptr != contextNameIdMap_sp )
      {
         const std::lock_guard<std::mutex> lock( s_syncObj );

         auto iter = contextNameIdMap_sp->find( f_ctxtName );

         if( iter != contextNameIdMap_sp->end() )
         {
            ctxtId = iter->second;
         }
      }
   }

   return ctxtId;
}

} // namespace ukernel

} // namespace dia
