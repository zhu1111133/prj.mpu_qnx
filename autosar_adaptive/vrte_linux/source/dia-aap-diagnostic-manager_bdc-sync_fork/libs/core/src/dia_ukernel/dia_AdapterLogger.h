/*!
 * \file
 *
 * \brief      uCore Adapter part for Logging / Trace
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED
#define DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED
// project headers
#include <dia_Adapter.h>
#include <dia_LogLevel.h>

// 3rd library headers

// C++ standard library headers
#include <list>
#include <fstream>
#include <string>
#include <mutex>


namespace dia {

namespace ukernel {

class Adapter;

enum class LogFormatSpecifier : uint8_t
{
   UNKNOWN = 0,
   APPID,
   APPNAME,
   LEVEL,
   THREADID,
   TIMESTAMP,
   CONTEXTID,
   CONTEXTNAME,
   PAYLOAD
};

class AdapterLogger
   : public Adapter
{
public:
   //! Deleted default Class constructor
   AdapterLogger() = delete;

   //! Destructor
   ~AdapterLogger() noexcept override
   {
      if( m_fileStream.is_open() )
      {
         m_fileStream.close();
      }
   }

   //! Get current Timestamp (used for log messages)
   virtual std::string getTimestamp() const;

   //! Get Log message format specifier
   //!
   //! \param[out] f_formatSpec
   //! \param[out] f_separator
   //!
   virtual void getFormatSpecifiers( std::list<LogFormatSpecifier>& f_formatSpec, std::string& f_separator ) const;

   //! Log a message for the given level
   void logTraceBase( LogLevel f_level, std::string const& f_str ) const noexcept;

   //! Log a Fatal message
   void logFatalBase( std::string const& f_str ) const noexcept
   {
      logFatal( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Fatal, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Fatal, f_str );
      }
   }

   //! Log a Fatal message -- should be overwritten by the logger implementation
   virtual void logFatal( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Error message
   void logErrorBase( std::string const& f_str ) const noexcept
   {
      logError( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Error, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Error, f_str );
      }
   }

   //! Log a Error message -- should be overwritten by the logger implementation
   virtual void logError( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Warning message
   void logWarningBase( std::string const& f_str ) const noexcept
   {
      logWarning( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Warning, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Warning, f_str );
      }
   }

   //! Log a Warning message -- should be overwritten by the logger implementation
   virtual void logWarning( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Minimal message
   void logMinimalBase( std::string const& f_str ) const noexcept
   {
      logMinimal( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Minimal, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Minimal, f_str );
      }
   }

   //! Log a Minimal message -- should be overwritten by the logger implementation
   virtual void logMinimal( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Info message
   void logInfoBase( std::string const& f_str ) const noexcept
   {
      logInfo( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Info, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Info, f_str );
      }
   }

   //! Log a Info message -- should be overwritten by the logger implementation
   virtual void logInfo( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Debug message
   void logDebugBase( std::string const& f_str ) const noexcept
   {
      logDebug( f_str );

      if( m_log2File )
      {
         log2File( LogLevel::Debug, f_str );
      }

      if( m_log2StdOut )
      {
         log2StdOut( LogLevel::Debug, f_str );
      }
   }

   //! Log a Debug message -- should be overwritten by the logger implementation
   virtual void logDebug( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //    virtual void logVerbose ( const std::string& ) const noexcept{}

   //! Activate the log to file
   void logToOutput( LogLevel const f_level, std::string const& f_str ) const noexcept;
   void setLog2File( bool const f_value, const char f_filepath[] = "/tmp/rb_dm.log" ) noexcept;
   void setLog2StdOut( bool const f_value ) noexcept;

   void setLogTimestamp( bool const f_value );
   bool getLogTimestamp() const;

protected:
   mutable std::ofstream m_fileStream;

   //! Class constructor
   //!
   //! \param[in] f_str -- String used for Object with ID
   explicit AdapterLogger( std::string const& f_str )
      : Object(),
        Adapter( f_str )
   {
   }

private:
   const char* getLogLevelString( LogLevel const f_level ) const noexcept;

   void log2File( LogLevel const f_level, std::string const& f_str ) const noexcept;
   void log2StdOut( LogLevel const f_level, std::string const& f_str ) const noexcept;

   bool m_log2File { false };     //!< should we log traces into file
   bool m_log2StdOut { false };   //!< should we log traces to standard out
   bool m_logTimestamp { false }; //!< should traces includes timestamp

   mutable std::mutex m_mutex;
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED
