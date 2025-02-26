/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_CLIENT_CONFIGURATION__
#define __INCLUDED_DIA_ENGINE_CLIENT_CONFIGURATION__

#include <dia_core.h>
#include "dia_EngineConfiguration.h"

namespace dia {

namespace engine {

class EngineClientConfiguration
   : public EngineConfiguration
{
public:
   //! deleted default constructor
   EngineClientConfiguration() = delete;

   //! class constructor that can be used to create a default client engine configuration object
   EngineClientConfiguration( const std::string& name, dia_enProtocol protocol = DIA_EN_PROTOCOL_UDS );

   //! class constructor that can be used to create a default client engine configuration object
   EngineClientConfiguration( const char* name, dia_enProtocol protocol = DIA_EN_PROTOCOL_UDS );

   //! class destructor
   ~EngineClientConfiguration() override;

   //! load the configuration information (empty default implementation, need to be overloaded if required)
   tDiaResult loadConfiguration( void ) override;

   //! return the comunication protocol used by this configuration
   dia_enProtocol getProtocol( void ) const override;

   //! link an engine object to this engine configuration
   void setEngine( Engine* pEngine );
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_CLIENT_CONFIGURATION__ */
