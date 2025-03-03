/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_LOGGER_H_
#define TESTS_VRTE_UT_MOCKS_LOGGER_H_

#include "gmock/gmock.h"
#include <dia_trace.h>
#include <dia_Logger.h>
#include "dia_FeatureToggle.h"
#include "dia_AdapterLogger.h"
#include "dia_AdapterLoggerDefault.h"

using namespace dia::ukernel;
using namespace dia;

class MockLogger
{
public:
   //mock methods
   MOCK_METHOD1( setLoggerInstance, void ( const std::shared_ptr<AdapterLogger>& ) );
   MOCK_METHOD0( evaluateCommandLineArguments, tDiaResult() );
   MOCK_METHOD1( createLogger, void ( const std::string& ) );
   MOCK_METHOD0( deleteLogger, void() );
   MOCK_METHOD1( createLoggerContext, LogContextID( const std::string& ) );
   MOCK_METHOD1( queryContextIDByContextName, LogContextID( const std::string& ) );
   MOCK_METHOD3( formatLoggerOutput, std::string( const std::string&, LogLevel const&, const std::string& ) );
   MOCK_METHOD2( extractFunctionName, std::string( const std::string&, const std::string& ) );

   MOCK_METHOD2( operator_plus, std::string&( std::string&, LogLevel const& ) );
};

MockLogger* mockLoggerptr { nullptr };

namespace dia {

namespace ukernel {

bool Logger::s_isInitialized { false };

bool     Logger::s_isActive { true };
LogLevel Logger::s_level { LogLevel::Debug };

std::string Logger::s_appContextName { "uKERNEL" };
uint16_t    Logger::s_contextSerial { 0U };

std::shared_ptr<AdapterLogger>                            Logger::s_logger_sp { nullptr };
std::shared_ptr<std::vector<std::shared_ptr<LogContext>>> Logger::s_contextRep_sp {};
std::shared_ptr<std::map<std::string, uint16_t>>          Logger::s_contextNameIdMap_sp {};

void Logger::setLoggerInstance( const std::shared_ptr<AdapterLogger>& pAdapter )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return;
   }
   mockLoggerptr->setLoggerInstance( pAdapter );
}

tDiaResult Logger::evaluateCommandLineArguments()
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return DIA_SUCCESS;
   }
   return mockLoggerptr->evaluateCommandLineArguments();
}

void Logger::createLogger( const std::string& appContextName )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return;
   }
   mockLoggerptr->createLogger( appContextName );
}

void Logger::deleteLogger()
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return;
   }
   mockLoggerptr->deleteLogger();
}

LogContextID Logger::createLoggerContext( const std::string& ctxtName )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return 0U;
   }

   return mockLoggerptr->createLoggerContext( ctxtName );
}

uint16_t Logger::queryContextIDByContextName( const std::string& ctxtName )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return 0U;
   }

   return mockLoggerptr->queryContextIDByContextName( ctxtName );
}

std::string Logger::formatLoggerOutput( const std::string& inputString, LogLevel const& logLevel, const std::string& prefixString )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return inputString;
   }

   return mockLoggerptr->formatLoggerOutput( inputString, logLevel, prefixString );
}

std::string Logger::extractFunctionName( const std::string& f_func, const std::string& f_prettyFunc )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return f_func;
   }

   return mockLoggerptr->extractFunctionName( f_func, f_prettyFunc );
}

bool Logger::isActive()
{
   return true;
}

std::string& operator+=( std::string& f_String, LogLevel const& f_LogLevel )
{
   if( !mockLoggerptr )
   {
      std::cerr << "Initialize mockLoggerptr!" << std::endl;

      return f_String;
   }

   return mockLoggerptr->operator_plus( f_String, f_LogLevel );
}

// stubbed functions

ScopeLog::ScopeLog( std::string const f_data, bool const f_useLevelMin )
{
   (void) f_data;
   (void) f_useLevelMin;
}

ScopeLog::ScopeLog( std::string const f_data )
{
   (void) f_data;
}

ScopeLog::ScopeLog( std::string const f_data, LogLevel f_level, uint16_t f_ctxtId )
{
   (void) f_data;
   (void) f_level;
   (void) f_ctxtId;
}

ScopeLog::~ScopeLog() noexcept
{
}

std::string AdapterLogger::getTimestamp() const
{
   return "dummy";
}

void AdapterLogger::getFormatSpecifiers( std::list<LogFormatSpecifier>& f_FormatSpec, std::string& f_Separator ) const
{
   (void) f_FormatSpec;
   (void) f_Separator;
}

const char* AdapterLogger::getLogLevelString( const LogLevel f_Level ) const noexcept
{
   (void) f_Level;

   return "dummy";
}

void AdapterLogger::log2File( const LogLevel f_level, const std::string& f_str ) const noexcept
{
   (void) f_level;
   (void) f_str;
}

void AdapterLogger::log2StdOut( const LogLevel f_level, const std::string& f_str ) const noexcept
{
   (void) f_level;
   (void) f_str;
}

Adapter::Adapter( std::string const& f_Name )
   : ObjectWithUID( f_Name )
{
   (void) f_Name;
}

tDiaResult Adapter::setup()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Adapter::shutdown()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Adapter::install()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Adapter::deinstall()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Adapter::activate()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Adapter::deactivate()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_LOGGER_H_
