//! @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_INCLUDED

#include <dia_core.h>
#include <dia_AdapterLogger.h>
#include <ara/log/logger.h>

namespace dia {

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
   ara::log::Logger& getLogger() const;
};

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_INCLUDED
