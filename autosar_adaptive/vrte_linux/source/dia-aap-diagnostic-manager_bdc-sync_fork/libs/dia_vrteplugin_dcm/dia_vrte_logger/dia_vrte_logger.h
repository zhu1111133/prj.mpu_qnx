//! @copyright 2019-2023 ETAS GmbH. All rights reserved.

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_

#include <dia_core.h>
#include <dia_AdapterLogger.h>
#include <ara/log/logger.h>
#include <map>

namespace dia {

//! This ara::log context ID is used by all the modules
const std::string DIA_C_STR_LOG_CONTEXT_ALL = "aradiagd-all ";
//! Context ID used by diagnostic manager (for all logging contexts)
const std::string DIA_C_STR_LOG_CTX_ID = "#DIA";

class dia_vrte_logger
   : public ukernel::AdapterLogger
{
public:
   dia_vrte_logger() = delete;

   dia_vrte_logger( const std::string& name );

   ~dia_vrte_logger() override
   {
   }

   // @override
   void getFormatSpecifiers( std::list<ukernel::LogFormatSpecifier>& formatSpec, std::string& separator ) const override;

   // @override
   void logFatal( const std::string& f_Str ) const noexcept override;

   // @override
   void logError( const std::string& f_Str ) const noexcept override;

   // @override
   void logWarning( const std::string& f_Str ) const noexcept override;

   // @override
   void logMinimal( const std::string& f_Str ) const noexcept override;

   // @override
   void logInfo( const std::string& f_Str ) const noexcept override;

   // @override
   void logDebug( const std::string& f_Str ) const noexcept override;

private:
   //! Return the Logger stored for this context
   //!
   //! \param[in] ctxId -- Conetxt ID
   //! \return Logger
   ara::log::Logger& getLogContext( std::string ) const;

   //<! Map containing mapping between Context --> Logger
   std::map<std::string, ara::log::Logger&> m_diaLogger;
};

} /* namespace dia */

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_ */
