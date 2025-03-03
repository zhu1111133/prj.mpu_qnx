//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef BOSCH_VRTE_DIA_LOGGER_H_INCLUDED
#define BOSCH_VRTE_DIA_LOGGER_H_INCLUDED

#include <iostream>
#include <sstream>

namespace ara {

namespace log {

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

} // namespace log

} // namespace ara

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

class Logger
{
public:
   static ara::log::Logger getLogger()
   {
      return ara::log::Logger();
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

#endif /* BOSCH_VRTE_DIA_LOGGER_H_INCLUDED */
