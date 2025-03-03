//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_LOGGER_BOSCH_VRTE_DIA_RB_DIAG_COMMON_LOGGER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_LOGGER_BOSCH_VRTE_DIA_RB_DIAG_COMMON_LOGGER_H_INCLUDED

#include <iostream>
#include <sstream>
#include <gmock/gmock.h>

namespace ara {

namespace log {

class LogStream final
{
public:
   enum class LogLevel :uint8_t
   {
      enFATAL = 0,
      enERROR,
      enWARN,
      enINFO,
      enDBG,
      enVERBOSE
   };


   LogStream( const LogLevel f_logLevel )
      : m_ostream( std::cout )
   {
      switch( f_logLevel )
      {
         case LogLevel::enFATAL:
         {
            m_ostream << "             " << "FATAL: ";
            break;
         }

         case LogLevel::enERROR:
         {
            m_ostream << "             " << "ERROR: ";
            break;
         }

         case LogLevel::enWARN:
         {
            m_ostream << "             " << "WARN:  ";
            break;
         }

         case LogLevel::enINFO:
         {
            m_ostream << "             " << "INFO:  ";
            break;
         }

         case LogLevel::enDBG:
         {
            m_ostream << "             " << "DEBUG: ";
            break;
         }

         default:
         {
            m_ostream << "             " << "VERB:  ";
            break;
         }
      }
   };

   ~LogStream()
   {
      if( !m_isDead )
      {
         m_ostream << std::endl;
      }
   }

   LogStream() = delete;

   LogStream( const LogStream& ) = delete;

   LogStream& operator=( const LogStream& ) = delete;

   LogStream( LogStream&& other )
      : m_ostream( other.m_ostream )
   {
      other.m_isDead = true;
   };

   LogStream& operator=( LogStream&& ) = delete;

   template<typename T>
   LogStream& operator<<( const T& f_stream )
   {
      m_ostream << f_stream;

      return *this;
   }

private:
   bool          m_isDead = false;
   std::ostream& m_ostream;
};
class LoggerMock
{
public:
   MOCK_METHOD( LogStream, LogMessage, ( LogStream::LogLevel ) );

   LoggerMock()
   {
      ON_CALL( *this, LogMessage ).WillByDefault( [](LogStream::LogLevel logLevel)
            {
               return LogStream( logLevel );
            } );
   }

   LogStream LogFatal()
   {
      return LogMessage( LogStream::LogLevel::enFATAL );
   }

   LogStream LogError()
   {
      return LogMessage( LogStream::LogLevel::enERROR );
   }

   LogStream LogWarn()
   {
      return LogMessage( LogStream::LogLevel::enWARN );
   }

   LogStream LogInfo()
   {
      return LogMessage( LogStream::LogLevel::enINFO );
   }

   LogStream LogDebug()
   {
      return LogMessage( LogStream::LogLevel::enDBG );
   }

   LogStream LogVerbose()
   {
      return LogMessage( LogStream::LogLevel::enVERBOSE );
   }
};

} // namespace log

} // namespace ara

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

class Logger
{
public:
   using LogLevel = ara::log::LogStream::LogLevel;

   static ara::log::LoggerMock& getLogger()
   {
      static ::testing::NiceMock<ara::log::LoggerMock> logger;

      return logger;
   }

private:
   Logger()
   {
   }
};

} // namespace dia

} // namespace vrte

} // namespace bosch

}

#endif // TESTS_VRTE_UT_MOCKS_LOGGER_BOSCH_VRTE_DIA_RB_DIAG_COMMON_LOGGER_H_INCLUDED
