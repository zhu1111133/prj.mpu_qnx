/*
 * dia_vrte_logger.h
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_

#include <dia_core.h>
#include <dia_Logger.h>
#include <dia_AdapterLogger.h>
#include <map>

namespace dia {

class dia_vrte_logger
   : public ukernel::AdapterLogger
{
public:
   dia_vrte_logger() = delete;

   dia_vrte_logger( const std::string& name )
      : AdapterLogger( name )
   {
   }

   ~dia_vrte_logger() override
   {
   }
};

} // namespace dia

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTE_LOGGER_H_ */
