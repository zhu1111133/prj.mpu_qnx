/*!
 * \file
 *
 * \brief      Adapter to replace uCore Trace Logger with ARA::Log
 *
 * \details    Adapter overrides uCore Trace Logger implementation.
 *             By loading this adapter the trace will be use ARA::Log as logger.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace_aralog
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREADAPTER_TRACE_ARALOG_DIA_ADAPTER_LOGGER_ARA_LOG_H_INCLUDED
#define DIA_COREADAPTER_TRACE_ARALOG_DIA_ADAPTER_LOGGER_ARA_LOG_H_INCLUDED

#include <dia_Logger.h>
#include <dia_AdapterLogger.h>

#include <dlt/dlt.h>

#include <ara/log/logger.h>

#include <map>

namespace dia {

//! This ara::log context ID is used by all the modules
const std::string DIA_C_STR_LOG_CONTEXT_ALL = "rb-dm-all ";
//! Application ID used by diagnostic manager
const std::string DIA_C_STR_LOG_APP_ID = "rb-dm ";

/*!
 *
 * // Log Level Mapping
 *
 * OURS       --> ARA_LOG
 * logError   --> LogError
 * logWarning --> logWarn
 * logMinimal --> LogInfo
 * logInfo    --> LogDebug
 * logDebug   --> LogVerbose
 *
 */
class AdapterLoggerAraLog
   : public ukernel::AdapterLogger
{
public:
   AdapterLoggerAraLog() = delete;

   AdapterLoggerAraLog( const std::string& name );

   ~AdapterLoggerAraLog() override
   {
   }

   // @override
   void getFormatSpecifiers( std::list<ukernel::LogFormatSpecifier>& formatSpec, std::string& separator ) const override;

   // @override
   void logError( const std::string& ) const noexcept override;

   // @override
   void logWarning( const std::string& ) const noexcept override;

   // @override
   void logMinimal( const std::string& ) const noexcept override;

   // @override
   void logInfo( const std::string& ) const noexcept override;

   // @override
   void logDebug( const std::string& ) const noexcept override;

private:
   //! Retrun the Logger stored for this context
   //!
   //! \param[in] ctxId -- Conetxt ID
   //! \return Logger
   ara::log::Logger& getLogContext( std::string ctxId ) const;

   std::map<std::string, ara::log::Logger&> m_diaLogger; //<! Map containing mapping betwenn Context --> Logger
};

} // namespace dia


#endif // DIA_COREADAPTER_TRACE_ARALOG_DIA_ADAPTER_LOGGER_ARA_LOG_H_INCLUDED
