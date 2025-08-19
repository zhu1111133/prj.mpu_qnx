/*!
 * \file
 *
 * \brief      uCore adapter base class for log & trace adapters supporting trace contexts
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_LOGGER_CONTEXT_BASED_H_INCLUDED
#define DIA_UCORE_ADAPTER_LOGGER_CONTEXT_BASED_H_INCLUDED

// project headers
#include <dia_AdapterLogger.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class AdapterLoggerContextBased
   : public AdapterLogger
{
public:
   //! Deleted default Class constructor
   AdapterLoggerContextBased() = delete;

   AdapterLoggerContextBased( std::string const& f_str )
      : Object(),
        AdapterLogger( f_str )
   {
   }

   //! Destructor
   ~AdapterLoggerContextBased() noexcept override
   {
   }

   //
   // log methods using the system context
   //

   //! Log a Fatal message -- should be overwritten by the logger implementation
   void logFatal( std::string const& f_str ) const noexcept override
   {
      logFatalCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //! Log a Error message -- should be overwritten by the logger implementation
   void logError( std::string const& f_str ) const noexcept override
   {
      logErrorCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //! Log a Warning message -- should be overwritten by the logger implementation
   void logWarning( std::string const& f_str ) const noexcept override
   {
      logWarningCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //! Log a Minimal message -- should be overwritten by the logger implementation
   void logMinimal( std::string const& f_str ) const noexcept override
   {
      logMinimalCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //! Log a Info message -- should be overwritten by the logger implementation
   void logInfo( std::string const& f_str ) const noexcept override
   {
      logInfoCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //! Log a Debug message -- should be overwritten by the logger implementation
   void logDebug( std::string const& f_str ) const noexcept override
   {
      logDebugCtxt( f_str, SYS_TRC_CTXT_ID );
   }

   //
   // log methods for concrete contexts need to be overridden by subclasses supporting trace contexts.
   //

   //! Log a Fatal message -- should be overwritten by the logger implementation
   void logFatalCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }

   //! Log a Error message -- should be overwritten by the logger implementation
   void logErrorCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }

   //! Log a Warning message -- should be overwritten by the logger implementation
   void logWarningCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }

   //! Log a Minimal message -- should be overwritten by the logger implementation
   void logMinimalCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }

   //! Log a Info message -- should be overwritten by the logger implementation
   void logInfoCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }

   //! Log a Debug message -- should be overwritten by the logger implementation
   void logDebugCtxt( std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept override
   {
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ADAPTER_LOGGER_CONTEXT_BASED_H_INCLUDED
