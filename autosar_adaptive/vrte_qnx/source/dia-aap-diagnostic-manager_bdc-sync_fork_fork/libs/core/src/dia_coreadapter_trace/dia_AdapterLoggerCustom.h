/*!
 * \file
 *
 * \brief      Adapter to replace uCore Trace Logger
 *
 * \details    Adapter overrides uCore Trace Logger implementation.
 *             Can be used to customize the trace/logger output to fit your needs.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED
#define DIA_COREADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED

#include <dia_Logger.h>
#include <dia_AdapterLogger.h>

namespace dia {

namespace coreadapter_trace {

/*! Example Trace Adapter Class
 *  (If this adapter is loaded it will replace uCore Trace Implementation)
 */
class AdapterLoggerCustom
   : public ukernel::AdapterLogger
{
public:
   AdapterLoggerCustom() = delete;

   AdapterLoggerCustom( std::string const& f_Name )
      : AdapterLogger( f_Name )
   {
   }

   virtual ~AdapterLoggerCustom() noexcept
   {
   }

   // @override
   void logFatal( std::string const& f_Str ) const noexcept override;

   // @override
   void logError( std::string const& f_Str ) const noexcept override;

   // @override
   void logWarning( std::string const& f_Str ) const noexcept override;

   // @override
   void logMinimal( std::string const& f_Str ) const noexcept override;

   // @override
   void logInfo( std::string const& f_Str ) const noexcept override;

   // @override
   void logDebug( std::string const& f_Str ) const noexcept override;

   //    void logVerbose ( std::string const &f_Str) const override;
};

} // namespace coreadapter_trace

} // namespace dia

#endif // DIA_COREADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED
