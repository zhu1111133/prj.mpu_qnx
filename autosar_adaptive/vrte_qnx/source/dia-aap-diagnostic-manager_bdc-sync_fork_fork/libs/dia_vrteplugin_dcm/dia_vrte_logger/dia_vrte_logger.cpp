//! @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_vrte_logger.h"

namespace dia {

namespace {

//! This ara::log context ID is used by all the modules
const ara::core::StringView DIA_C_STR_LOG_CONTEXT_ALL { "aradiagd-all " };
//! Context ID used by diagnostic manager (for all logging contexts)
const ara::core::StringView DIA_C_STR_LOG_CTX_ID { "#DIA" };

}

dia_vrte_logger::dia_vrte_logger( const std::string& name )
   : ukernel::Object(),
     AdapterLogger( name )
{
}

ara::log::Logger& dia_vrte_logger::getLogger() const
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static ara::log::Logger& s_araLogger = ara::log::CreateLogger( DIA_C_STR_LOG_CTX_ID, DIA_C_STR_LOG_CONTEXT_ALL );

   return s_araLogger;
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

void dia_vrte_logger::logFatal( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogFatal() );

   logStream << f_Str;
}

void dia_vrte_logger::logError( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogError() );

   logStream << f_Str;
}

void dia_vrte_logger::logWarning( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogWarn() );

   logStream << f_Str;
}

void dia_vrte_logger::logMinimal( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogInfo() );

   logStream << f_Str;
}

void dia_vrte_logger::logInfo( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogDebug() );

   logStream << f_Str;
}

void dia_vrte_logger::logDebug( const std::string& f_Str ) const noexcept
{
   ara::log::LogStream logStream( getLogger().LogVerbose() );

   logStream << f_Str;
}

} // namespace dia
