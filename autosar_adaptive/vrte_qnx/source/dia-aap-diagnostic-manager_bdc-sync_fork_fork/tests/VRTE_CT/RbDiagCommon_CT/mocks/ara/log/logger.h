//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_
#include <ara/core/string_view.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"
namespace ara {

namespace log {

enum class LogLevel :uint8_t
{
   kFatal = 0,
   kError,
   kWarn,
   kInfo,
   kDebug,
   kVerbose
};

class LogStream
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

   std::ostream& m_ostream;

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
      m_ostream << std::endl;
   }

   template<typename T>
   LogStream& operator<<( const T& f_stream )
   {
      m_ostream << f_stream;

      return *this;
   }
};
class Logger
{
public:
   LogStream LogFatal()
   {
      return LogStream( LogStream::LogLevel::enFATAL );
   }

   LogStream LogError()
   {
      return LogStream( LogStream::LogLevel::enERROR );
   }

   LogStream LogWarn()
   {
      return LogStream( LogStream::LogLevel::enWARN );
   }

   LogStream LogInfo()
   {
      return LogStream( LogStream::LogLevel::enINFO );
   }

   LogStream LogDebug()
   {
      return LogStream( LogStream::LogLevel::enDBG );
   }

   LogStream LogVerbose()
   {
      return LogStream( LogStream::LogLevel::enVERBOSE );
   }
};

class LoggerMock
   : public MockDelegatee<LoggerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "LoggerMock";
   }

   static LoggerMock& GetDelegatee()
   {
      return MockDelegatee<LoggerMock>::GetDelegatee();
   }

   MOCK_METHOD( Logger&, CreateLogger, ( ara::core::StringView ctxId, ara::core::StringView ctxDescription ) );
};

Logger& CreateLogger( ara::core::StringView ctxId, ara::core::StringView ctxDescription );

} // namespace log

} // namespace ara

#endif /* _ARA_LOG_LOGGER_H_ */
