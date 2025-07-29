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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED
#define DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED

// project headers
#include <dia_Adapter.h>
#include <dia_LogLevel.h>
#include <dia_LogContext.h>
#include <dia_error.h>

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
   void logTraceBase( LogLevel f_level, std::string const& f_str, LogContextID f_ctxtId = 0U ) const noexcept;

   // Log methods used by the log and trace macros

   //! Log a Fatal message
   void logFatalBase( std::string const& f_str ) const noexcept;

   //! Log a Error message
   void logErrorBase( std::string const& f_str ) const noexcept;

   //! Log a Warning message
   void logWarningBase( std::string const& f_str ) const noexcept;

   //! Log a Minimal message
   void logMinimalBase( std::string const& f_str ) const noexcept;

   //! Log a Info message
   void logInfoBase( std::string const& f_str ) const noexcept;

   //! Log a Debug message
   void logDebugBase( std::string const& f_str ) const noexcept;

   //! Log a Fatal message
   void logFatalBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //! Log a Error message
   void logErrorBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //! Log a Warning message
   void logWarningBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //! Log a Minimal message
   void logMinimalBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //! Log a Info message
   void logInfoBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //! Log a Debug message
   void logDebugBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept;

   //
   // log methods for global context that can be overridden by subclasses
   //

   //! Log a Fatal message -- should be overwritten by the logger implementation
   virtual void logFatal( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Error message -- should be overwritten by the logger implementation
   virtual void logError( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Warning message -- should be overwritten by the logger implementation
   virtual void logWarning( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Minimal message -- should be overwritten by the logger implementation
   virtual void logMinimal( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Info message -- should be overwritten by the logger implementation
   virtual void logInfo( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //! Log a Debug message -- should be overwritten by the logger implementation
   virtual void logDebug( std::string const& /*f_str*/ ) const noexcept
   {
   }

   //
   // log methods for concrete contexts that can be overridden by subclasses supporting trace contexts.
   //
   // To be backward compatible (at build time) for adapters implemented without knowledge about trace
   // contexts per default the old implementation will be called ignoring the passed trace context. The
   // context was checked anyway before if it is enabled. If the logging backend does not support contexts
   // contexts can only be configured using diagnostic services, environment variables or command line
   // parameters

   //! Log a Fatal message -- should be overwritten by the logger implementation
   virtual void logFatalCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logFatal( f_str );
   }

   //! Log a Error message -- should be overwritten by the logger implementation
   virtual void logErrorCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logError( f_str );
   }

   //! Log a Warning message -- should be overwritten by the logger implementation
   virtual void logWarningCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logWarning( f_str );
   }

   //! Log a Minimal message -- should be overwritten by the logger implementation
   virtual void logMinimalCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logMinimal( f_str );
   }

   //! Log a Info message -- should be overwritten by the logger implementation
   virtual void logInfoCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logInfo( f_str );
   }

   //! Log a Debug message -- should be overwritten by the logger implementation
   virtual void logDebugCtxt( std::string const& f_str, LogContextID /*f_ctxtId*/ ) const noexcept
   {
      logDebug( f_str );
   }

   virtual tDiaResult registerContext( LogContextID /*f_ctxtId*/, std::string const& /*f_name*/, std::string const& /*f_description*/ = "" ) noexcept
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult unregisterContext( LogContextID /*f_ctxtId*/ ) noexcept
   {
      return DIA_SUCCESS;
   }

   //! Activate the log to file
   void logToOutput( LogLevel const f_level, std::string const& f_str ) const noexcept;
   void setLog2File( bool const f_value, const char f_filepath[] = "/tmp/rb_dm.log" ) noexcept;
   void setLog2StdOut( bool const f_value ) noexcept;

   void setLogTimestamp( bool const f_value );
   bool getLogTimestamp() const;

   //! Activate / Deactivate the complete Logging System
   virtual void onLogModeChanged( bool const /*f_mode*/ )
   {
   }

   //! Activate / Deactivate the Logging System for a given context id.
   virtual void onLogModeContextChanged( LogContextID const /*f_ctxtId*/, bool const /*f_mode*/ )
   {
   }

   //! Set the Log-Level on system level. All context will be changed accordingly
   virtual void onLogLevelChanged( LogLevel const /*f_level*/ )
   {
   }

   //! Set new Log-Level for a given context by id.
   virtual void onLogLevelContextChanged( LogContextID const /*f_ctxtId*/, LogLevel const /*f_level*/ )
   {
   }

   //! Set new mode and level for the given context by id.
   virtual void onLogModeAndLevelContextChanged( LogContextID const /*f_ctxtId*/, bool const /*f_mode*/, LogLevel const /*f_level*/ )
   {
   }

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
   bool m_log2File { false };     //!< should we log traces into file
   bool m_log2StdOut { false };   //!< should we log traces to standard out
   bool m_logTimestamp { false }; //!< should traces includes timestamp

   mutable std::mutex m_mutex;

   const char* getLogLevelString( LogLevel const f_level ) const noexcept;

   void log2File( LogLevel const f_level, std::string const& f_str ) const noexcept;
   void log2StdOut( LogLevel const f_level, std::string const& f_str ) const noexcept;
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_ADAPTER_LOGGER_H_INCLUDED
