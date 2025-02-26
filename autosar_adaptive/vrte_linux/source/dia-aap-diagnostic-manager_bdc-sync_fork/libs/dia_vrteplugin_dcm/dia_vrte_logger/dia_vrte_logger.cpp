//! @copyright 2019-2023 ETAS GmbH. All rights reserved.

#include "dia_vrte_logger.h"

namespace dia {

dia_vrte_logger::dia_vrte_logger( const std::string& name )
   : ukernel::Object(),
     AdapterLogger( name )
{
   //! Create context for logging
   m_diaLogger.insert( std::pair<std::string, ara::log::Logger&>( "ALL", ara::log::CreateLogger( DIA_C_STR_LOG_CTX_ID, DIA_C_STR_LOG_CONTEXT_ALL ) ) );
}

void dia_vrte_logger::getFormatSpecifiers( std::list<ukernel::LogFormatSpecifier>& formatSpec, std::string& separator ) const
{
   formatSpec.clear();

   if( getLogTimestamp() )
   {
      formatSpec.push_back( ukernel::LogFormatSpecifier::TIMESTAMP );
   }
   formatSpec.push_back( ukernel::LogFormatSpecifier::APPNAME );
   formatSpec.push_back( ukernel::LogFormatSpecifier::CONTEXTNAME );
   //formatSpec.push_back(ukernel::LogFormatSpecifier::LEVEL);
   formatSpec.push_back( ukernel::LogFormatSpecifier::THREADID );
   formatSpec.push_back( ukernel::LogFormatSpecifier::PAYLOAD );

   separator = ":";
}

ara::log::Logger& dia_vrte_logger::getLogContext( std::string ctxId ) const
{
   auto lIterdiaLogger = m_diaLogger.find( ctxId );

   if( m_diaLogger.end() != lIterdiaLogger )
   {
      return lIterdiaLogger->second;
   }

   return ara::log::CreateLogger( DIA_C_STR_LOG_CTX_ID, DIA_C_STR_LOG_CONTEXT_ALL );
}

void dia_vrte_logger::logFatal( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogFatal() );

   logStream << f_Str;
}

void dia_vrte_logger::logError( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogError() );

   logStream << f_Str;
}

void dia_vrte_logger::logWarning( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogWarn() );

   logStream << f_Str;
}

void dia_vrte_logger::logMinimal( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogInfo() );

   logStream << f_Str;
}

void dia_vrte_logger::logInfo( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogDebug() );

   logStream << f_Str;
}

void dia_vrte_logger::logDebug( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogVerbose() );

   logStream << f_Str;
}

} /* namespace dia */
